CREATE TABLE CoatInfo (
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


INSERT INTO CoatInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	0,                              # ItemType
	'컴뱃 메일',                    # Name
	'Combat Mail',                  # EName
	1500,                           # Price
	6,                              # Volume
	5,                              # Weight
	30,                             # Ratio
	'쇠뭉치들이 달린 전투 갑옷이다',# Description
	200,                            # Durability
	6,                              # ACBonus
	''                              # ReqAbility
);


INSERT INTO CoatInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	1,              # ItemType
	'플레이트 메일',# Name
	'Plate Mail',   # EName
	2500,           # Price
	6,              # Volume
	6,              # Weight
	15,             # Ratio
	'상의2',        # Description
	300,            # Durability
	7,              # ACBonus
	''              # ReqAbility
);
