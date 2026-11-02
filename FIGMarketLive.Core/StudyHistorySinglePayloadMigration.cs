using System.Data;
using FIGCommon.Utilities;
using Microsoft.Data.SqlClient;

namespace FIGMarketLive;

/// <summary>Preserves effective published values before removing the retired override storage.</summary>
public static class StudyHistorySinglePayloadMigration
{
    public static async Task MigrateAsync(string connectionString,CancellationToken ct)
    {
        await using var c=new SqlConnection(connectionString);await c.OpenAsync(ct);
        const string required="SELECT CASE WHEN COL_LENGTH('dbo.StudyHistory','StudiesOverride') IS NOT NULL OR COL_LENGTH('dbo.StudyHistory','StudiesBaseDefinitionHash') IS NOT NULL OR OBJECT_ID('dbo.StudyTailCheckpoint','U') IS NOT NULL THEN 1 ELSE 0 END";
        await using(var check=new SqlCommand(required,c))if(Convert.ToInt32(await check.ExecuteScalarAsync(ct))==0)return;
        await using var tx=(SqlTransaction)await c.BeginTransactionAsync(IsolationLevel.Serializable,ct);
        async Task Execute(string sql)
        {await using var cmd=new SqlCommand(sql,c,tx);await cmd.ExecuteNonQueryAsync(ct);}
        await Execute("""
            SET XACT_ABORT ON;
            DECLARE @Result int;
            EXEC @Result=sys.sp_getapplock @Resource='FIGMarketLive.StudyHistorySchema',@LockMode='Exclusive',@LockOwner='Transaction';
            IF @Result<0 THROW 51155,'Cannot lock study payload migration.',1;
            SELECT TOP(1) Id FROM dbo.StudyHistory WITH(TABLOCKX,HOLDLOCK);
            """);
        // Recheck under the schema lock: another startup may have already migrated it.
        bool overlay;
        await using(var check=new SqlCommand("SELECT COL_LENGTH('dbo.StudyHistory','StudiesOverride')",c,tx))
            overlay=await check.ExecuteScalarAsync(ct) is not (null or DBNull);
        if(overlay)
        {
            await Execute("CREATE TABLE #MergedStudies(Id int PRIMARY KEY,Studies varbinary(max) NOT NULL);");
            long after=long.MinValue;
            using var encoder=new StudyValueCodec.Encoder();
            while(true)
            {
                using var rows=new DataTable();rows.Columns.Add("Id",typeof(int));rows.Columns.Add("Studies",typeof(byte[]));
                await using(var read=new SqlCommand("SELECT TOP(500) Id,Studies,StudiesOverride FROM dbo.StudyHistory WHERE Id>@After AND StudiesOverride IS NOT NULL ORDER BY Id",c,tx))
                {
                    read.Parameters.AddWithValue("@After",after);
                    await using var r=await read.ExecuteReaderAsync(ct);
                    while(await r.ReadAsync(ct))
                    {
                        after=r.GetInt32(0);
                        rows.Rows.Add((int)after,encoder.Encode(StudyValueCodec.Merge((byte[])r[1],(byte[])r[2])));
                    }
                }
                if(rows.Rows.Count==0)break;
                using(var bulk=new SqlBulkCopy(c,SqlBulkCopyOptions.Default,tx){DestinationTableName="#MergedStudies",BulkCopyTimeout=new SqlConnectionStringBuilder(connectionString).CommandTimeout})
                {bulk.ColumnMappings.Add("Id","Id");bulk.ColumnMappings.Add("Studies","Studies");await bulk.WriteToServerAsync(rows,ct);}
                await Execute("UPDATE h SET Studies=m.Studies FROM dbo.StudyHistory h JOIN #MergedStudies m ON m.Id=h.Id; TRUNCATE TABLE #MergedStudies;");
            }
            await Execute("ALTER TABLE dbo.StudyHistory DROP COLUMN StudiesOverride;");
        }
        await Execute("""
            IF COL_LENGTH('dbo.StudyHistory','StudiesBaseDefinitionHash') IS NOT NULL
                ALTER TABLE dbo.StudyHistory DROP COLUMN StudiesBaseDefinitionHash;
            IF OBJECT_ID('dbo.StudyTailCheckpoint','U') IS NOT NULL DROP TABLE dbo.StudyTailCheckpoint;
            UPDATE dbo.StudyHistory SET CheckpointState=NULL,CheckpointSavedAt=NULL,MarketLiveDefinitionHash=NULL,MarketLivePrefixCount=NULL,MarketLivePrefixHash=NULL
                WHERE CheckpointState IS NOT NULL OR MarketLiveDefinitionHash IS NOT NULL OR CheckpointSavedAt IS NOT NULL;
            IF OBJECT_ID('dbo.StudyRegeneration','U') IS NOT NULL DELETE dbo.StudyRegeneration;
            """);
        await tx.CommitAsync(ct);
    }
}
