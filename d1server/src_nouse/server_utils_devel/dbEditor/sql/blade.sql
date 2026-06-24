CREATE TABLE BladeInfo (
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


INSERT INTO BladeInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ReqAbility)
VALUES (
	0,                                                                       # ItemType
	'커틀래스',                                                              # Name
	'Cutlass',                                                               # EName
	1500,                                                                    # Price
	6,                                                                       # Volume
	6,                                                                       # Weight
	1000,                                                                    # Ratio
	'한날의 검신에 둥글게 휘어있는 무거운 검이다. 해적들이 많이 사용하던 도',# Description
	800,                                                                     # Durability
	10,                                                                      # minDamage
	15,                                                                      # maxDamage
	'(STR,20)'                                                               # ReqAbility
);


INSERT INTO BladeInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ReqAbility)
VALUES (
	1,                                                 # ItemType
	'롱 샴셔',                                         # Name
	'Long Shamsheer',                                  # EName
	5000,                                              # Price
	6,                                                 # Volume
	6,                                                 # Weight
	800,                                               # Ratio
	'길며, 얇고 가느다란 도신을 가진 특이한 형태의 도',# Description
	2000,                                              # Durability
	15,                                                # minDamage
	20,                                                # maxDamage
	'(STR,30)'                                         # ReqAbility
);


INSERT INTO BladeInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ReqAbility)
VALUES (
	2,                        # ItemType
	'세버드 블레이드',        # Name
	'Severed Blade',          # EName
	15000,                    # Price
	6,                        # Volume
	7,                        # Weight
	600,                      # Ratio
	'끝이 뭉뚝하게 잘려진 도',# Description
	3200,                     # Durability
	20,                       # minDamage
	25,                       # maxDamage
	'(STR,40)'                # ReqAbility
);


INSERT INTO BladeInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ReqAbility)
VALUES (
	3,                                                                 # ItemType
	'문 블레이드',                                                     # Name
	'Moon Blade',                                                      # EName
	50000,                                                             # Price
	6,                                                                 # Volume
	7,                                                                 # Weight
	400,                                                               # Ratio
	'검신이 둥글게 굽은 도이다. 손잡이 부분이 금으로 이루어진 고급 도',# Description
	4000,                                                              # Durability
	25,                                                                # minDamage
	30,                                                                # maxDamage
	'(STR,40)'                                                         # ReqAbility
);


INSERT INTO BladeInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ReqAbility)
VALUES (
	4,                                                    # ItemType
	'링 블레이드',                                        # Name
	'Ring Blade',                                         # EName
	110000,                                               # Price
	6,                                                    # Volume
	8,                                                    # Weight
	200,                                                  # Ratio
	'검신의 끝 부분에 여러 개의 링이 달린 아주 거대한 도',# Description
	9800,                                                 # Durability
	30,                                                   # minDamage
	35,                                                   # maxDamage
	'(STR,50)'                                            # ReqAbility
);
