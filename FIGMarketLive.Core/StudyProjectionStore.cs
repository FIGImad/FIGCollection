using System.Data;
using FIG.Studies;
using FIGCommon.Models;
using Microsoft.Data.SqlClient;

namespace FIGMarketLive;

public sealed class StudyProjectionStore(string connectionString,int horizon,int maPeriod)
{
    public async Task EnsureSchemaAsync(CancellationToken ct)
    {
        await using var db=new SqlConnection(connectionString);
        await db.OpenAsync(ct);
        await using var cmd=db.CreateCommand();
        cmd.CommandText="""
            IF OBJECT_ID('dbo.StudyHistoryProjection','U') IS NULL
            BEGIN
                SELECT TOP(0) StudyColId,CAST(0 AS int) AS Mode,RawTime AS AnchorTime,
                    CAST(0 AS int) AS AnchorChecksum,RawTime,[Open],High,Low,[Close],Volume,Studies
                    INTO dbo.StudyHistoryProjection FROM dbo.StudyHistory;
                CREATE UNIQUE CLUSTERED INDEX IX_StudyHistoryProjection
                    ON dbo.StudyHistoryProjection(StudyColId,Mode,RawTime);
            END
            """;
        await cmd.ExecuteNonQueryAsync(ct);
    }

    public async Task PublishAsync(CollectionMonitor monitor,IReadOnlyList<PriceDataRS> history,
        Func<StudyColBase> create,CancellationToken ct,StudyColBase? calculated=null,byte[]? anchorStudies=null)
    {
        var anchor=history[^1];
        var recent=history.TakeLast(20).ToArray();
        int period=Math.Min(maPeriod,history.Count-1);
        decimal slope=period==0?0:(anchor.Close-history[history.Count-period-1].Close)/period;
        decimal range=recent.Average(p=>p.High-p.Low);
        decimal tick=monitor.Ticker.MinTick;
        decimal Round(decimal value)=>tick>0?decimal.Round(value/tick,0,MidpointRounding.AwayFromZero)*tick:value;
        var table=new DataTable();
        table.Columns.Add("StudyColId",typeof(int));table.Columns.Add("Mode",typeof(int));
        table.Columns.Add("AnchorTime",typeof(long));table.Columns.Add("RawTime",typeof(long));
        foreach(string column in new[]{"Open","High","Low","Close"})table.Columns.Add(column,typeof(decimal));
        table.Columns.Add("Volume",typeof(int));table.Columns.Add("Studies",typeof(byte[]));
        CollectionCheckpoint? checkpoint=null;

        for(int mode=1;mode<=4;mode++)
        {
            var collection=mode==1 && calculated is not null?calculated:create();
            if(mode==1 && calculated is not null)
            {
                if(collection.SupportsCheckpoint)checkpoint=collection.CaptureCheckpoint();
            }
            else if(checkpoint is null)
            {
                var calc=new StudyBatchCalculator(collection,ct);
                for(int start=0;start<history.Count;start+=StudyBatchCalculator.MaximumChunkBars)
                {
                    int end=Math.Min(history.Count,start+StudyBatchCalculator.MaximumChunkBars);
                    var chunk=calc.Calculate(history,start,end);
                    if(end==history.Count)anchorStudies=StudyBinaryCodec.Encode(chunk[^1].Studies);
                }
                if(collection.SupportsCheckpoint)checkpoint=collection.CaptureCheckpoint();
            }
            else
            {
                var window=collection.GetRequiredCheckpointPrices(checkpoint);
                collection.RestoreCheckpoint(checkpoint,window is null?null:history.TakeLast(window.Count).ToArray());
            }
            var random=new Random(unchecked((int)anchor.RawTime^monitor.StudyCol.Id));
            using var encoder=new StudyBinaryCodec.Encoder();
            var previous=anchor;
            for(int step=1;step<=horizon;step++)
            {
                ct.ThrowIfCancellationRequested();
                var next=new PriceDataRS(anchor);
                next.PriceDate=PriceBarAggregation.Bounds(DateTimeOffset.FromUnixTimeSeconds(previous.RawTime).UtcDateTime,monitor.Interval).End;
                next.RawTime=new DateTimeOffset(next.PriceDate).ToUnixTimeSeconds();
                if(mode!=1)
                {
                    next.Open=previous.Close;
                    var sample=recent[random.Next(recent.Length)];
                    decimal change=mode==3?Math.Abs(sample.Close-sample.Open)*(random.Next(2)==0?-1:1):mode==2?slope:-slope;
                    next.Close=Round(mode==3?next.Open+change:anchor.Close+step*change);
                    decimal wick=Math.Max(0,range-Math.Abs(next.Close-next.Open));
                    decimal upper=wick*(decimal)random.NextDouble();
                    next.High=Math.Max(next.Open,next.Close)+Round(upper);
                    next.Low=Math.Min(next.Open,next.Close)-Round(wick-upper);
                }
                var output=collection.Calc([new PriceDataRS(next)],0).Single();
                table.Rows.Add(monitor.StudyCol.Id,mode,anchor.RawTime,next.RawTime,next.Open,next.High,next.Low,next.Close,next.Volume,encoder.Encode(output.Studies));
                previous=next;
            }
        }
        await using var db=new SqlConnection(connectionString);
        await db.OpenAsync(ct);
        await using var tx=(SqlTransaction)await db.BeginTransactionAsync(IsolationLevel.Serializable,ct);
        await using var cmd=db.CreateCommand();cmd.Transaction=tx;
        cmd.CommandText="SELECT TOP(0) StudyColId,Mode,AnchorTime,RawTime,[Open],High,Low,[Close],Volume,Studies INTO #Projection FROM dbo.StudyHistoryProjection";
        await cmd.ExecuteNonQueryAsync(ct);
        cmd.Parameters.AddWithValue("@id",monitor.StudyCol.Id);
        cmd.Parameters.AddWithValue("@anchor",anchor.RawTime);
        cmd.Parameters.AddWithValue("@open",anchor.Open);
        cmd.Parameters.AddWithValue("@high",anchor.High);
        cmd.Parameters.AddWithValue("@low",anchor.Low);
        cmd.Parameters.AddWithValue("@close",anchor.Close);
        cmd.Parameters.AddWithValue("@volume",anchor.Volume);
        cmd.Parameters.Add("@studies",SqlDbType.VarBinary,-1).Value=anchorStudies!;
        using var bulk=new SqlBulkCopy(db,SqlBulkCopyOptions.Default,tx){DestinationTableName="#Projection"};
        foreach(DataColumn col in table.Columns)bulk.ColumnMappings.Add(col.ColumnName,col.ColumnName);
        await bulk.WriteToServerAsync(table,ct);
        cmd.CommandText="""
            IF NOT EXISTS(SELECT 1 FROM dbo.StudyHistory WITH(HOLDLOCK) WHERE StudyColId=@id AND RawTime=@anchor AND [Open]=@open AND High=@high AND Low=@low AND [Close]=@close AND Volume=@volume AND Studies=@studies)
                OR EXISTS(SELECT 1 FROM dbo.StudyHistory WITH(HOLDLOCK) WHERE StudyColId=@id AND RawTime>@anchor)
                THROW 51025, 'Study history changed while calculating projections.', 1;
            DELETE dbo.StudyHistoryProjection WHERE StudyColId=@id;
            INSERT dbo.StudyHistoryProjection(StudyColId,Mode,AnchorTime,AnchorChecksum,RawTime,[Open],High,Low,[Close],Volume,Studies)
            SELECT p.StudyColId,p.Mode,p.AnchorTime,BINARY_CHECKSUM(h.[Open],h.High,h.Low,h.[Close],h.Volume,h.Studies),
                p.RawTime,p.[Open],p.High,p.Low,p.[Close],p.Volume,p.Studies
            FROM #Projection p JOIN dbo.StudyHistory h ON h.StudyColId=p.StudyColId AND h.RawTime=@anchor
            WHERE NOT EXISTS(SELECT 1 FROM dbo.StudyHistory WHERE StudyColId=@id AND RawTime>@anchor);
            """;
        await cmd.ExecuteNonQueryAsync(ct);
        await tx.CommitAsync(ct);
    }
}
