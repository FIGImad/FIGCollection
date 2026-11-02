SET XACT_ABORT ON;
SET ANSI_NULLS ON;
SET QUOTED_IDENTIFIER ON;
BEGIN TRANSACTION;
DECLARE @Lock int;
EXEC @Lock=sys.sp_getapplock @Resource='FIGMarketLive.PriceEvents',@LockMode='Exclusive',@LockOwner='Transaction';
IF @Lock<0 THROW 51100,'Cannot lock price event schema.',1;
IF OBJECT_ID('dbo.Event','U') IS NULL
    CREATE TABLE dbo.Event(Id int IDENTITY PRIMARY KEY,EventType varchar(50) NOT NULL,EventId varchar(100) NOT NULL,
        Message varchar(256) NOT NULL,[TimeStamp] datetime NOT NULL,CONSTRAINT UX_Event_MarketLive UNIQUE(EventType,EventId));
IF COL_LENGTH('dbo.Event','Id') IS NULL OR COL_LENGTH('dbo.Event','EventType') IS NULL OR COL_LENGTH('dbo.Event','EventId') IS NULL
    OR COL_LENGTH('dbo.Event','Message') IS NULL OR COL_LENGTH('dbo.Event','TimeStamp') IS NULL
    THROW 51101,'dbo.Event is incompatible; Id, EventType, EventId, Message and TimeStamp are required.',1;
-- Small Event tables can otherwise choose a clustered scan under HOLDLOCK.
-- Concurrent datasets then acquire overlapping ranges on PK_Event. Reuse a
-- suitable existing lookup index and explicitly use it in both upsert steps.
DECLARE @EventIndex sysname;
SELECT TOP(1) @EventIndex=i.name FROM sys.indexes i
WHERE i.object_id=OBJECT_ID('dbo.Event') AND i.is_disabled=0 AND i.has_filter=0 AND i.type=2
    AND EXISTS(SELECT 1 FROM sys.index_columns ic JOIN sys.columns c ON c.object_id=ic.object_id AND c.column_id=ic.column_id
        WHERE ic.object_id=i.object_id AND ic.index_id=i.index_id AND ic.key_ordinal=1 AND c.name='EventType')
    AND EXISTS(SELECT 1 FROM sys.index_columns ic JOIN sys.columns c ON c.object_id=ic.object_id AND c.column_id=ic.column_id
        WHERE ic.object_id=i.object_id AND ic.index_id=i.index_id AND ic.key_ordinal=2 AND c.name='EventId')
ORDER BY i.is_unique DESC,i.index_id;
IF @EventIndex IS NULL
BEGIN
    CREATE INDEX IX_Event_MarketLiveLookup ON dbo.Event(EventType,EventId);
    SET @EventIndex='IX_Event_MarketLiveLookup';
END;
DECLARE @Trigger nvarchar(max)=N'CREATE OR ALTER TRIGGER dbo.trigMarketLivePriceDataChange ON dbo.PriceData AFTER INSERT,UPDATE,DELETE AS
BEGIN
    SET NOCOUNT ON;
    DECLARE @Changed TABLE(DataSetId int PRIMARY KEY,FirstRawTime bigint);
    INSERT @Changed
    SELECT DataSetId,MIN(RawTime) FROM (
        SELECT DataSetId,RawTime FROM
            (SELECT DataSetId,RawTime,[Open],High,Low,[Close],Volume FROM inserted
             EXCEPT SELECT DataSetId,RawTime,[Open],High,Low,[Close],Volume FROM deleted) a
        UNION ALL
        SELECT DataSetId,RawTime FROM
            (SELECT DataSetId,RawTime,[Open],High,Low,[Close],Volume FROM deleted
             EXCEPT SELECT DataSetId,RawTime,[Open],High,Low,[Close],Volume FROM inserted) b
    ) changed GROUP BY DataSetId;
    IF NOT EXISTS(SELECT 1 FROM @Changed) RETURN;
    DECLARE @Version varchar(36)=CONVERT(varchar(36),NEWID());
    UPDATE e SET [TimeStamp]=GETDATE(),
        Message=CONCAT(''FirstRawTime='',c.FirstRawTime,'';Version='',@Version)
    FROM @Changed c INNER LOOP JOIN dbo.Event e WITH(UPDLOCK,HOLDLOCK,INDEX(__EVENT_INDEX__)) ON e.EventType=''MARKETLIVE_PRICEDATA'' AND e.EventId=CONVERT(varchar(100),c.DataSetId)
    OPTION(FORCE ORDER,MAXDOP 1);
    INSERT dbo.Event(EventType,EventId,Message,[TimeStamp])
        SELECT ''MARKETLIVE_PRICEDATA'',CONVERT(varchar(100),c.DataSetId),CONCAT(''FirstRawTime='',c.FirstRawTime,'';Version='',@Version),GETDATE()
        FROM @Changed c WHERE NOT EXISTS(SELECT 1 FROM dbo.Event e WITH(UPDLOCK,HOLDLOCK,INDEX(__EVENT_INDEX__),FORCESEEK)
            WHERE e.EventType=''MARKETLIVE_PRICEDATA'' AND e.EventId=CONVERT(varchar(100),c.DataSetId)) OPTION(MAXDOP 1);
END';
SET @Trigger=REPLACE(@Trigger,N'__EVENT_INDEX__',QUOTENAME(@EventIndex));
EXEC sys.sp_executesql @Trigger;
ENABLE TRIGGER dbo.trigMarketLivePriceDataChange ON dbo.PriceData;
COMMIT;
