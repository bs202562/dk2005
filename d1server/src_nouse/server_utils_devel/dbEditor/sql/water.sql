CREATE TABLE WaterInfo (
	ItemType    tinyint(3) unsigned NOT NULL,
	Name        varchar(30) NOT NULL,
	EName       varchar(30) NOT NULL,
	Price       int(10) unsigned NOT NULL,
	Volume      tinyint(3) unsigned NOT NULL,
	Weight      tinyint(3) unsigned NOT NULL,
	Ratio       smallint(5) NOT NULL,
	Description text NOT NULL,
	PRIMARY KEY (ItemType)
);


INSERT INTO WaterInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description)
VALUES (
	0,                                                            # ItemType
	'하프 워터 바틀',                                             # Name
	'Half Water Bottle',                                          # EName
	5,                                                            # Price
	1,                                                            # Volume
	1,                                                            # Weight
	0,                                                            # Ratio
	'소량의 물이 들어있는 물병이다. 성수를 만드는 재료로 쓰인다.' # Description
);


INSERT INTO WaterInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description)
VALUES (
	1,                        # ItemType
	'풀 워터 바틀',           # Name
	'Full Water Bottle',      # EName
	15,                       # Price
	1,                        # Volume
	1,                        # Weight
	0,                        # Ratio
	'중량의 물이 들어있는 병' # Description
);


INSERT INTO WaterInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description)
VALUES (
	2,                                      # ItemType
	'라지 워터 바틀',                       # Name
	'Large Half Water Bottle',              # EName
	40,                                     # Price
	1,                                      # Volume
	1,                                      # Weight
	0,                                      # Ratio
	'다량의 물이 담겨있는 커다란 물병이다.' # Description
);
