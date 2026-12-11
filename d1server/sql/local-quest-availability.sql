-- The local database predates ADVANCE_ENABLE. These quest definitions ship
-- with the server, so enable the three advancement quest chains locally.
INSERT INTO AttrInfo (attrID, attr1, attr2, comm)
SELECT 207, 1, 0, 'ADVANCE_ENABLE'
WHERE NOT EXISTS (SELECT 1 FROM AttrInfo WHERE attrID = 207);
