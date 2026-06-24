CREATE TABLE Triggers (
	TriggerID   int(10) unsigned NOT NULL auto_increment,
	TriggerType enum('NPC','QUEST','MONSTER') NOT NULL default 'NPC',
	NPC         varchar(20) NOT NULL,
	QuestID     int(10) unsigned NOT NULL,
	Conditions  text NOT NULL,
	Actions     text NOT NULL,
	PRIMARY KEY (TriggerID)
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	1,                                                                                         # TriggerID
	'NPC',                                                                                     # TriggerType
	'Wizell',                                                                                  # NPC
	,                                                                                          # QuestID
	'nConditions : 1
   ConditionType : AtFirst',                                              # Conditions
	'nActions : 1
    ActionType : SetPosition
  ZoneID : 3
    X : 60
    Y : 50
    Dir : 2' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	10,                                                                                                                                                                                                                                                                                                                                               # TriggerID
	'NPC',                                                                                                                                                                                                                                                                                                                                            # TriggerType
	'Smith',                                                                                                                                                                                                                                                                                                                                          # NPC
	,                                                                                                                                                                                                                                                                                                                                                 # QuestID
	'nConditions : 1
	ConditionType : AtFirst',                                                                                                                                                                                                                                                                                                       # Conditions
	'nActions : 2
	ActionType : SetPosition
	ZoneID : 3
	X : 50
	Y : 40
	Dir : 2
	ActionType : PrepareShop
	TotalNumber : 14
	Item1 : 1
	Item2 : 2
	Item3 : 3
	Item4 : 4
	Item5 : 5
	Item6 : 6
	Item7 : 7
	Item8 : 8
	Item9 : 9
	Item10 : 10
	Item11 : 11
	Item12 : 12
	Item13 : 13
	Item14 : 14
	MarketConditionBuy : 25
	MarketConditionSell : 100' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	12,                                                                  # TriggerID
	'NPC',                                                               # TriggerType
	'Smith',                                                             # NPC
	,                                                                    # QuestID
	'nConditions : 1
	ConditionType : TalkedBy',                         # Conditions
	'nActions : 1
	ActionType : Ask
	ScriptType : PRIVATE
	ScriptID :20' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	13,                                                                         # TriggerID
	'NPC',                                                                      # TriggerType
	'Smith',                                                                    # NPC
	,                                                                           # QuestID
	'nConditions : 1
	ConditionType : AnsweredBy
	ScriptID : 20
	AnswerID : 1
',# Conditions
	'nActions : 1
	ActionType : Sell
'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	14,                                                                         # TriggerID
	'NPC',                                                                      # TriggerType
	'Smith',                                                                    # NPC
	,                                                                           # QuestID
	'nConditions : 1
	ConditionType : AnsweredBy
	ScriptID : 20
	AnswerID : 2
',# Conditions
	'nActions : 1
	ActionType : Say
	ScriptType : PRIVATE
	ScriptID : 21'       # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	15,                                                                          # TriggerID
	'NPC',                                                                       # TriggerType
	'Smith',                                                                     # NPC
	,                                                                            # QuestID
	'nConditions : 1
	ConditionType : AnsweredBy
	ScriptID : 20
	AnswerID : 99
',# Conditions
	'nActions : 1
 ActionType : QuitDialogue'                                    # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	2,                                                                                                     # TriggerID
	'NPC',                                                                                                 # TriggerType
	'Wizell',                                                                                              # NPC
	,                                                                                                      # QuestID
	'nConditions : 1
   ConditionType : EveryTime
 Turn : 50',                                             # Conditions
	'nActions : 1
  ActionType : RandomSay
    ScriptType : PRIVATE
  StartScriptID : 7
 EndScriptID : 11' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	20,                                                                                                                                                                          # TriggerID
	'NPC',                                                                                                                                                                       # TriggerType
	'Gooym',                                                                                                                                                                     # NPC
	,                                                                                                                                                                            # QuestID
	'nConditions : 1
	ConditionType : AtFirst',                                                                                                                                  # Conditions
	'nActions : 2
	ActionType : SetPosition
	ZoneID : 3
	X : 70
	Y : 70
	Dir : 2
	ActionType : PrepareShop
	TotalNumber : 0
	MarketConditionBuy : 25
	MarketConditionSell : 100' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	21,                                                                  # TriggerID
	'NPC',                                                               # TriggerType
	'Gooym',                                                             # NPC
	,                                                                    # QuestID
	'nConditions : 1
	ConditionType : TalkedBy',                         # Conditions
	'nActions : 1
	ActionType : Ask
	ScriptType : PRIVATE
	ScriptID :30' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	22,                                                                         # TriggerID
	'NPC',                                                                      # TriggerType
	'Gooym',                                                                    # NPC
	,                                                                           # QuestID
	'nConditions : 1
	ConditionType : AnsweredBy
	ScriptID : 30
	AnswerID : 1
',# Conditions
	'nActions : 1
	ActionType : Buy
'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	23,                                                                         # TriggerID
	'NPC',                                                                      # TriggerType
	'Gooym',                                                                    # NPC
	,                                                                           # QuestID
	'nConditions : 1
	ConditionType : AnsweredBy
	ScriptID : 30
	AnswerID : 2
',# Conditions
	'nActions : 1
	ActionType : Say
	ScriptType : PRIVATE
	ScriptID : 31'       # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	24,                                                                          # TriggerID
	'NPC',                                                                       # TriggerType
	'Gooym',                                                                     # NPC
	,                                                                            # QuestID
	'nConditions : 1
	ConditionType : AnsweredBy
	ScriptID : 30
	AnswerID : 99
',# Conditions
	'nActions : 1
 ActionType : QuitDialogue'                                    # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	30,                                                                                                                                                                                       # TriggerID
	'NPC',                                                                                                                                                                                    # TriggerType
	'SpeedMania',                                                                                                                                                                             # NPC
	,                                                                                                                                                                                         # QuestID
	'nConditions : 1
	ConditionType : AtFirst',                                                                                                                                               # Conditions
	'nActions : 2
	ActionType : SetPosition
	ZoneID : 3
	X : 80
	Y : 80
	Dir : 2
	ActionType : PrepareShop
	TotalNumber : 1
	Item1 : 100
	MarketConditionBuy : 25
	MarketConditionSell : 100' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	31,                                                                  # TriggerID
	'NPC',                                                               # TriggerType
	'SpeedMania',                                                        # NPC
	,                                                                    # QuestID
	'nConditions : 1
	ConditionType : TalkedBy',                         # Conditions
	'nActions : 1
	ActionType : Ask
	ScriptType : PRIVATE
	ScriptID :40' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	32,                                                                         # TriggerID
	'NPC',                                                                      # TriggerType
	'SpeedMania',                                                               # NPC
	,                                                                           # QuestID
	'nConditions : 1
	ConditionType : AnsweredBy
	ScriptID : 40
	AnswerID : 1
',# Conditions
	'nActions : 1
	ActionType : Sell
'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	33,                                                                         # TriggerID
	'NPC',                                                                      # TriggerType
	'SpeedMania',                                                               # NPC
	,                                                                           # QuestID
	'nConditions : 1
	ConditionType : AnsweredBy
	ScriptID : 40
	AnswerID : 2
',# Conditions
	'nActions : 1
	ActionType : Say
	ScriptType : PRIVATE
	ScriptID : 41'       # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	34,                                                                          # TriggerID
	'NPC',                                                                       # TriggerType
	'SpeedMania',                                                                # NPC
	,                                                                            # QuestID
	'nConditions : 1
	ConditionType : AnsweredBy
	ScriptID : 40
	AnswerID : 99
',# Conditions
	'nActions : 1
 ActionType : QuitDialogue'                                    # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	4,                                                                       # TriggerID
	'NPC',                                                                   # TriggerType
	'Wizell',                                                                # NPC
	,                                                                        # QuestID
	'nConditions : 1
   ConditionType : TalkedBy',                           # Conditions
	'nActions : 1
   ActionType : Say
  ScriptType : PUBLIC
   ScriptID : 1' # Actions
);
