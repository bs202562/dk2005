CREATE TABLE MotorcycleInfo (
	ItemType    tinyint(3) unsigned NOT NULL,
	Name        varchar(30) NOT NULL,
	EName       varchar(30) NOT NULL,
	Price       int(10) unsigned NOT NULL,
	Volume      tinyint(3) unsigned NOT NULL,
	Weight      tinyint(3) unsigned NOT NULL,
	Ratio       smallint(5) NOT NULL,
	Description text NOT NULL,
	Durability  smallint(5) unsigned NOT NULL,
	CC          smallint(5) unsigned NOT NULL,
	PRIMARY KEY (ItemType)
);


INSERT INTO MotorcycleInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,CC)
VALUES (
	0,         # ItemType
	'스콜피언',# Name
	'Scorpion',# EName
	24000,     # Price
	0,         # Volume
	0,         # Weight
	0,         # Ratio
	'스콜피언',# Description
	300,       # Durability
	80         # CC
);


INSERT INTO MotorcycleInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,CC)
VALUES (
	1,         # ItemType
	'호크아이',# Name
	'Hawkeye', # EName
	40000,     # Price
	0,         # Volume
	0,         # Weight
	0,         # Ratio
	'호크아이',# Description
	400,       # Durability
	100        # CC
);


INSERT INTO MotorcycleInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,CC)
VALUES (
	2,        # ItemType
	'피닉스', # Name
	'Phoenix',# EName
	60000,    # Price
	0,        # Volume
	0,        # Weight
	0,        # Ratio
	'피닉스', # Description
	500,      # Durability
	120       # CC
);


INSERT INTO MotorcycleInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,CC)
VALUES (
	3,            # ItemType
	'썬더버드',   # Name
	'ThunderBird',# EName
	80000,        # Price
	0,            # Volume
	0,            # Weight
	0,            # Ratio
	'썬더버드',   # Description
	600,          # Durability
	150           # CC
);


INSERT INTO MotorcycleInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,CC)
VALUES (
	4,          # ItemType
	'엔젤 윙',  # Name
	'AngelWing',# EName
	120000,     # Price
	0,          # Volume
	0,          # Weight
	0,          # Ratio
	'엔젤 윙',  # Description
	700,        # Durability
	200         # CC
);
