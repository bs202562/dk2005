CREATE TABLE ShieldInfo (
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


INSERT INTO ShieldInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	0,                                                                                     # ItemType
	'라운드 쉴드',                                                                         # Name
	'Round Shield',                                                                        # EName
	2000,                                                                                  # Price
	5,                                                                                     # Volume
	8,                                                                                     # Weight
	1000,                                                                                  # Ratio
	'나무재질로 만들어진 기본적인 방패. 다른 방패에 비하여 깨지기 쉬운 기본적인 방패이다.',# Description
	500,                                                                                   # Durability
	1,                                                                                     # ACBonus
	'(STR,20)'                                                                             # ReqAbility
);


INSERT INTO ShieldInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	1,                     # ItemType
	'브론즈 쉴드',         # Name
	'Bronze Shield',       # EName
	3000,                  # Price
	5,                     # Volume
	9,                     # Weight
	800,                   # Ratio
	'구리로 만들어진 방패',# Description
	800,                   # Durability
	2,                     # ACBonus
	'(STR,30)'             # ReqAbility
);


INSERT INTO ShieldInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	2,                                                                                            # ItemType
	'훨 쉴드',                                                                                    # Name
	'Whirl Shield',                                                                               # EName
	7000,                                                                                         # Price
	6,                                                                                            # Volume
	10,                                                                                           # Weight
	600,                                                                                          # Ratio
	'회오리 문양의 커다란 방패. 타워형의 방패로 몸의 대부분을 방어할 수 있다. 재질은 거북 등껍질',# Description
	1200,                                                                                         # Durability
	3,                                                                                            # ACBonus
	'(STR,40)'                                                                                    # ReqAbility
);


INSERT INTO ShieldInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	3,                                                                                                                                  # ItemType
	'스네이크 쉴드',                                                                                                                    # Name
	'Snake Shield',                                                                                                                     # EName
	20000,                                                                                                                              # Price
	6,                                                                                                                                  # Volume
	10,                                                                                                                                 # Weight
	400,                                                                                                                                # Ratio
	'나무를 재질로 하며, 태두리에는 철로 매무새가 되어 있는 방패이다. 방패 중 가장 길고 큰 방패이다. Round Shield보다 내구성이 강하다.',# Description
	1200,                                                                                                                               # Durability
	3,                                                                                                                                  # ACBonus
	'(STR,50)'                                                                                                                          # ReqAbility
);


INSERT INTO ShieldInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	4,                                                                                                              # ItemType
	'소드 쉴드',                                                                                                    # Name
	'Sword Shield',                                                                                                 # EName
	50000,                                                                                                          # Price
	5,                                                                                                              # Volume
	11,                                                                                                             # Weight
	200,                                                                                                            # Ratio
	'팔뚝에 장착하는 중금속의 합금 재질로 만들어진 방패로 끝에는 날카로운 날이 있어 반격을 하기에 유용한 방패이다.',# Description
	3000,                                                                                                           # Durability
	4,                                                                                                              # ACBonus
	'(STR,60)'                                                                                                      # ReqAbility
);


INSERT INTO ShieldInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	5,                                                              # ItemType
	'드래곤 쉴드',                                                  # Name
	'Dragon Shield',                                                # EName
	120000,                                                         # Price
	5,                                                              # Volume
	15,                                                             # Weight
	100,                                                            # Ratio
	'살아 움직이는 용의 문양이 새겨져 있는 견고하게 생긴 방패이다.',# Description
	5000,                                                           # Durability
	6,                                                              # ACBonus
	'(STR,70)'                                                      # ReqAbility
);
