CREATE TABLE ARInfo (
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
	ToHitBonus  tinyint(3) unsigned NOT NULL,
	Range       tinyint(3) unsigned NOT NULL,
	ReqAbility  varchar(50) NOT NULL,
	PRIMARY KEY (ItemType)
);


INSERT INTO ARInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ToHitBonus,Range,ReqAbility)
VALUES (
	0,                                                                           # ItemType
	'AR-95',                                                                     # Name
	'AR-95',                                                                     # EName
	1700,                                                                        # Price
	6,                                                                           # Volume
	7,                                                                           # Weight
	1000,                                                                        # Ratio
	'기본적인 소총으로 군대의 보병들에게 지급되는 총. 무겁고 정확도가 떨어진다.',# Description
	850,                                                                         # Durability
	11,                                                                          # minDamage
	15,                                                                          # maxDamage
	1,                                                                           # ToHitBonus
	6,                                                                           # Range
	'(DEX,20)'                                                                   # ReqAbility
);


INSERT INTO ARInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ToHitBonus,Range,ReqAbility)
VALUES (
	1,                                                                      # ItemType
	'AR-L591',                                                              # Name
	'AR-L591',                                                              # EName
	6000,                                                                   # Price
	6,                                                                      # Volume
	6,                                                                      # Weight
	800,                                                                    # Ratio
	'특수부대의 요원들이 주로 사용하는 기본 소총으로 가벼운 것이 장점이다.',# Description
	2150,                                                                   # Durability
	15,                                                                     # minDamage
	18,                                                                     # maxDamage
	2,                                                                      # ToHitBonus
	6,                                                                      # Range
	'(DEX,40)'                                                              # ReqAbility
);


INSERT INTO ARInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ToHitBonus,Range,ReqAbility)
VALUES (
	2,                                                                                # ItemType
	'AR-LA',                                                                          # Name
	'AR-LA',                                                                          # EName
	20000,                                                                            # Price
	6,                                                                                # Volume
	6,                                                                                # Weight
	600,                                                                              # Ratio
	'가벼운 개머리판을 가진 총. 가볍고 연사시 총의 떨림이 적어 정확도가 좋은 총이다.',# Description
	3300,                                                                             # Durability
	18,                                                                               # minDamage
	22,                                                                               # maxDamage
	3,                                                                                # ToHitBonus
	7,                                                                                # Range
	'(DEX,60)'                                                                        # ReqAbility
);


INSERT INTO ARInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ToHitBonus,Range,ReqAbility)
VALUES (
	3,                                                        # ItemType
	'AR-C2000',                                               # Name
	'AR-C2000',                                               # EName
	54000,                                                    # Price
	6,                                                        # Volume
	7,                                                        # Weight
	400,                                                      # Ratio
	'테러범들이 사용하는 총으로 조립이 가능한 휴대식 총이다.',# Description
	7500,                                                     # Durability
	22,                                                       # minDamage
	28,                                                       # maxDamage
	4,                                                        # ToHitBonus
	7,                                                        # Range
	'(DEX,80)'                                                # ReqAbility
);


INSERT INTO ARInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ToHitBonus,Range,ReqAbility)
VALUES (
	4,                                                                                                             # ItemType
	'AR-NU01',                                                                                                     # Name
	'AR-NU01',                                                                                                     # EName
	115000,                                                                                                        # Price
	6,                                                                                                             # Volume
	8,                                                                                                             # Weight
	200,                                                                                                           # Ratio
	'총탄을 엄청나게 회전시킴으로 높은 파괴력을 자랑하는 총이다. 정확도가 약간 떨어지나, 크게 문제가 되진 않는다.',# Description
	10000,                                                                                                         # Durability
	28,                                                                                                            # minDamage
	33,                                                                                                            # maxDamage
	5,                                                                                                             # ToHitBonus
	8,                                                                                                             # Range
	'(DEX,90)'                                                                                                     # ReqAbility
);
