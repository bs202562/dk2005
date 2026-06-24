CREATE TABLE TRInfo (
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


INSERT INTO TRInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ToHitBonus,Range,ReqAbility)
VALUES (
	0,                                                                              # ItemType
	'TR-95',                                                                        # Name
	'TR-95',                                                                        # EName
	1700,                                                                           # Price
	6,                                                                              # Volume
	7,                                                                              # Weight
	1000,                                                                           # Ratio
	'기본적인 라이플로 4배경 스코프가 달려있다. 발사시 들리는 소음이 큰 것이 단점.',# Description
	850,                                                                            # Durability
	10,                                                                             # minDamage
	16,                                                                             # maxDamage
	1,                                                                              # ToHitBonus
	6,                                                                              # Range
	'(DEX,20)'                                                                      # ReqAbility
);


INSERT INTO TRInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ToHitBonus,Range,ReqAbility)
VALUES (
	1,                                                                      # ItemType
	'TR-R59',                                                               # Name
	'TR-R59',                                                               # EName
	6000,                                                                   # Price
	6,                                                                      # Volume
	6,                                                                      # Weight
	800,                                                                    # Ratio
	'6배경 스코프가 달려있는 라이플. DN33의 개조된 형태로 약간 가벼워졌다.',# Description
	2300,                                                                   # Durability
	16,                                                                     # minDamage
	18,                                                                     # maxDamage
	2,                                                                      # ToHitBonus
	6,                                                                      # Range
	'(DEX,40)'                                                              # ReqAbility
);


INSERT INTO TRInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ToHitBonus,Range,ReqAbility)
VALUES (
	2,                                                 # ItemType
	'TR-L61',                                          # Name
	'TR-L61',                                          # EName
	20000,                                             # Price
	6,                                                 # Volume
	6,                                                 # Weight
	600,                                               # Ratio
	'8배경 스코프가 달려있고, 아주 가벼운 라이플이다.',# Description
	4200,                                              # Durability
	18,                                                # minDamage
	23,                                                # maxDamage
	3,                                                 # ToHitBonus
	7,                                                 # Range
	'(DEX,60)'                                         # ReqAbility
);


INSERT INTO TRInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ToHitBonus,Range,ReqAbility)
VALUES (
	3,                                                         # ItemType
	'TR-P99',                                                  # Name
	'TR-P99',                                                  # EName
	60000,                                                     # Price
	6,                                                         # Volume
	7,                                                         # Weight
	400,                                                       # Ratio
	'99년식 라이플로 8배경 스코프에 탈착식 받침대를 갖추었다.',# Description
	6000,                                                      # Durability
	23,                                                        # minDamage
	28,                                                        # maxDamage
	4,                                                         # ToHitBonus
	7,                                                         # Range
	'(DEX,80)'                                                 # ReqAbility
);


INSERT INTO TRInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ToHitBonus,Range,ReqAbility)
VALUES (
	4,                                                               # ItemType
	'TR-TS900',                                                      # Name
	'TR-TS900',                                                      # EName
	140000,                                                          # Price
	6,                                                               # Volume
	7,                                                               # Weight
	200,                                                             # Ratio
	'4~16배경까지 조절할 수 있으며, 아주 작은 발사음을 가진 총이다.',# Description
	10500,                                                           # Durability
	30,                                                              # minDamage
	35,                                                              # maxDamage
	5,                                                               # ToHitBonus
	8,                                                               # Range
	'(DEX,90)'                                                       # ReqAbility
);
