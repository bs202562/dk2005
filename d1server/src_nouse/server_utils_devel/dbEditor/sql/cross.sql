CREATE TABLE CrossInfo (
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
	MPBonus     tinyint(4) NOT NULL,
	ReqAbility  varchar(50) NOT NULL,
	PRIMARY KEY (ItemType)
);


INSERT INTO CrossInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,MPBonus,ReqAbility)
VALUES (
	0,                                      # ItemType
	'아이언 메이스',                        # Name
	'Iron Mace',                            # EName
	2000,                                   # Price
	6,                                      # Volume
	3,                                      # Weight
	1000,                                   # Ratio
	'끝이 묵직한 철뭉치가 달린 몽둥이이다.',# Description
	300,                                    # Durability
	3,                                      # minDamage
	6,                                      # maxDamage
	5,                                      # MPBonus
	'(INT,20)'                              # ReqAbility
);


INSERT INTO CrossInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,MPBonus,ReqAbility)
VALUES (
	1,                                                        # ItemType
	'라틴 크로스',                                            # Name
	'Latin Cross',                                            # EName
	7000,                                                     # Price
	6,                                                        # Volume
	4,                                                        # Weight
	800,                                                      # Ratio
	'로마의 성직자들이 썼던 십자가의 모양을 가진 메이스이다.',# Description
	500,                                                      # Durability
	6,                                                        # minDamage
	9,                                                        # maxDamage
	10,                                                       # MPBonus
	'(INT,30)'                                                # ReqAbility
);


INSERT INTO CrossInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,MPBonus,ReqAbility)
VALUES (
	2,                                                        # ItemType
	'패션 크로스',                                            # Name
	'Passion Cross',                                          # EName
	20000,                                                    # Price
	6,                                                        # Volume
	5,                                                        # Weight
	600,                                                      # Ratio
	'성자들의 고통을 상징하는 십자가 문양을 가진 메이스이다.',# Description
	700,                                                      # Durability
	9,                                                        # minDamage
	12,                                                       # maxDamage
	20,                                                       # MPBonus
	'(INT,40)'                                                # ReqAbility
);


INSERT INTO CrossInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,MPBonus,ReqAbility)
VALUES (
	3,                                                                             # ItemType
	'기리시단 크로스',                                                             # Name
	'Girisidan  Cross',                                                            # EName
	50000,                                                                         # Price
	6,                                                                             # Volume
	5,                                                                             # Weight
	400,                                                                           # Ratio
	'돗토리(지명)의 기리시단 성직자들이 즐겨쓰는 십자가의 문양이 달린 메이스이다.',# Description
	1200,                                                                          # Durability
	12,                                                                            # minDamage
	15,                                                                            # maxDamage
	40,                                                                            # MPBonus
	'(INT,50)'                                                                     # ReqAbility
);


INSERT INTO CrossInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,MPBonus,ReqAbility)
VALUES (
	4,                                                                                       # ItemType
	'에피스코펄 크로스',                                                                     # Name
	'Episcopal Cross',                                                                       # EName
	250000,                                                                                  # Price
	6,                                                                                       # Volume
	4,                                                                                       # Weight
	200,                                                                                     # Ratio
	'교회의 주교들이 쓰던 십자가이다. 주교들의 성력이 담겨있어 자신의 성력을 증폭시켜 준다.',# Description
	3000,                                                                                    # Durability
	15,                                                                                      # minDamage
	18,                                                                                      # maxDamage
	60,                                                                                      # MPBonus
	'(INT,60)'                                                                               # ReqAbility
);
