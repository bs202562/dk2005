CREATE TABLE BraceletInfo (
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


INSERT INTO BraceletInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	0,                                      # ItemType
	'메탈 브레이슬릿',                      # Name
	'Metal Bracelet',                       # EName
	750,                                    # Price
	1,                                      # Volume
	2,                                      # Weight
	1000,                                   # Ratio
	'검은 광석의 합금 재질로 만들어진 팔찌',# Description
	100,                                    # Durability
	1,                                      # ACBonus
	'(INT,20)'                              # ReqAbility
);


INSERT INTO BraceletInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	1,                                    # ItemType
	'스틸 브레이슬릿',                    # Name
	'Steel Bracelet',                     # EName
	1200,                                 # Price
	1,                                    # Volume
	2,                                    # Weight
	800,                                  # Ratio
	'철을 연금하여 만든 아주 단단한 팔찌',# Description
	120,                                  # Durability
	2,                                    # ACBonus
	'(INT,40)'                            # ReqAbility
);


INSERT INTO BraceletInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	2,                        # ItemType
	'링 브레이슬릿',          # Name
	'Ring Bracelet',          # EName
	2000,                     # Price
	1,                        # Volume
	2,                        # Weight
	600,                      # Ratio
	'은고리로 엮어 만든 팔찌',# Description
	170,                      # Durability
	3,                        # ACBonus
	'(INT,60)'                # ReqAbility
);


INSERT INTO BraceletInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	3,                                                     # ItemType
	'플레이트 브레이슬릿',                                 # Name
	'Plate Bracelet',                                      # EName
	8000,                                                  # Price
	1,                                                     # Volume
	1,                                                     # Weight
	400,                                                   # Ratio
	'금으로 만들어진 판대가 갑옷처럼 엮어져 만들어진 팔찌',# Description
	250,                                                   # Durability
	4,                                                     # ACBonus
	'(INT,80)'                                             # ReqAbility
);


INSERT INTO BraceletInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Durability,ACBonus,ReqAbility)
VALUES (
	4,                                               # ItemType
	'오러스 브레이슬릿',                             # Name
	'Aurous Bracelet',                               # EName
	20000,                                           # Price
	1,                                               # Volume
	1,                                               # Weight
	200,                                             # Ratio
	'순 황금을 제련하여 만든 고급스럽고 튼튼한 팔찌',# Description
	350,                                             # Durability
	5,                                               # ACBonus
	'(INT,90)'                                       # ReqAbility
);
