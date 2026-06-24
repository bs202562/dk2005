CREATE TABLE TrouserInfo (
	ItemType    tinyint(3) unsigned NOT NULL,
	Name        varchar(30) NOT NULL,
	EName       varchar(30) NOT NULL,
	Price       int(10) unsigned NOT NULL,
	Volume      tinyint(3) unsigned NOT NULL,
	Weight      tinyint(3) unsigned NOT NULL,
	Ratio       smallint(5) NOT NULL,
	Description text NOT NULL,
	Durability  smallint(5) unsigned NOT NULL,
	ACBonus     tinyint(3) unsigned NOT NULL,
	ReqAbility  varchar(50) NOT NULL,
	PRIMARY KEY (ItemType)
);


INSERT INTO TrouserInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	0,                             # ItemType
	'컴뱃 팬츠',                   # Name
	'Combat Pants',                # EName
	1400,                          # Price
	6,                             # Volume
	4,                             # Weight
	30,                            # Ratio
	'쇠뭉치가 달린 전투 바지이다.',# Description
	180,                           # Durability
	5,                             # ACBonus
	''                             # ReqAbility
);


INSERT INTO TrouserInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	1,                  # ItemType
	'플레이트 트라우저',# Name
	'Plate Trouser',    # EName
	1700,               # Price
	6,                  # Volume
	5,                  # Weight
	15,                 # Ratio
	'하의2',            # Description
	200,                # Durability
	6,                  # ACBonus
	''                  # ReqAbility
);
