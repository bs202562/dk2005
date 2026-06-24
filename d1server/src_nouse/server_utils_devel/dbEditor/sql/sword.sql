CREATE TABLE SwordInfo (
	ItemType    tinyint(3) unsigned NOT NULL,
	Name        varchar(30) NOT NULL,
	EName       varchar(30) NOT NULL,
	Price       int(10) unsigned NOT NULL,
	Volume      tinyint(3) unsigned NOT NULL,
	Weight      tinyint(3) unsigned NOT NULL,
	Ratio       smallint(5) NOT NULL,
	Description text NOT NULL,
	Durability  smallint(5) unsigned NOT NULL,
	minDamage   smallint(5) unsigned NOT NULL,
	maxDamage   smallint(5) unsigned NOT NULL,
	ReqAbility  varchar(50) NOT NULL,
	PRIMARY KEY (ItemType)
);


INSERT INTO SwordInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ReqAbility)
VALUES (
	0,                               # ItemType
	'라이트 소드',                   # Name
	'Light Sword',                   # EName
	2000,                            # Price
	3,                               # Volume
	5,                               # Weight
	1000,                            # Ratio
	'가벼운 검신을 가진 초보자용 검',# Description
	700,                             # Durability
	10,                              # minDamage
	15,                              # maxDamage
	'(STR,20)'                       # ReqAbility
);


INSERT INTO SwordInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ReqAbility)
VALUES (
	1,                                # ItemType
	'워 소드',                        # Name
	'War Sword',                      # EName
	5000,                             # Price
	3,                                # Volume
	6,                                # Weight
	800,                              # Ratio
	'아주 긴 검신을 가진 날카로운 검',# Description
	1500,                             # Durability
	15,                               # minDamage
	20,                               # maxDamage
	'(STR,30)'                        # ReqAbility
);


INSERT INTO SwordInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ReqAbility)
VALUES (
	2,                                                      # ItemType
	'뉴 글라디우스',                                        # Name
	'New Gladius',                                          # EName
	12000,                                                  # Price
	3,                                                      # Volume
	7,                                                      # Weight
	600,                                                    # Ratio
	'고대 로마의 군단병들이 사용했던 검의 개조된 형태의 검',# Description
	3000,                                                   # Durability
	20,                                                     # minDamage
	25,                                                     # maxDamage
	'(STR,40)'                                              # ReqAbility
);


INSERT INTO SwordInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ReqAbility)
VALUES (
	3,                                  # ItemType
	'바스타드 소드',                    # Name
	'Bastard Sword',                    # EName
	50000,                              # Price
	6,                                  # Volume
	8,                                  # Weight
	400,                                # Ratio
	'양날검과 긴 자루를 가진 커다란 검',# Description
	5000,                               # Durability
	25,                                 # minDamage
	30,                                 # maxDamage
	'(STR,50)'                          # ReqAbility
);


INSERT INTO SwordInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ReqAbility)
VALUES (
	4,                                                                                                           # ItemType
	'가디스 소드',                                                                                               # Name
	'Sword of Goddess',                                                                                          # EName
	100000,                                                                                                      # Price
	6,                                                                                                           # Volume
	5,                                                                                                           # Weight
	200,                                                                                                         # Ratio
	'여신의 몸체 형상의 손잡이가 달린 날카로운 검이다. 확실하진 않지만 여신의 힘이 깃들여져 있다는 전설이 있다.',# Description
	10000,                                                                                                       # Durability
	30,                                                                                                          # minDamage
	35,                                                                                                          # maxDamage
	'(STR,60)'                                                                                                   # ReqAbility
);
