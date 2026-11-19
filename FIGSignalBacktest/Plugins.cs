using System.Reflection;
using System.Runtime.Loader;
using FIG.Studies;
using FIGCommon.Models;
using Microsoft.Extensions.Logging.Abstractions;
namespace FIGSignalBacktest;

public sealed class Plugins
{
    private sealed class Context(string file) : AssemblyLoadContext("Backtest:" + file, isCollectible: false)
    {
        private readonly AssemblyDependencyResolver resolver = new(file);
        protected override Assembly? Load(AssemblyName name)
        {
            if (name.Name is "FIG.Studies.Core" or "FIGCommon" || name.Name?.StartsWith("Microsoft.Extensions.", StringComparison.Ordinal) == true)
                return Default.LoadFromAssemblyName(name);
            var found = resolver.ResolveAssemblyToPath(name);
            if (found == null && name.Name != null) { var adjacent = Path.Combine(Path.GetDirectoryName(file)!, name.Name + ".dll"); if (File.Exists(adjacent)) found = adjacent; }
            return found == null ? null : LoadFromAssemblyPath(found);
        }
        protected override nint LoadUnmanagedDll(string name) { var found = resolver.ResolveUnmanagedDllToPath(name); return found == null ? 0 : LoadUnmanagedDllFromPath(found); }
    }
    public string PathName { get; }
    private readonly Dictionary<string, Type> factories = new(StringComparer.OrdinalIgnoreCase);
#if FIG_NATIVE
    private readonly Native.Registry? native;
    private readonly string[]? nativeNames;
    public IEnumerable<string> Types => nativeNames is null ? factories.Keys.Order(StringComparer.Ordinal) : nativeNames;
#else
    public IEnumerable<string> Types => factories.Keys.Order(StringComparer.Ordinal);
#endif
    public Plugins(string path)
    {
        PathName = Path.GetFullPath(path);
        if (!File.Exists(PathName)) throw new FileNotFoundException("Specify a managed study DLL with --collection-dll", PathName);
#if FIG_NATIVE
        using (var stream = File.OpenRead(PathName))
        using (var pe = new System.Reflection.PortableExecutable.PEReader(stream))
        {
            if (pe.PEHeaders.CorHeader == null)
            {
                Native.Check(Native.fig_open(PathName, out native, out int count));
                nativeNames = Enumerable.Range(0, count).Select(i => Native.Read(Native.fig_name(native, i))).ToArray();
                return;
            }
        }
#endif
        var assembly = new Context(PathName).LoadFromAssemblyPath(PathName);
        foreach (var type in assembly.GetTypes().Where(t => !t.IsAbstract && typeof(IStudyCollectionFactory).IsAssignableFrom(t)))
        {
            var factory = (IStudyCollectionFactory)Activator.CreateInstance(type)!;
            if (factory.ApiVersion != StudyPluginApi.CurrentVersion) throw new InvalidDataException($"Incompatible plugin API: {factory.ColType}");
            if (string.IsNullOrWhiteSpace(factory.ColType) || !factories.TryAdd(factory.ColType, type)) throw new InvalidDataException("Empty/duplicate collection type");
        }
        if (factories.Count == 0) throw new InvalidDataException("DLL contains no IStudyCollectionFactory implementations");
    }
    public Collection Create(string name, string parameters, int interval)
    {
#if FIG_NATIVE
        if (native != null) return new Collection(new NativeCollection(native, name, parameters, interval));
#endif
        if (!factories.TryGetValue(name, out var type)) throw new ArgumentException("Unsupported collection: " + name);
        var factory = (IStudyCollectionFactory)Activator.CreateInstance(type)!;
        var context = new StudyCollectionContext(new StudyColRS { ColType = factory.ColType, ColParams = parameters }, new TickerRS(), new IntervalRS { IntervalLen = checked(interval * 60), Id = interval + "M" }, NullLoggerFactory.Instance);
        return new(factory.Create(context));
    }
}
public sealed class Collection(StudyColBase study) : IDisposable
{
#if FIG_NATIVE
    private readonly NativeCollection? native;
    internal Collection(NativeCollection collection) : this((StudyColBase)null!) => native = collection;
#endif
    // Optional plugin diagnostics: keep the host independent of any collection DLL.
    public bool SaveProfiling(string path)
    {
#if FIG_NATIVE
        if (native != null) return false;
#endif
        var type = study.GetType();
        if (type.GetProperty("ProfilingEnabled")?.GetValue(study) is not true) return false;
        var method = type.GetMethod("GetProfilingSnapshot", Type.EmptyTypes);
        if (method?.Invoke(study, null) is not System.Collections.IEnumerable rows) return false;
        using var writer = Format.Writer(path);
        writer.WriteLine("Index,Study,Calls,TotalMs,AverageMs,MaxMs,AllocatedBytes,ProfiledBars");
        var bars = type.GetProperty("ProfiledBars")?.GetValue(study);
        foreach (var row in rows)
        {
            if (row == null) continue;
            object? Value(string name) => row.GetType().GetProperty(name)?.GetValue(row)
                ?? throw new InvalidDataException("Profiling snapshot is missing " + name);
            Format.Row(writer, Value("Index"), Format.Quote(Convert.ToString(Value("Study"))!),
                Value("Calls"), Value("TotalMs"), Value("AverageMs"), Value("MaxMs"), Value("AllocatedBytes"), bars);
        }
        return true;
    }
    private readonly List<PriceDataRS> input = new(1);
    public int Lookback =>
#if FIG_NATIVE
        native?.Lookback ??
#endif
        study.GetMaxLen();
    public StudyRow Process(Price price)
    {
#if FIG_NATIVE
        if (native != null) return native.Process(price);
#endif
        input.Clear(); input.Add(price.Managed());
        var result = study.Calc(input, 0);
        if (result.Count != 1) throw new InvalidDataException("Plugin returned an unexpected bar count");
        return ToRow(price, result[0].Studies);
    }
    internal static StudyRow ToRow(Price price, IReadOnlyDictionary<string, object?> values)
    {
        var numbers = new SortedDictionary<string, double?>(StringComparer.Ordinal);
        var text = new SortedDictionary<string, string>(StringComparer.Ordinal);
        HashSet<string>? jsonColumns = null;
        foreach (var (key, original) in values)
        {
            // Structured analysis outputs are exported losslessly as JSON text.
            // Scalar JSON values retain the same numeric/text classification as CLR values.
            if (original is System.Text.Json.JsonElement { ValueKind: System.Text.Json.JsonValueKind.Object or System.Text.Json.JsonValueKind.Array })
                (jsonColumns ??= new(StringComparer.Ordinal)).Add(key);
            object? value = original;
            if (value is System.Text.Json.JsonElement json)
                value = json.ValueKind switch
                {
                    System.Text.Json.JsonValueKind.Object or System.Text.Json.JsonValueKind.Array => json.GetRawText(),
                    System.Text.Json.JsonValueKind.String => json.GetString(),
                    System.Text.Json.JsonValueKind.Number => json.GetDouble(),
                    System.Text.Json.JsonValueKind.True => true,
                    System.Text.Json.JsonValueKind.False => false,
                    System.Text.Json.JsonValueKind.Null => null,
                    _ => throw new InvalidDataException("Unsupported JSON study value: " + key)
                };
            if (value is string s) text.Add(key, s);
            else if (value == null) numbers.Add(key, null);
            else { var n = Convert.ToDouble(value, System.Globalization.CultureInfo.InvariantCulture); if (!double.IsFinite(n)) throw new InvalidDataException("Nonfinite study value: " + key); numbers.Add(key, n); }
        }
        return new(price, numbers, text) { JsonColumns = (IReadOnlySet<string>?)jsonColumns ?? System.Collections.Frozen.FrozenSet<string>.Empty };
    }
    public void Dispose()
    {
#if FIG_NATIVE
        native?.Dispose();
#endif
        if (study is IDisposable disposable) disposable.Dispose();
    }
}
