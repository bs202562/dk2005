CREATE TABLE KeyInfo (
	ItemType    tinyint(3) unsigned NOT NULL,
	Name        varchar(30) NOT NULL,
	EName       varchar(30) NOT NULL,
	Price       int(10) unsigned NOT NULL,
	Volume      tinyint(3) unsigned NOT NULL,
	Weight      tinyint(3) unsigned NOT NULL,
	Ratio       smallint(5) NOT NULL,
	Description text NOT NULL,
	PRIMARY KEY (ItemType)
);


INSERT INTO KeyInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description)
VALUES (
	0,               # ItemType
	'길트 키',       # Name
	'Gilt Key',      # EName
	0,               # Price
	1,               # Volume
	1,               # Weight
	0,               # Ratio
	'도금을 한 열쇠' # Description
);


INSERT INTO KeyInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description)
VALUES (
	1,                     # ItemType
	'골드 키',             # Name
	'Gold Key',            # EName
	0,                     # Price
	1,                     # Volume
	1,                     # Weight
	0,                     # Ratio
	'금으로 만들어진 열쇠' # Description
);


INSERT INTO KeyInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description)
VALUES (
	2,                                                                                       # ItemType
	'마그넷 키',                                                                             # Name
	'Magnet Key',                                                                            # EName
	0,                                                                                       # Price
	1,                                                                                       # Volume
	1,                                                                                       # Weight
	0,                                                                                       # Ratio
	'자석이 달린 열쇠. 자석이 달려있어 복제가 불가능하며 S/N 극의 원리로 자물쇠를 풀수있다.' # Description
);


INSERT INTO KeyInfo(ItemType,Name,EName,Price,Volume,Weight,Ratio,Description)
VALUES (
	3,                                                                 # ItemType
	'스페셜 키',                                                       # Name
	'Special Key',                                                     # EName
	0,                                                                 # Price
	1,                                                                 # Volume
	1,                                                                 # Weight
	0,                                                                 # Ratio
	'특수한 공정을 사용하여 만든 열쇠로 특이한 열쇠 날을 가지고 있다.' # Description
);
