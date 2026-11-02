using Microsoft.Data.SqlClient;

namespace FIGPriceSyncSvc.Services;

internal static class PriceSyncDeadlockRetry
{
    internal const int MaximumRetries = 3;

    internal static bool IsDeadlock(Exception error) =>
        error is SqlException sql && sql.Errors.Cast<SqlError>().Any(e => e.Number == 1205);

    // Each attempt must own and dispose its connection/transaction. Never retry a
    // whole sync: an earlier operation may already have committed successfully.
    internal static void Execute(Action transaction, ILogger logger, int datasetId,
        string ticker, string operation, int rowCount, Action<int>? delay = null)
    {
        delay ??= Thread.Sleep;
        for (int attempt = 1; ; attempt++)
        {
            try
            {
                transaction();
                if (attempt > 1)
                    logger.LogInformation(
                        "Price persistence recovered. DatasetId={DatasetId}, Ticker={Ticker}, Operation={Operation}, Rows={RowCount}, Attempt={Attempt}",
                        datasetId, ticker, operation, rowCount, attempt);
                return;
            }
            catch (Exception ex) when (IsDeadlock(ex) && attempt <= MaximumRetries)
            {
                int milliseconds = (100 << (attempt - 1)) + Random.Shared.Next(0, 101);
                logger.LogWarning(
                    "Price persistence deadlock; retrying rolled-back transaction. DatasetId={DatasetId}, Ticker={Ticker}, Operation={Operation}, Rows={RowCount}, SqlError=1205, Attempt={Attempt}, MaxAttempts={MaxAttempts}, RetryDelayMs={RetryDelayMs}",
                    datasetId, ticker, operation, rowCount, attempt, MaximumRetries + 1, milliseconds);
                delay(milliseconds);
            }
            catch (Exception ex)
            {
                logger.LogError(ex,
                    "Price persistence failed. DatasetId={DatasetId}, Ticker={Ticker}, Operation={Operation}, Rows={RowCount}, SqlError={SqlError}, Attempt={Attempt}, MaxAttempts={MaxAttempts}",
                    datasetId, ticker, operation, rowCount, (ex as SqlException)?.Number, attempt, MaximumRetries + 1);
                throw;
            }
        }
    }
}
