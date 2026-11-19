using System.Runtime.InteropServices;
using Microsoft.Win32.SafeHandles;

namespace FIGSignalBacktest;

internal static unsafe class Native
{
    private const string Module = "FIGSignalBacktest.exe";
    // Bind the native exports to the running backtester even when its deployment filename changes.
    [System.Runtime.CompilerServices.ModuleInitializer]
    internal static void BindHostExports()
    {
        nint host = NativeLibrary.GetMainProgramHandle();
        if (NativeLibrary.TryGetExport(host, "fig_account", out _))
            NativeLibrary.SetDllImportResolver(typeof(Native).Assembly,
                (name, _, _) => name == Module ? host : nint.Zero);
    }
    internal sealed class Registry() : SafeHandleZeroOrMinusOneIsInvalid(true)
    {
        protected override bool ReleaseHandle() { fig_close(handle); return true; }
    }
    internal sealed class Instance() : SafeHandleZeroOrMinusOneIsInvalid(true)
    {
        protected override bool ReleaseHandle() { fig_destroy(handle); return true; }
    }
    [StructLayout(LayoutKind.Sequential)]
    internal struct Field { internal nint Key, Text; internal double Number; internal int Kind, KeyLength, TextLength; }
    [DllImport(Module, CharSet = CharSet.Unicode, ExactSpelling = true)]
    internal static extern int fig_open(string path, out Registry registry, out int count);
    [DllImport(Module)] internal static extern nint fig_name(Registry registry, int index);
    [DllImport(Module)] private static extern void fig_close(nint registry);
    [DllImport(Module)] internal static extern int fig_create(Registry registry,
        [MarshalAs(UnmanagedType.LPUTF8Str)] string name, [MarshalAs(UnmanagedType.LPUTF8Str)] string json,
        int seconds, out Instance instance, out int lookback);
    [DllImport(Module)] private static extern void fig_destroy(nint instance);
    [DllImport(Module)] internal static extern int fig_process(Instance instance, in Price price, out Field* fields, out int count);
    [DllImport(Module)] private static extern nint fig_error();
    internal static string Read(nint value) => Marshal.PtrToStringUTF8(value)!;
    internal static void Check(int code) { if (code != 0) throw new InvalidDataException(Read(fig_error())); }
}

internal sealed class NativeCollection : IDisposable
{
    private readonly Native.Instance instance;
    internal int Lookback { get; }
    internal NativeCollection(Native.Registry registry, string name, string json, int interval)
    {
        Native.Check(Native.fig_create(registry, name, json, checked(interval * 60), out instance, out int lookback));
        Lookback = lookback;
    }
    // Preserve changing schemas while reusing column-name strings across bars.
    private readonly Dictionary<string, string>.AlternateLookup<ReadOnlySpan<char>> keys =
        new Dictionary<string, string>(StringComparer.Ordinal).GetAlternateLookup<ReadOnlySpan<char>>();
    internal unsafe StudyRow Process(Price price)
    {
        Native.Check(Native.fig_process(instance, in price, out var fields, out int count));
        var numbers = new SortedDictionary<string, double?>(StringComparer.Ordinal);
        var text = new SortedDictionary<string, string>(StringComparer.Ordinal);
        Span<char> buffer = stackalloc char[256];
        for (int i = 0; i < count; i++)
        {
            ref var field = ref fields[i];
            var bytes = new ReadOnlySpan<byte>((void*)field.Key, field.KeyLength);
            var chars = bytes.Length <= buffer.Length ? buffer : new char[bytes.Length];
            var key = chars[..System.Text.Encoding.UTF8.GetChars(bytes, chars)];
            if (!keys.TryGetValue(key, out string? name))
            {
                name = key.ToString();
                keys.Dictionary.Add(name, name);
            }
            if (field.Kind == 2) text.Add(name, Marshal.PtrToStringUTF8(field.Text, field.TextLength)!);
            else numbers.Add(name, field.Kind == 0 ? null : field.Number);
        }
        return new(price, numbers, text);
    }
    public void Dispose() => instance.Dispose();
}
