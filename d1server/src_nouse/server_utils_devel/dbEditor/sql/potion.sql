CREATE TABLE PotionInfo (
	ItemType    tinyint(3) unsigned NOT NULL,
	Name        varchar(30) NOT NULL,
	EName       varchar(30) NOT NULL,
	Price       int(10) unsigned NOT NULL,
	Volume      tinyint(3) unsigned NOT NULL,
	Weight      tinyint(3) unsigned NOT NULL,
	Ratio       smallint(5) NOT NULL,
	Description text NOT NULL,
	Effect      varchar(50) NOT NULL,
	PRIMARY KEY (ItemType)
);


INSERT INTO PotionInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Effect)
VALUES (
	0,                    # ItemType
	'¶óÀÌÆ® Èú¸µ ¾ÚÇÃ',   # Name
	'Light Healing Ampul',# EName
	50,                   # Price
	1,                    # Volume
	2,                    # Weight
	0,                    # Ratio
	'HP È¸º¹',            # Description
	'(HP,+50)'            # Effect
);


INSERT INTO PotionInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Effect)
VALUES (
	1,                      # ItemType
	'ÄõÅÍ Èú¸µ ¾ÚÇÃ',       # Name
	'Quarter Healing Ampul',# EName
	125,                    # Price
	1,                      # Volume
	2,                      # Weight
	0,                      # Ratio
	'HP È¸º¹',              # Description
	'(HP,+100)'             # Effect
);


INSERT INTO PotionInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Effect)
VALUES (
	2,                   # ItemType
	'ÇÏÇÁ Èú¸µ ¾ÚÇÃ',    # Name
	'Half Healing Ampul',# EName
	300,                 # Price
	1,                   # Volume
	2,                   # Weight
	0,                   # Ratio
	'HP È¸º¹',           # Description
	'(HP,+200)'          # Effect
);


INSERT INTO PotionInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Effect)
VALUES (
	3,                   # ItemType
	'Ç® Èú¸µ ¾ÚÇÃ',      # Name
	'Full Healing Ampul',# EName
	750,                 # Price
	1,                   # Volume
	2,                   # Weight
	0,                   # Ratio
	'HP È¸º¹',           # Description
	'(HP,+400)'          # Effect
);


INSERT INTO PotionInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Effect)
VALUES (
	4,                 # ItemType
	'¶óÀÌÆ® ¸¶³ª ¾ÚÇÃ',# Name
	'Light Mana Ampul',# EName
	50,                # Price
	1,                 # Volume
	2,                 # Weight
	0,                 # Ratio
	'MP È¸º¹',         # Description
	'(MP,+50)'         # Effect
);


INSERT INTO PotionInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Effect)
VALUES (
	5,                   # ItemType
	'ÄõÅÍ ¸¶³ª ¾ÚÇÃ',    # Name
	'Quarter Mana Ampul',# EName
	125,                 # Price
	1,                   # Volume
	2,                   # Weight
	0,                   # Ratio
	'MP È¸º¹',           # Description
	'(MP,+100)'          # Effect
);


INSERT INTO PotionInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Effect)
VALUES (
	6,                # ItemType
	'ÇÏÇÁ ¸¶³ª ¾ÚÇÃ', # Name
	'Half Mana Ampul',# EName
	300,              # Price
	1,                # Volume
	2,                # Weight
	0,                # Ratio
	'MP È¸º¹',        # Description
	'(HP,+200)'       # Effect
);


INSERT INTO PotionInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,Effect)
VALUES (
	7,                # ItemType
	'Ç® ¸¶³ª ¾ÚÇÃ',   # Name
	'Full Mana Ampul',# EName
	750,              # Price
	1,                # Volume
	2,                # Weight
	0,                # Ratio
	'MP È¸º¹',        # Description
	'(MP,+400)'       # Effect
);
