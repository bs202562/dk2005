CREATE TABLE GloveInfo (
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


INSERT INTO GloveInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	0,                            # ItemType
	'블랙 글러브',                # Name
	'Black Glove',                # EName
	800,                          # Price
	5,                            # Volume
	3,                            # Weight
	1000,                         # Ratio
	'검은 가죽으로 만들어진 장갑',# Description
	200,                          # Durability
	1,                            # ACBonus
	'(SD,20)'                     # ReqAbility
);


INSERT INTO GloveInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	1,                                                             # ItemType
	'브론즈 건틀렛',                                               # Name
	'Bronze Gauntlet',                                             # EName
	2000,                                                          # Price
	5,                                                             # Volume
	4,                                                             # Weight
	800,                                                           # Ratio
	'청동 판금을 사용하여 만든 장갑으로 손목 부위까지 보호해준다.',# Description
	250,                                                           # Durability
	2,                                                             # ACBonus
	'(SD,30)'                                                      # ReqAbility
);


INSERT INTO GloveInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	2,                                                                                                                  # ItemType
	'프리스트 글러브',                                                                                                  # Name
	'Preist Glove',                                                                                                     # EName
	5000,                                                                                                               # Price
	5,                                                                                                                  # Volume
	5,                                                                                                                  # Weight
	600,                                                                                                                # Ratio
	'사제들이 쓰던 성스러운 기운이 베어있는 장갑이다. 손등 부위에는 얇은 철 재질이며 손목 부위는 휜 가죽으로 되어있다.',# Description
	300,                                                                                                                # Durability
	3,                                                                                                                  # ACBonus
	'(INT,40)'                                                                                                          # ReqAbility
);


INSERT INTO GloveInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	3,                                                                                                                            # ItemType
	'나이츠 건틀렛',                                                                                                              # Name
	'Knight Gauntlet',                                                                                                            # EName
	7000,                                                                                                                         # Price
	5,                                                                                                                            # Volume
	4,                                                                                                                            # Weight
	400,                                                                                                                          # Ratio
	'중세의 기마 무사들이 쓰던 장갑을 개조한 형태로, 철 재질 위에 가죽으로 마무리를 한 장갑이다. 손목 부위도 방어할 수 있는 장갑',# Description
	400,                                                                                                                          # Durability
	4,                                                                                                                            # ACBonus
	'(SD,40)'                                                                                                                     # ReqAbility
);


INSERT INTO GloveInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	4,                                                  # ItemType
	'세스터스',                                         # Name
	'Cestus',                                           # EName
	13000,                                              # Price
	5,                                                  # Volume
	5,                                                  # Weight
	200,                                                # Ratio
	'날카로운 쇠붙이가 손부위에 붙어있는 권투사의 장갑',# Description
	550,                                                # Durability
	5,                                                  # ACBonus
	'(SD,50)'                                           # ReqAbility
);
