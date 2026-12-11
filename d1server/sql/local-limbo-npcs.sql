-- Bind the existing Linbao spawn scripts to their native NPC models.
-- NPC names are the original byte strings used as keys in Triggers.
-- The two gangster scripts share the native gangster model (Creature 635).
INSERT INTO NPC
    (Name, NPCID, SpriteType, Race, MainColor, SubColor, ZoneID,
     ClanType, ShowInMinimap, Description, TaxingCastleZoneID)
SELECT CONVERT(UNHEX(spawn.NameHex) USING latin1), spawn.NPCID, spawn.SpriteType,
       1, 1, 1, spawn.ZoneID, 0, 1, '', 0
FROM (
    SELECT 'BBFDBCB1B0A1B0D4C1D6C0CE' AS NameHex, 636 AS NPCID, 137 AS SpriteType,
           21 AS ZoneID, 1506 AS SpawnTrigger
    UNION ALL SELECT 'BEE7BEC6C4A1', 635, 136, 22, 1419
    UNION ALL SELECT 'B0C7B4DE', 635, 136, 24, 1492
) AS spawn
WHERE EXISTS (
    SELECT 1 FROM Triggers t
    WHERE t.TriggerID = spawn.SpawnTrigger AND HEX(t.NPC) = spawn.NameHex
      AND t.TriggerType = 'NPC' AND t.Conditions LIKE '%AtFirst%'
      AND t.Actions LIKE '%SetPosition%'
)
AND NOT EXISTS (SELECT 1 FROM NPC n WHERE HEX(n.Name) = spawn.NameHex);
