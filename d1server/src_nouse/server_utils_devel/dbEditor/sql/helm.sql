CREATE TABLE HelmInfo (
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


INSERT INTO HelmInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	0,                                                                                                                               # ItemType
	'후드',                                                                                                                          # Name
	'Hood',                                                                                                                          # EName
	500,                                                                                                                             # Price
	5,                                                                                                                               # Volume
	2,                                                                                                                               # Weight
	1000,                                                                                                                            # Ratio
	'천으로 감아서 만든 두건이다. 위장을 하거나, 장식 또는 태양열을 막기 위하여 만들어진 것 같다. 방어용으로 만들어진 것 같진 않다.',# Description
	210,                                                                                                                             # Durability
	1,                                                                                                                               # ACBonus
	'(SD,20)'                                                                                                                        # ReqAbility
);


INSERT INTO HelmInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	1,                                                     # ItemType
	'아이언 헬멧',                                         # Name
	'Iron Helmet',                                         # EName
	1000,                                                  # Price
	5,                                                     # Volume
	6,                                                     # Weight
	800,                                                   # Ratio
	'오토바이를 탈때 머리를 보호하기 위하여 만들어진 헬멧',# Description
	300,                                                   # Durability
	2,                                                     # ACBonus
	'(SD,40)'                                              # ReqAbility
);


INSERT INTO HelmInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	2,                                 # ItemType
	'인프라레드 헬멧',                 # Name
	'Infrared Helmet',                 # EName
	4000,                              # Price
	5,                                 # Volume
	4,                                 # Weight
	600,                               # Ratio
	'철로 만들어진 튼튼한 방어용 모자',# Description
	400,                               # Durability
	3,                                 # ACBonus
	'(SD,60)'                          # ReqAbility
);


INSERT INTO HelmInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	3,                                                             # ItemType
	'에임 헬멧',                                                   # Name
	'Aim Helmet',                                                  # EName
	7000,                                                          # Price
	5,                                                             # Volume
	5,                                                             # Weight
	400,                                                           # Ratio
	'야간에 주위의 사물을 인식하게 해주는 적외선 안경이 달린 헬멧',# Description
	550,                                                           # Durability
	4,                                                             # ACBonus
	'(SD,80)'                                                      # ReqAbility
);


INSERT INTO HelmInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	4,                                           # ItemType
	'전투 헬멧',                                 # Name
	'Combat Helmet',                             # EName
	13000,                                       # Price
	5,                                           # Volume
	6,                                           # Weight
	200,                                         # Ratio
	'좀더 정확한 사격을 위한 조준경이 달린 헬멧',# Description
	700,                                         # Durability
	5,                                           # ACBonus
	'(SD,90)'                                    # ReqAbility
);
