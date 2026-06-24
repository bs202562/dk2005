CREATE TABLE BeltInfo (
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
	PocketCount tinyint(3) unsigned NOT NULL,
	PRIMARY KEY (ItemType)
);


INSERT INTO BeltInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,PocketCount)
VALUES (
	0,                                                       # ItemType
	'벨트(2)',                                               # Name
	'Belt(2)',                                               # EName
	2000,                                                    # Price
	5,                                                       # Volume
	3,                                                       # Weight
	0,                                                       # Ratio
	'가장 기본적인 벨트로 휴대용 아이템을 꽂아 다닐 수 있다',# Description
	1000,                                                    # Durability
	2,                                                       # ACBonus
	2                                                        # PocketCount
);


INSERT INTO BeltInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,PocketCount)
VALUES (
	1,                                                                                         # ItemType
	'벨트(4)',                                                                                 # Name
	'Belt(4)',                                                                                 # EName
	10000,                                                                                     # Price
	5,                                                                                         # Volume
	4,                                                                                         # Weight
	0,                                                                                         # Ratio
	'기본 벨트에서 포켓이 두 개 더 달린 벨트이다. 더 많은 휴대용 아이템을 가지고 다닐 수 있다',# Description
	2000,                                                                                      # Durability
	4,                                                                                         # ACBonus
	4                                                                                          # PocketCount
);


INSERT INTO BeltInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,PocketCount)
VALUES (
	2,                                                                   # ItemType
	'벨트(6)',                                                           # Name
	'Belt(6)',                                                           # EName
	50000,                                                               # Price
	5,                                                                   # Volume
	5,                                                                   # Weight
	0,                                                                   # Ratio
	'중형 벨트에서 가슴으로 이어지는 보호대에 포켓이 2개 달린 벨트이다.',# Description
	3000,                                                                # Durability
	6,                                                                   # ACBonus
	6                                                                    # PocketCount
);


INSERT INTO BeltInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,PocketCount)
VALUES (
	3,                                                                  # ItemType
	'벨트(8)',                                                          # Name
	'Belt(8)',                                                          # EName
	250000,                                                             # Price
	5,                                                                  # Volume
	6,                                                                  # Weight
	0,                                                                  # Ratio
	'중형 벨트에서 가슴으로 이어지는 보호대에 포켓이 4개 달린 벨트이다',# Description
	4000,                                                               # Durability
	8,                                                                  # ACBonus
	8                                                                   # PocketCount
);
