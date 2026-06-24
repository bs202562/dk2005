CREATE TABLE ShoesInfo (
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


INSERT INTO ShoesInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	0,                              # ItemType
	'라이트 슈즈',                  # Name
	'Light Shoes',                  # EName
	700,                            # Price
	5,                              # Volume
	1,                              # Weight
	0,                              # Ratio
	'가죽으로 만들어진 가벼운 신발',# Description
	120,                            # Durability
	1,                              # ACBonus
	'(SD,20)'                       # ReqAbility
);


INSERT INTO ShoesInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	1,                                            # ItemType
	'레더 슈즈',                                  # Name
	'Leather Shoes',                              # EName
	1000,                                         # Price
	5,                                            # Volume
	1,                                            # Weight
	0,                                            # Ratio
	'두터운 가죽으로 만들어진 무겁고 튼튼한 신발',# Description
	150,                                          # Durability
	2,                                            # ACBonus
	'(SD,40)'                                     # ReqAbility
);


INSERT INTO ShoesInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	2,                                # ItemType
	'스틸 슈즈',                      # Name
	'Steel Shoes',                    # EName
	2000,                             # Price
	5,                                # Volume
	2,                                # Weight
	0,                                # Ratio
	'구두 앞 축을 강철로 만든 전투화',# Description
	200,                              # Durability
	3,                                # ACBonus
	'(SD,60)'                         # ReqAbility
);


INSERT INTO ShoesInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	3,                                      # ItemType
	'컴벳 슈즈',                            # Name
	'Combat Shoes',                         # EName
	10000,                                  # Price
	5,                                      # Volume
	3,                                      # Weight
	0,                                      # Ratio
	'군인들이 신고 다니는 튼튼한 강철 장화',# Description
	500,                                    # Durability
	4,                                      # ACBonus
	'(SD,80)'                               # ReqAbility
);
