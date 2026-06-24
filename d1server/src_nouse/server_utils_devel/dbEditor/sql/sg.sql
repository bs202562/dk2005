CREATE TABLE SGInfo (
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


INSERT INTO SGInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ToHitBonus,Range,ReqAbility)
VALUES (
	0,                                                                       # ItemType
	'SG-7',                                                                  # Name
	'SG-7',                                                                  # EName
	1500,                                                                    # Price
	6,                                                                       # Volume
	6,                                                                       # Weight
	1000,                                                                    # Ratio
	'단발형, 비자동의 기본적인 샷건으로 내구성이 약하며, 정확도도 떨어진다.',# Description
	800,                                                                     # Durability
	13,                                                                      # minDamage
	18,                                                                      # maxDamage
	1,                                                                       # ToHitBonus
	4,                                                                       # Range
	'(DEX,20)'                                                               # ReqAbility
);


INSERT INTO SGInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ToHitBonus,Range,ReqAbility)
VALUES (
	1,                                                     # ItemType
	'SG-AC21',                                             # Name
	'SG-AC21',                                             # EName
	5000,                                                  # Price
	6,                                                     # Volume
	6,                                                     # Weight
	800,                                                   # Ratio
	'SG-B7의 개량된 형태로, 정확성이 업그레이드된 총이다.',# Description
	2000,                                                  # Durability
	18,                                                    # minDamage
	23,                                                    # maxDamage
	2,                                                     # ToHitBonus
	4,                                                     # Range
	'(DEX,40)'                                             # ReqAbility
);


INSERT INTO SGInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ToHitBonus,Range,ReqAbility)
VALUES (
	2,                                                                                 # ItemType
	'SG-LE97',                                                                         # Name
	'SG-LE97',                                                                         # EName
	15000,                                                                             # Price
	6,                                                                                 # Volume
	5,                                                                                 # Weight
	600,                                                                               # Ratio
	'특수한 재질로 만들어 가벼운 것에 반해 내구성도 강하며, 조작성이 간편한 모델이다.',# Description
	3200,                                                                              # Durability
	23,                                                                                # minDamage
	27,                                                                                # maxDamage
	3,                                                                                 # ToHitBonus
	5,                                                                                 # Range
	'(DEX,60)'                                                                         # ReqAbility
);


INSERT INTO SGInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ToHitBonus,Range,ReqAbility)
VALUES (
	3,                                                         # ItemType
	'SG-HA99',                                                 # Name
	'SG-HA99',                                                 # EName
	50000,                                                     # Price
	6,                                                         # Volume
	7,                                                         # Weight
	400,                                                       # Ratio
	'중량 4Kg의 무거운 총이다. 내구성이 강하며 정확도가 좋다.',# Description
	2000,                                                      # Durability
	27,                                                        # minDamage
	32,                                                        # maxDamage
	4,                                                         # ToHitBonus
	5,                                                         # Range
	'(DEX,70)'                                                 # ReqAbility
);


INSERT INTO SGInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ToHitBonus,Range,ReqAbility)
VALUES (
	4,                                                                 # ItemType
	'SG-N2000',                                                        # Name
	'SG-N2000',                                                        # EName
	110000,                                                            # Price
	6,                                                                 # Volume
	6,                                                                 # Weight
	200,                                                               # Ratio
	'특수 재질로 만들어져 가볍고, 정확성이 아주 뛰어난 최신 모델이다.',# Description
	2000,                                                              # Durability
	32,                                                                # minDamage
	40,                                                                # maxDamage
	5,                                                                 # ToHitBonus
	6,                                                                 # Range
	'(DEX,80)'                                                         # ReqAbility
);
