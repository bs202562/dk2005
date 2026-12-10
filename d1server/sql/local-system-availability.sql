-- Local Windows database seed from the archived DarkEden system settings.
-- Preserve values already configured for this database.
ALTER TABLE SystemAvailabilities MODIFY Available VARCHAR(3) DEFAULT NULL;

INSERT INTO SystemAvailabilities (ID, Available) VALUES
    (0, '1'), (1, '1'), (2, '1'), (3, '1'), (4, '1'), (5, '1'), (6, '1'),
    (7, '1'), (8, '1'), (9, '1'), (10, '1'), (11, '1'), (12, '1'), (13, '1'),
    (888, '127'), (999, '127')
ON DUPLICATE KEY UPDATE ID = VALUES(ID);
