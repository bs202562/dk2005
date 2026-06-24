CREATE TABLE RingInfo (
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


INSERT INTO RingInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	0,                        # ItemType
	'브론즈 링',              # Name
	'Bronze Ring',            # EName
	500,                      # Price
	1,                        # Volume
	1,                        # Weight
	1000,                     # Ratio
	'청동으로 만든 낡은 반지',# Description
	80,                       # Durability
	1,                        # ACBonus
	'(INT,20)'                # ReqAbility
);


INSERT INTO RingInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	1,                               # ItemType
	'블랙 링',                       # Name
	'Black Ring',                    # EName
	1000,                            # Price
	1,                               # Volume
	2,                               # Weight
	800,                             # Ratio
	'검은 광석 재질로 만들어진 반지',# Description
	100,                             # Durability
	2,                               # ACBonus
	'(INT,40)'                       # ReqAbility
);


INSERT INTO RingInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	2,                                         # ItemType
	'프리스트 링',                             # Name
	'Priest Ring',                             # EName
	1600,                                      # Price
	1,                                         # Volume
	1,                                         # Weight
	600,                                       # Ratio
	'십자형태의 장식이 달려있는 사제들의 반지',# Description
	150,                                       # Durability
	3,                                         # ACBonus
	'(INT,60)'                                 # ReqAbility
);


INSERT INTO RingInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	3,                                   # ItemType
	'골드 링',                           # Name
	'Gold Ring',                         # EName
	6000,                                # Price
	1,                                   # Volume
	1,                                   # Weight
	400,                                 # Ratio
	'금으로 만들어진 특이한 장식의 반지',# Description
	200,                                 # Durability
	4,                                   # ACBonus
	'(INT,80)'                           # ReqAbility
);


INSERT INTO RingInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	4,                         # ItemType
	'오러스 링',               # Name
	'Aurous Ring',             # EName
	15000,                     # Price
	1,                         # Volume
	2,                         # Weight
	200,                       # Ratio
	'순황금으로 만들어진 반지',# Description
	300,                       # Durability
	5,                         # ACBonus
	'(INT,90)'                 # ReqAbility
);
