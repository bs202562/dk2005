CREATE TABLE SMGInfo (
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


INSERT INTO SMGInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ToHitBonus,Range,ReqAbility)
VALUES (
	0,                                                               # ItemType
	'SMG-5',                                                         # Name
	'SMG-5',                                                         # EName
	1500,                                                            # Price
	6,                                                               # Volume
	6,                                                               # Weight
	1000,                                                            # Ratio
	'빠른 탄속과 발사속도를 낼 수 있는 기본적인 자동 소총 모델이다.',# Description
	900,                                                             # Durability
	11,                                                              # minDamage
	15,                                                              # maxDamage
	1,                                                               # ToHitBonus
	4,                                                               # Range
	'(DEX,20)'                                                       # ReqAbility
);


INSERT INTO SMGInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ToHitBonus,Range,ReqAbility)
VALUES (
	1,                                                                                                                       # ItemType
	'SMG-BS45',                                                                                                              # Name
	'SMG-BS45',                                                                                                              # EName
	6000,                                                                                                                    # Price
	6,                                                                                                                       # Volume
	7,                                                                                                                       # Weight
	800,                                                                                                                     # Ratio
	'특이한 개머리판과 빠른 탄속을 내기 위한 육중한 총신을 가진 총이다. 정확도를 높이기 위해서 작은 스코프가 장착되어 있다.',# Description
	2000,                                                                                                                    # Durability
	15,                                                                                                                      # minDamage
	19,                                                                                                                      # maxDamage
	2,                                                                                                                       # ToHitBonus
	4,                                                                                                                       # Range
	'(DEX,40)'                                                                                                               # ReqAbility
);


INSERT INTO SMGInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ToHitBonus,Range,ReqAbility)
VALUES (
	2,                                                                                                                                                         # ItemType
	'SMG-HA85',                                                                                                                                                # Name
	'SMG-HA85',                                                                                                                                                # EName
	17000,                                                                                                                                                     # Price
	6,                                                                                                                                                         # Volume
	8,                                                                                                                                                         # Weight
	600,                                                                                                                                                       # Ratio
	'아주 육중하게 생긴 자동소총이다. 생긴 것과는 다르게 아주 안정적인 감으로 난사할 수 있으며, 빠른 발사속도를 자랑한다. 단점이라면 무게가 너무 무겁다는 것.',# Description
	3200,                                                                                                                                                      # Durability
	19,                                                                                                                                                        # minDamage
	22,                                                                                                                                                        # maxDamage
	3,                                                                                                                                                         # ToHitBonus
	5,                                                                                                                                                         # Range
	'(DEX,60)'                                                                                                                                                 # ReqAbility
);


INSERT INTO SMGInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ToHitBonus,Range,ReqAbility)
VALUES (
	3,                                                                                        # ItemType
	'SMG-AM100',                                                                              # Name
	'SMG-AM100',                                                                              # EName
	55000,                                                                                    # Price
	6,                                                                                        # Volume
	7,                                                                                        # Weight
	400,                                                                                      # Ratio
	'내구성이 아주 좋고 빠른 발사속도를 가진 모델이다. 신소재를 사용하여 특이한 빛깔을 띈다.',# Description
	7000,                                                                                     # Durability
	22,                                                                                       # minDamage
	28,                                                                                       # maxDamage
	4,                                                                                        # ToHitBonus
	5,                                                                                        # Range
	'(DEX,80)'                                                                                # ReqAbility
);


INSERT INTO SMGInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,minDamage,maxDamage,ToHitBonus,Range,ReqAbility)
VALUES (
	4,                                                                                                                  # ItemType
	'SMG-S2000',                                                                                                        # Name
	'SMG-S2000',                                                                                                        # EName
	110000,                                                                                                             # Price
	6,                                                                                                                  # Volume
	8,                                                                                                                  # Weight
	200,                                                                                                                # Ratio
	'최신형 자동소총 모델이다. 내구성, 탄속, 연사속도, 무게, 정확성에 있어서 평균적으로 좋은 수치를 나타내는 모델이다.',# Description
	9900,                                                                                                               # Durability
	28,                                                                                                                 # minDamage
	35,                                                                                                                 # maxDamage
	5,                                                                                                                  # ToHitBonus
	6,                                                                                                                  # Range
	'(DEX,90)'                                                                                                          # ReqAbility
);
