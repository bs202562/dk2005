CREATE TABLE MagazineInfo (
	ItemType    tinyint(3) unsigned NOT NULL,
	Name        varchar(30) NOT NULL,
	EName       varchar(30) NOT NULL,
	Price       int(10) unsigned NOT NULL,
	Volume      tinyint(3) unsigned NOT NULL,
	Weight      tinyint(3) unsigned NOT NULL,
	Ratio       smallint(5) NOT NULL,
	Description text NOT NULL,
	MaxBullets  tinyint(3) unsigned NOT NULL,
	PRIMARY KEY (ItemType)
);


INSERT INTO MagazineInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,MaxBullets)
VALUES (
	0,                               # ItemType
	'SGS-4',                         # Name
	'SG Shell',                      # EName
	10,                              # Price
	1,                               # Volume
	1,                               # Weight
	0,                               # Ratio
	'샷건에 사용되는 탄알, 4발 짜리',# Description
	4                                # MaxBullets
);


INSERT INTO MagazineInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,MaxBullets)
VALUES (
	1,                                                                        # ItemType
	'ARM-15',                                                                 # Name
	'AR magazine',                                                            # EName
	40,                                                                       # Price
	1,                                                                        # Volume
	3,                                                                        # Weight
	0,                                                                        # Ratio
	'AR 타입의 총에 들어가는 탄창이다. 모델 번호는 탄알의 숫자이다. 15발짜리',# Description
	30                                                                        # MaxBullets
);


INSERT INTO MagazineInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,MaxBullets)
VALUES (
	2,                                            # ItemType
	'SGMG-60',                                    # Name
	'SMG magazine',                               # EName
	70,                                           # Price
	1,                                            # Volume
	6,                                            # Weight
	0,                                            # Ratio
	'SMG 타입의 총에 들어가는 탄창이다. 60발짜리',# Description
	120                                           # MaxBullets
);


INSERT INTO MagazineInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,MaxBullets)
VALUES (
	3,                                            # ItemType
	'SGMG-30',                                    # Name
	'SMG magazine',                               # EName
	40,                                           # Price
	1,                                            # Volume
	4,                                            # Weight
	0,                                            # Ratio
	'SMG 타입의 총에 들어가는 탄창이다. 30발짜리',# Description
	60                                            # MaxBullets
);


INSERT INTO MagazineInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,MaxBullets)
VALUES (
	4,                                          # ItemType
	'TRM-5',                                    # Name
	'TR magazine',                              # EName
	30,                                         # Price
	1,                                          # Volume
	3,                                          # Weight
	0,                                          # Ratio
	'TR 타입의 총에 들어가는 탄창이다. 5발짜리',# Description
	10                                          # MaxBullets
);


INSERT INTO MagazineInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,MaxBullets)
VALUES (
	5,                                          # ItemType
	'TRM-8',                                    # Name
	'TR magazine',                              # EName
	40,                                         # Price
	1,                                          # Volume
	2,                                          # Weight
	0,                                          # Ratio
	'TR 타입의 총에 들어가는 탄창이다. 8발짜리',# Description
	16                                          # MaxBullets
);


INSERT INTO MagazineInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description,MaxBullets)
VALUES (
	6,                               # ItemType
	'SGS-6',                         # Name
	'SG Shell',                      # EName
	40,                              # Price
	1,                               # Volume
	1,                               # Weight
	0,                               # Ratio
	'샷건에 사용되는 탄알, 6발 짜리',# Description
	6                                # MaxBullets
);
