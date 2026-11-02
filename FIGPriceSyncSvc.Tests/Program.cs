using System.Data;
using System.Reflection;
using FIGCommon.DataAccess;
using FIGPriceSyncSvc.Services;
using Microsoft.Data.SqlClient;

static void Check(bool condition, string message)
{
    if (!condition) throw new Exception(message);
}

// Construct provider exceptions without relying on a production database.
static SqlException SqlError(int number)
{
    var ctor = typeof(SqlError).GetConstructors(BindingFlags.NonPublic | BindingFlags.Instance)
        .First(c => c.GetParameters().Length == 8);
    var error = (SqlError)ctor.Invoke([number, (byte)0, (byte)16, "test", "test error", "test", 1, null]);
    var errors = (SqlErrorCollection)Activator.CreateInstance(typeof(SqlErrorCollection), true)!;
    typeof(SqlErrorCollection).GetMethod("Add", BindingFlags.NonPublic | BindingFlags.Instance)!.Invoke(errors, [error]);
    return (SqlException)typeof(SqlException).GetMethod("CreateException", BindingFlags.NonPublic | BindingFlags.Static,
        null, [typeof(SqlErrorCollection), typeof(string)], null)!.Invoke(null, [errors, "16.0"])!;
}

var log = new TestLogger();
var waits = new List<int>();
int calls = 0;
PriceSyncDeadlockRetry.Execute(() => { if (++calls < 3) throw SqlError(1205); }, log, 3, "NQTEST", "UpsertPriceData", 5, waits.Add);
Check(calls == 3 && waits.Count == 2, "Deadlocks must retry and recover");
Check(waits[0] is >= 100 and <= 200 && waits[1] is >= 200 and <= 300, "Backoff bounds");
Check(log.Entries.Count(e => e.Level == LogLevel.Warning) == 2 && log.Entries.Last().Level == LogLevel.Information, "Recovery logging");
Check(log.Entries.All(e => e.Message.Contains("DatasetId=3") && e.Message.Contains("Ticker=NQTEST") && e.Message.Contains("Operation=UpsertPriceData")), "Diagnostic context");

calls = 0; waits.Clear(); log.Entries.Clear();
try
{
    PriceSyncDeadlockRetry.Execute(() => { calls++; throw SqlError(1205); }, log, 1, "NQ", "BulkPriceAppend", 1, waits.Add);
    throw new Exception("Expected exhausted retry error");
}
catch (SqlException e) when (e.Number == 1205) { }
Check(calls == 4 && waits.Count == 3 && log.Entries.Last().Level == LogLevel.Error, "Bounded retries and terminal error");
foreach (var error in new Exception[] { SqlError(-2), SqlError(2601), SqlError(64), new InvalidOperationException("non-SQL") })
{
    calls = 0;
    try
    {
        PriceSyncDeadlockRetry.Execute(() => { calls++; throw error; }, log, 1, "NQ", "BulkPriceAppend", 1, _ => throw new Exception("Unexpected retry"));
    }
    catch (Exception e) when (ReferenceEquals(e, error)) { }
    Check(calls == 1, "Non-deadlocks must not retry");
}

// Separate persistence boundaries must not replay a committed earlier operation.
int upserts = 0, appends = 0;
PriceSyncDeadlockRetry.Execute(() => upserts++, log, 1, "NQ", "UpsertPriceData", 5, _ => { });
PriceSyncDeadlockRetry.Execute(() => { if (++appends == 1) throw SqlError(1205); }, log, 1, "NQ", "BulkPriceAppend", 1, _ => { });
Check(upserts == 1 && appends == 2, "Committed upsert was replayed");
Console.WriteLine("PASS: retry recovery, bounded exhaustion, non-retryable errors, logging context, separate operation boundaries.");

if (args.Contains("--sql"))
{
    // Unique temporary test objects only; no application data/settings are touched.
    const string connectionString = "Data Source=localhost;Initial Catalog=tempdb;Integrated Security=True;TrustServerCertificate=True";
    string suffix = Guid.NewGuid().ToString("N");
    string prices = "dbo.PriceSyncRetryPrices_" + suffix, gates = "dbo.PriceSyncRetryGates_" + suffix;
    using var setup = new SqlConnection(connectionString);
    setup.Open();
    void Sql(string sql) { using var c = new SqlCommand(sql, setup) { CommandTimeout = 30 }; c.ExecuteNonQuery(); }
    int Count() { using var c = new SqlCommand($"SELECT COUNT(*) FROM {prices}", setup); return (int)c.ExecuteScalar()!; }
    try
    {
        Sql($"CREATE TABLE {prices}(Id int NOT NULL PRIMARY KEY, Value int NOT NULL); CREATE TABLE {gates}(Id int NOT NULL PRIMARY KEY, Value int NOT NULL); INSERT {gates} VALUES(1,0),(2,0);");
        Sql($"CREATE TRIGGER dbo.PriceSyncRetryTrigger_{suffix} ON {prices} AFTER INSERT AS BEGIN UPDATE {gates} SET Value=Value+1 WHERE Id=1; WAITFOR DELAY '00:00:01'; UPDATE {gates} SET Value=Value+1 WHERE Id=2; END");
        var repository = new RepositoryBase(connectionString, null);
        using var data = new DataTable(prices);
        data.Columns.Add("Id", typeof(int)); data.Columns.Add("Value", typeof(int));
        data.Rows.Add(1, 10); data.Rows.Add(2, 20);
        using var blocker = new SqlConnection(connectionString);
        blocker.Open();
        using (var c = new SqlCommand("SET DEADLOCK_PRIORITY HIGH", blocker)) c.ExecuteNonQuery();
        using var tx = blocker.BeginTransaction();
        using (var c = new SqlCommand($"UPDATE {gates} SET Value=Value+1 WHERE Id=2", blocker, tx)) c.ExecuteNonQuery();
        var blockingTask = Task.Run(() =>
        {
            using var c = new SqlCommand($"WAITFOR DELAY '00:00:00.500'; UPDATE {gates} SET Value=Value+1 WHERE Id=1", blocker, tx) { CommandTimeout = 30 };
            c.ExecuteNonQuery(); tx.Commit();
        });
        int retries = 0;
        PriceSyncDeadlockRetry.Execute(() => repository.WriteTable(data, useTransaction: true), log, 3, "NQTEST", "BulkPriceAppend", 2,
            ms => { retries++; Check(Count() == 0, "Deadlock left partially committed prices"); Thread.Sleep(ms); });
        blockingTask.GetAwaiter().GetResult();
        Check(retries == 1 && Count() == 2, "Real deadlock must recover without duplicate or missing rows");
        Console.WriteLine("PASS: real SQL deadlock, full bulk rollback, fresh transaction retry, exactly two committed rows.");

        Sql($"DROP TRIGGER dbo.PriceSyncRetryTrigger_{suffix}");
        Sql($"CREATE TRIGGER dbo.PriceSyncRetryTrigger_{suffix} ON {prices} AFTER INSERT AS THROW 51000, 'Test non-retryable trigger failure', 1;");
        data.Rows.Clear(); data.Rows.Add(3, 30);
        try { PriceSyncDeadlockRetry.Execute(() => repository.WriteTable(data, true), log, 3, "NQTEST", "BulkPriceAppend", 1, _ => throw new Exception("Unexpected retry")); }
        catch (SqlException e) when (e.Number == 51000) { }
        Check(Count() == 2, "Failed trigger must roll back inserted row");
        Console.WriteLine("PASS: non-deadlock trigger failure rolls back without retry.");
    }
    finally { Sql($"DROP TABLE IF EXISTS {prices}; DROP TABLE IF EXISTS {gates};"); }
}

sealed class TestLogger : ILogger
{
    public List<(LogLevel Level, string Message)> Entries { get; } = [];
    public IDisposable? BeginScope<TState>(TState state) where TState : notnull => null;
    public bool IsEnabled(LogLevel logLevel) => true;
    public void Log<TState>(LogLevel level, EventId id, TState state, Exception? exception, Func<TState, Exception?, string> formatter)
        => Entries.Add((level, formatter(state, exception)));
}
