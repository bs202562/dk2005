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
	84,                                                       # TriggerID
	'NPC',                                                    # TriggerType
	'잭',                                                     # NPC
	0,                                                        # QuestID
	'ConditionType : Idle',                                   # Conditions
	'
	ActionType : RegenShop
		NPCID : 109
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	83,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'잭',                                                           # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 1100
		AnswerID : 5
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	82,                                                              # TriggerID
	'NPC',                                                           # TriggerType
	'잭',                                                            # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 1100
		AnswerID : 4
	',# Conditions
	'
	ActionType : RedeemMotorcycle
	'                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	81,                                                              # TriggerID
	'NPC',                                                           # TriggerType
	'잭',                                                            # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 1100
		AnswerID : 3
	',# Conditions
	'
	ActionType : SearchMotorcycle
	'                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	80,                                                              # TriggerID
	'NPC',                                                           # TriggerType
	'잭',                                                            # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 1100
		AnswerID : 2
	',# Conditions
	'
	ActionType : Buy
	'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	79,                                                              # TriggerID
	'NPC',                                                           # TriggerType
	'잭',                                                            # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 1100
		AnswerID : 1
	',# Conditions
	'
	ActionType : Sell
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	78,                                    # TriggerID
	'NPC',                                 # TriggerType
	'잭',                                  # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 1100
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	77,                                                                      # TriggerID
	'NPC',                                                                   # TriggerType
	'잭',                                                                    # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 789',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 1101
		EndScriptID : 1105
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	76,                                                                       # TriggerID
	'NPC',                                                                    # TriggerType
	'잭',                                                                     # NPC
	0,                                                                        # QuestID
	'ConditionType : AtFirst',                                                # Conditions
	'
	ActionType : SetPosition
		ZoneID : 14
		X : 221
		Y : 38
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	143,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'쟌',                                                            # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 2000
		AnswerID : 2
	',# Conditions
	'
	ActionType : Sell
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	142,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'쟌',                                                            # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 2000
		AnswerID : 1
	',# Conditions
	'
	ActionType : TeachSkill
		DomainType : GUN
	'                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	141,                                   # TriggerID
	'NPC',                                 # TriggerType
	'쟌',                                  # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 2000
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	140,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'쟌',                                                                    # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 555',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 2001
		EndScriptID : 2006
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	139,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'쟌',                                                                    # NPC
	0,                                                                       # QuestID
	'ConditionType : AtFirst',                                               # Conditions
	'ActionType : SetPosition
		ZoneID : 2003
		X : 44
		Y : 34
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	144,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'쟌',                                                            # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 2000
		AnswerID : 3
	',# Conditions
	'
	ActionType : Buy
	'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	146,                                                     # TriggerID
	'NPC',                                                   # TriggerType
	'쟌',                                                    # NPC
	0,                                                       # QuestID
	'ConditionType : Idle',                                  # Conditions
	'
	ActionType : RegenShop
		NPCID : 15
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	145,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'쟌',                                                           # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 2000
		AnswerID : 4
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	245,                                                     # TriggerID
	'NPC',                                                   # TriggerType
	'칼',                                                    # NPC
	0,                                                       # QuestID
	'ConditionType : Idle',                                  # Conditions
	'
	ActionType : RegenShop
		NPCID : 19
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	244,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'칼',                                                           # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3300
		AnswerID : 5
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	243,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'칼',                                                            # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 3300
		AnswerID : 4
	',# Conditions
	'
	ActionType : RedeemMotorcycle
	'                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	242,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'칼',                                                            # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 3300
		AnswerID : 3
	',# Conditions
	'
	ActionType : SearchMotorcycle
	'                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	241,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'칼',                                                            # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 3300
		AnswerID : 2
	',# Conditions
	'
	ActionType : Buy
	'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	240,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'칼',                                                            # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 3300
		AnswerID : 1
	',# Conditions
	'
	ActionType : Sell
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	239,                                   # TriggerID
	'NPC',                                 # TriggerType
	'칼',                                  # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 3300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	238,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'칼',                                                                    # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 768',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 3301
		EndScriptID : 3306
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	237,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'칼',                                                                      # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 12
		X : 198
		Y : 103
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	556,                                                                    # TriggerID
	'NPC',                                                                  # TriggerType
	'켄',                                                                   # NPC
	0,                                                                      # QuestID
	'ConditionType : AtFirst',                                              # Conditions
	'ActionType : SetPosition
		ZoneID : 2101
		X : 92
		Y : 135
		Dir : 3' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	557,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'켄',                                                                  # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1075',                             # Conditions
	'ActionType : RandomSay
		StartScriptID : 6601
		EndScriptID : 6605
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	65,                                                      # TriggerID
	'NPC',                                                   # TriggerType
	'한',                                                    # NPC
	0,                                                       # QuestID
	'ConditionType : Idle',                                  # Conditions
	'
	ActionType : RegenShop
		NPCID : 24
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	64,                                                            # TriggerID
	'NPC',                                                         # TriggerType
	'한',                                                          # NPC
	0,                                                             # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 900
		AnswerID : 4
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	63,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'한',                                                           # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 900
		AnswerID : 3
	',# Conditions
	'
	ActionType : Buy
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	62,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'한',                                                           # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 900
		AnswerID : 2
	',# Conditions
	'
	ActionType : Sell
	'                                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	61,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'한',                                                           # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 900
		AnswerID : 1
	',# Conditions
	'
	ActionType : TeachSkill
		DomainType : SWORD
	'              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	60,                                   # TriggerID
	'NPC',                                # TriggerType
	'한',                                 # NPC
	0,                                    # QuestID
	'ConditionType : TalkedBy',           # Conditions
	'ActionType : Ask
		ScriptID : 900
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	59,                                                                    # TriggerID
	'NPC',                                                                 # TriggerType
	'한',                                                                  # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 690',                              # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 901
		EndScriptID : 906
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	58,                                                                        # TriggerID
	'NPC',                                                                     # TriggerType
	'한',                                                                      # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2023
		X : 33
		Y : 20
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	402,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4113
		AnswerID : 1
	',# Conditions
	'ActionType : QuitDialogue'                                       # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	401,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4112
		AnswerID : 7
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4108
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	400,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4112
		AnswerID : 6
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4105
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	399,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4112
		AnswerID : 5
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4104
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	398,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4112
		AnswerID : 4
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4103
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	397,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4112
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4102
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	394,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4111
		AnswerID : 7
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4108
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	393,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4111
		AnswerID : 6
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4105
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	392,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4111
		AnswerID : 5
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4104
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	391,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4111
		AnswerID : 4
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4103
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	390,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4111
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4102
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	389,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4111
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4112
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	387,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4110
		AnswerID : 7
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4108
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	386,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4110
		AnswerID : 6
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4105
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	385,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4110
		AnswerID : 5
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4104
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	396,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4112
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4111
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	384,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4110
		AnswerID : 4
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4103
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	383,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4110
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4102
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	395,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4112
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4110
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	388,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4111
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4110
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	382,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4110
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4112
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	381,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4110
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4111
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	379,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4109
		AnswerID : 7
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4105
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	378,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4109
		AnswerID : 6
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4104
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	377,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4109
		AnswerID : 5
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4103
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	376,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4109
		AnswerID : 4
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4102
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	375,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4109
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4112
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	380,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4109
		AnswerID : 8
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4108
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	374,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4109
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4111
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	373,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4109
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4110
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	371,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4107
		AnswerID : 1
	',# Conditions
	'ActionType : QuitDialogue'                                       # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	372,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4108
		AnswerID : 1
	',# Conditions
	'ActionType : QuitDialogue'                                       # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	370,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4106
		AnswerID : 6
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4113
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	369,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4106
		AnswerID : 5
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4108
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	368,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4106
		AnswerID : 4
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4105
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	367,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4106
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4104
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	366,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4106
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4103
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	365,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4106
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4102
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	364,                                                               # TriggerID
	'NPC',                                                             # TriggerType
	'자크',                                                            # NPC
	0,                                                                 # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4105
		AnswerID : 10
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4106
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	363,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4105
		AnswerID : 9
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4108
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	362,                                                                                                   # TriggerID
	'NPC',                                                                                                 # TriggerType
	'자크',                                                                                                # NPC
	0,                                                                                                     # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4105
		AnswerID : 8
	ConditionType : FlagOff
		Index : 0
	',# Conditions
	'
	ActionType : GiveNewbieItem
		Type : MACE
	ActionType : QuitDialogue
	'                             # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	361,                                                                                                   # TriggerID
	'NPC',                                                                                                 # TriggerType
	'자크',                                                                                                # NPC
	0,                                                                                                     # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4105
		AnswerID : 7
	ConditionType : FlagOff
		Index : 0
	',# Conditions
	'
	ActionType : GiveNewbieItem
		Type : CROSS
	ActionType : QuitDialogue
	'                            # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	360,                                                                                                   # TriggerID
	'NPC',                                                                                                 # TriggerType
	'자크',                                                                                                # NPC
	0,                                                                                                     # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4105
		AnswerID : 6
	ConditionType : FlagOff
		Index : 0
	',# Conditions
	'
	ActionType : GiveNewbieItem
		Type : SR
	ActionType : QuitDialogue
	'                               # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	359,                                                                                                   # TriggerID
	'NPC',                                                                                                 # TriggerType
	'자크',                                                                                                # NPC
	0,                                                                                                     # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4105
		AnswerID : 5
	ConditionType : FlagOff
		Index : 0
	',# Conditions
	'
	ActionType : GiveNewbieItem
		Type : SG
	ActionType : QuitDialogue
	'                               # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	358,                                                                                                   # TriggerID
	'NPC',                                                                                                 # TriggerType
	'자크',                                                                                                # NPC
	0,                                                                                                     # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4105
		AnswerID : 4
	ConditionType : FlagOff
		Index : 0
	',# Conditions
	'
	ActionType : GiveNewbieItem
		Type : SMG
	ActionType : QuitDialogue
	'                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	357,                                                                                                   # TriggerID
	'NPC',                                                                                                 # TriggerType
	'자크',                                                                                                # NPC
	0,                                                                                                     # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4105
		AnswerID : 3
	ConditionType : FlagOff
		Index : 0
	',# Conditions
	'
	ActionType : GiveNewbieItem
		Type : AR
	ActionType : QuitDialogue
	'                               # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	356,                                                                                                   # TriggerID
	'NPC',                                                                                                 # TriggerType
	'자크',                                                                                                # NPC
	0,                                                                                                     # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4105
		AnswerID : 2
	ConditionType : FlagOff
		Index : 0
	',# Conditions
	'
	ActionType : GiveNewbieItem
		Type : BLADE
	ActionType : QuitDialogue
	'                            # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	355,                                                                                                   # TriggerID
	'NPC',                                                                                                 # TriggerType
	'자크',                                                                                                # NPC
	0,                                                                                                     # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4105
		AnswerID : 1
	ConditionType : FlagOff
		Index : 0
	',# Conditions
	'
	ActionType : GiveNewbieItem
		Type : SWORD
	ActionType : QuitDialogue
	'                            # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	354,                                                                                                  # TriggerID
	'NPC',                                                                                                # TriggerType
	'자크',                                                                                               # NPC
	0,                                                                                                    # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4105
		AnswerID : 8
	ConditionType : FlagOn
		Index : 0
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4107
	'                                                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	353,                                                                                                  # TriggerID
	'NPC',                                                                                                # TriggerType
	'자크',                                                                                               # NPC
	0,                                                                                                    # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4105
		AnswerID : 7
	ConditionType : FlagOn
		Index : 0
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4107
	'                                                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	352,                                                                                                  # TriggerID
	'NPC',                                                                                                # TriggerType
	'자크',                                                                                               # NPC
	0,                                                                                                    # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4105
		AnswerID : 6
	ConditionType : FlagOn
		Index : 0
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4107
	'                                                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	351,                                                                                                  # TriggerID
	'NPC',                                                                                                # TriggerType
	'자크',                                                                                               # NPC
	0,                                                                                                    # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4105
		AnswerID : 5
	ConditionType : FlagOn
		Index : 0
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4107
	'                                                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	350,                                                                                                  # TriggerID
	'NPC',                                                                                                # TriggerType
	'자크',                                                                                               # NPC
	0,                                                                                                    # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4105
		AnswerID : 4
	ConditionType : FlagOn
		Index : 0
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4107
	'                                                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	349,                                                                                                  # TriggerID
	'NPC',                                                                                                # TriggerType
	'자크',                                                                                               # NPC
	0,                                                                                                    # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4105
		AnswerID : 3
	ConditionType : FlagOn
		Index : 0
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4107
	'                                                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	348,                                                                                                  # TriggerID
	'NPC',                                                                                                # TriggerType
	'자크',                                                                                               # NPC
	0,                                                                                                    # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4105
		AnswerID : 2
	ConditionType : FlagOn
		Index : 0
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4107
	'                                                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	347,                                                                                                  # TriggerID
	'NPC',                                                                                                # TriggerType
	'자크',                                                                                               # NPC
	0,                                                                                                    # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4105
		AnswerID : 1
	ConditionType : FlagOn
		Index : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4107
	'                                                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	346,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4104
		AnswerID : 4
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4108
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	345,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4104
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4105
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	344,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4104
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4103
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	343,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4104
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4102
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	342,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4103
		AnswerID : 4
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4108
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	341,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4103
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4105
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	340,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4103
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4104
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	339,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4103
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4102
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	338,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4102
		AnswerID : 4
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4108
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	337,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4102
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4105
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	336,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4102
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4104
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	335,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4102
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4103
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	334,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4101
		AnswerID : 7
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4108
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	333,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4101
		AnswerID : 6
	',# Conditions
	'ActionType : TeachSkill
		DomainType : GUN'                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	332,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4101
		AnswerID : 5
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4105
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	331,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4101
		AnswerID : 4
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4104
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	330,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4101
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4103
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	329,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4101
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4102
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	328,                                                              # TriggerID
	'NPC',                                                            # TriggerType
	'자크',                                                           # NPC
	0,                                                                # QuestID
	'
	ConditionType : AnsweredBy
		ScriptID : 4101
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 4109
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	327,                                   # TriggerID
	'NPC',                                 # TriggerType
	'자크',                                # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 4101
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	326,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'자크',                                                                  # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 567',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 4114
		EndScriptID : 4124
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	325,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'자크',                                                                    # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2101
		X : 64
		Y : 73
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	538,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'제프',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1350',                             # Conditions
	'ActionType : RandomSay
		StartScriptID : 5901
		EndScriptID : 5905
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	537,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'제프',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : AtFirst',                                             # Conditions
	'ActionType : SetPosition
		ZoneID : 2101
		X : 68
		Y : 20
		Dir : 1' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	407,                                                                          # TriggerID
	'NPC',                                                                        # TriggerType
	'카인',                                                                       # NPC
	0,                                                                            # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4200
		AnswerID : 2
	',             # Conditions
	'
	ActionType : QuitDialogue
	ActionType : Tutorial
		Interface : BOOKCASE
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	406,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카인',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4200
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 4201
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	405,                                   # TriggerID
	'NPC',                                 # TriggerType
	'카인',                                # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 4200
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	408,                                                                          # TriggerID
	'NPC',                                                                        # TriggerType
	'카인',                                                                       # NPC
	0,                                                                            # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4201
		AnswerID : 1
	',             # Conditions
	'
	ActionType : QuitDialogue
	ActionType : Tutorial
		Interface : BOOKCASE
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	404,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'카인',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 675',                              # Conditions
	'ActionType : RandomSay
		StartScriptID : 4202
		EndScriptID : 4207
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	403,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'카인',                                                                  # NPC
	0,                                                                       # QuestID
	'ConditionType : AtFirst',                                               # Conditions
	'ActionType : SetPosition
		ZoneID : 2012
		X : 32
		Y : 48
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	409,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카인',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4201
		AnswerID : 2
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	585,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카임',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7206
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7204
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	584,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카임',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7205
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7207
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	583,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카임',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7205
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7206
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	582,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카임',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7205
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7204
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	581,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카임',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7204
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7207
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	579,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카임',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7204
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7205
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	578,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카임',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7203
		AnswerID : 4
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7207
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	577,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카임',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7203
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7206
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	576,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카임',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7203
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7205
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	575,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카임',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7203
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7204
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	588,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카임',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7207
		AnswerID : 1
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	574,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카임',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7202
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7207
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	586,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카임',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7206
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7205
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	580,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카임',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7204
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7206
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	573,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'카임',                                                         # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 7201
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7207
	'                        # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	587,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카임',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7206
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7207
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	571,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카임',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7201
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7203
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	570,                                   # TriggerID
	'NPC',                                 # TriggerType
	'카임',                                # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 7201
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	569,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'카임',                                                                  # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 549',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 7211
		EndScriptID : 7215
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	568,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'카임',                                                                    # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 1007
		X : 68
		Y : 21
		Dir : 3
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	572,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'카임',                                                         # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 7201
		AnswerID : 2
	',# Conditions
	'
	ActionType : TeachSkill
		DomainType : VAMPIRE
	'            # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	293,                                                      # TriggerID
	'NPC',                                                    # TriggerType
	'카콘',                                                   # NPC
	0,                                                        # QuestID
	'ConditionType : Idle',                                   # Conditions
	'
	ActionType : RegenShop
		NPCID : 220
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	292,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카콘',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 3800
		AnswerID : 4
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                  # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	291,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카콘',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 3800
		AnswerID : 3
	',# Conditions
	'
	ActionType : Buy
	'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	290,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카콘',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 3800
		AnswerID : 2
	',# Conditions
	'
	ActionType : Sell
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	289,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카콘',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 3800
		AnswerID : 1
	',# Conditions
	'
	ActionType : Repair
	'                                        # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	288,                                   # TriggerID
	'NPC',                                 # TriggerType
	'카콘',                                # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 3800
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	287,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'카콘',                                                                  # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 1114',                               # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 3801
		EndScriptID : 3805
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	286,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'카콘',                                                                    # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 1003
		X : 71
		Y : 92
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	324,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4010
		AnswerID : 1
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	323,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4009
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 4010
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	322,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4008
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 4009
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	321,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4007
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 4008
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	320,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4006
		AnswerID : 1
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	319,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4005
		AnswerID : 4
	',# Conditions
	'ActionType : Ask
		ScriptID : 4006
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	318,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4005
		AnswerID : 3
	',# Conditions
	'ActionType : Ask
		ScriptID : 4007
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	317,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4005
		AnswerID : 2
	',# Conditions
	'ActionType : Ask
		ScriptID : 4004
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	316,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4005
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 4003
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	315,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4004
		AnswerID : 4
	',# Conditions
	'ActionType : Ask
		ScriptID : 4006
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	314,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4004
		AnswerID : 3
	',# Conditions
	'ActionType : Ask
		ScriptID : 4007
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	313,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4004
		AnswerID : 2
	',# Conditions
	'ActionType : Ask
		ScriptID : 4005
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	312,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4004
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 4003
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	311,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4003
		AnswerID : 4
	',# Conditions
	'ActionType : Ask
		ScriptID : 4007
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	310,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4003
		AnswerID : 3
	',# Conditions
	'ActionType : Ask
		ScriptID : 4006
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	309,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4003
		AnswerID : 2
	',# Conditions
	'ActionType : Ask
		ScriptID : 4005
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	308,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4003
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 4004
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	307,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4002
		AnswerID : 5
	',# Conditions
	'ActionType : Ask
		ScriptID : 4006
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	306,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4002
		AnswerID : 4
	',# Conditions
	'ActionType : Ask
		ScriptID : 4007
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	305,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4002
		AnswerID : 3
	',# Conditions
	'ActionType : Ask
		ScriptID : 4005
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	304,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4002
		AnswerID : 2
	',# Conditions
	'ActionType : Ask
		ScriptID : 4004
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	303,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4002
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 4003
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	302,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4000
		AnswerID : 6
	',# Conditions
	'ActionType : Ask
		ScriptID : 4006
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	301,                                                               # TriggerID
	'NPC',                                                             # TriggerType
	'카이저',                                                          # NPC
	0,                                                                 # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4000
		AnswerID : 5
	',  # Conditions
	'
	ActionType : QuitDialogue
	ActionType : GiveSpecialEventItem
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	300,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4000
		AnswerID : 4
	',# Conditions
	'ActionType : TeachSkill
		DomainType : BLADE
	'                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	298,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4000
		AnswerID : 2
	',# Conditions
	'ActionType : Ask
		ScriptID : 4007
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	297,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4000
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 4002
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	299,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카이저',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4000
		AnswerID : 3
	',# Conditions
	'ActionType : TeachSkill
		DomainType : SWORD
	'                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	295,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'카이저',                                                              # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1300',                             # Conditions
	'ActionType : RandomSay
		StartScriptID : 4011
		EndScriptID : 4021
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	296,                                          # TriggerID
	'NPC',                                        # TriggerType
	'카이저',                                     # NPC
	0,                                            # QuestID
	'ConditionType : TalkedBy',                   # Conditions
	'ActionType : AskDynamic
		ScriptID : 4000
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	294,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'카이저',                                                                # NPC
	0,                                                                       # QuestID
	'ConditionType : AtFirst',                                               # Conditions
	'ActionType : SetPosition
		ZoneID : 2101
		X : 89
		Y : 51
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	37,                                   # TriggerID
	'NPC',                                # TriggerType
	'산드라',                             # NPC
	0,                                    # QuestID
	'ConditionType : TalkedBy',           # Conditions
	'ActionType : Ask
		ScriptID : 600
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	35,                                                                        # TriggerID
	'NPC',                                                                     # TriggerType
	'산드라',                                                                  # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2022
		X : 45
		Y : 35
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	41,                                                      # TriggerID
	'NPC',                                                   # TriggerType
	'산드라',                                                # NPC
	0,                                                       # QuestID
	'ConditionType : Idle',                                  # Conditions
	'
	ActionType : RegenShop
		NPCID : 97
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	40,                                                            # TriggerID
	'NPC',                                                         # TriggerType
	'산드라',                                                      # NPC
	0,                                                             # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 600
		AnswerID : 3
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	39,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'산드라',                                                       # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 600
		AnswerID : 2
	',# Conditions
	'
	ActionType : Buy
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	38,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'산드라',                                                       # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 600
		AnswerID : 1
	',# Conditions
	'
	ActionType : Sell
	'                                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	36,                                                                    # TriggerID
	'NPC',                                                                 # TriggerType
	'산드라',                                                              # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 777',                              # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 601
		EndScriptID : 603
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	89,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'데이비드',                                                     # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 1200
		AnswerID : 2
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	88,                                                              # TriggerID
	'NPC',                                                           # TriggerType
	'데이비드',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 1200
		AnswerID : 1
	',# Conditions
	'
	ActionType : Repair
	'                                        # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	87,                                    # TriggerID
	'NPC',                                 # TriggerType
	'데이비드',                            # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 1200
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	86,                                                                      # TriggerID
	'NPC',                                                                   # TriggerType
	'데이비드',                                                              # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 1001',                               # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 1201
		EndScriptID : 1205
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	85,                                                                        # TriggerID
	'NPC',                                                                     # TriggerType
	'데이비드',                                                                # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2001
		X : 33
		Y : 25
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	115,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'크로우',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 1600
		AnswerID : 2
	',# Conditions
	'
	ActionType : Buy
	'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	117,                                                      # TriggerID
	'NPC',                                                    # TriggerType
	'크로우',                                                 # NPC
	0,                                                        # QuestID
	'ConditionType : Idle',                                   # Conditions
	'
	ActionType : RegenShop
		NPCID : 102
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	116,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'크로우',                                                       # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 1600
		AnswerID : 3
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	114,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'크로우',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 1600
		AnswerID : 1
	',# Conditions
	'
	ActionType : Sell
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	112,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'크로우',                                                                # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 950',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 1601
		EndScriptID : 1603
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	113,                                   # TriggerID
	'NPC',                                 # TriggerType
	'크로우',                              # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 1600
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	111,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'크로우',                                                                  # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2002
		X : 19
		Y : 26
		Dir : 3
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	131,                                                     # TriggerID
	'NPC',                                                   # TriggerType
	'드레이크',                                              # NPC
	0,                                                       # QuestID
	'ConditionType : Idle',                                  # Conditions
	'
	ActionType : RegenShop
		NPCID : 11
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	130,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'드레이크',                                                     # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 1800
		AnswerID : 3
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	129,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'드레이크',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 1800
		AnswerID : 2
	',# Conditions
	'
	ActionType : Buy
	'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	128,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'드레이크',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 1800
		AnswerID : 1
	',# Conditions
	'
	ActionType : Sell
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	127,                                   # TriggerID
	'NPC',                                 # TriggerType
	'드레이크',                            # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 1800
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	126,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'드레이크',                                                              # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 689',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 1801
		EndScriptID : 1805
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	125,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'드레이크',                                                                # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2003
		X : 31
		Y : 25
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	163,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'프레드릭',                                                     # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 2200
		AnswerID : 5
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	162,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'프레드릭',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 2200
		AnswerID : 4
	',# Conditions
	'
	ActionType : RedeemMotorcycle
	'                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	161,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'프레드릭',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 2200
		AnswerID : 3
	',# Conditions
	'
	ActionType : SearchMotorcycle
	'                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	160,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'프레드릭',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 2200
		AnswerID : 2
	',# Conditions
	'
	ActionType : Buy
	'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	159,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'프레드릭',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 2200
		AnswerID : 1
	',# Conditions
	'
	ActionType : Sell
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	158,                                   # TriggerID
	'NPC',                                 # TriggerType
	'프레드릭',                            # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 2200
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	156,                                                                      # TriggerID
	'NPC',                                                                    # TriggerType
	'프레드릭',                                                               # NPC
	0,                                                                        # QuestID
	'ConditionType : AtFirst',                                                # Conditions
	'
	ActionType : SetPosition
		ZoneID : 13
		X : 155
		Y : 50
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	164,                                                      # TriggerID
	'NPC',                                                    # TriggerType
	'프레드릭',                                               # NPC
	0,                                                        # QuestID
	'ConditionType : Idle',                                   # Conditions
	'
	ActionType : RegenShop
		NPCID : 158
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	157,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'프레드릭',                                                              # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 896',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 2201
		EndScriptID : 2205
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	504,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'데니스',                                                       # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 5000
		AnswerID : 5
	',# Conditions
	'ActionType : QuitDialogue'                                     # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	503,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'데니스',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 5000
		AnswerID : 4
	',# Conditions
	'ActionType : Repair'                                            # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	502,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'데니스',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 5000
		AnswerID : 3
	',# Conditions
	'ActionType : Buy'                                               # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	501,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'데니스',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 5000
		AnswerID : 2
	',# Conditions
	'ActionType : Sell'                                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	499,                                   # TriggerID
	'NPC',                                 # TriggerType
	'데니스',                              # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 5000
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	500,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'데니스',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 5000
		AnswerID : 1
	',# Conditions
	'ActionType : Heal'                                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	498,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'데니스',                                                                # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 546',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 5001
		EndScriptID : 5005
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	497,                                                                                                                                                                     # TriggerID
	'NPC',                                                                                                                                                                   # TriggerType
	'데니스',                                                                                                                                                                # NPC
	0,                                                                                                                                                                       # QuestID
	'ConditionType : AtFirst',                                                                                                                                               # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2101
		X : 95
		Y : 67
		Dir : 1
	ActionType : PrepareShop
		NPCID : 297
		MarketConditionBuy : 25
		MarketConditionSell : 100
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	205,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'한니발',                                                                  # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2013
		X : 32
		Y : 21
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	212,                                                     # TriggerID
	'NPC',                                                   # TriggerType
	'한니발',                                                # NPC
	0,                                                       # QuestID
	'ConditionType : Idle',                                  # Conditions
	'
	ActionType : RegenShop
		NPCID : 25
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	211,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'한니발',                                                       # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 2900
		AnswerID : 4
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	210,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'한니발',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 2900
		AnswerID : 3
	',# Conditions
	'
	ActionType : Buy
	'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	209,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'한니발',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 2900
		AnswerID : 2
	',# Conditions
	'
	ActionType : Sell
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	208,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'한니발',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 2900
		AnswerID : 1
	',# Conditions
	'
	ActionType : TeachSkill
		DomainType : ENCHANT
	'             # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	207,                                   # TriggerID
	'NPC',                                 # TriggerType
	'한니발',                              # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 2900
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	206,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'한니발',                                                                # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 865',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 2901
		EndScriptID : 2909
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	33,                                                          # TriggerID
	'NPC',                                                       # TriggerType
	'크리스',                                                    # NPC
	0,                                                           # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 500
		AnswerID : 2',# Conditions
	'ActionType : StashOpen'                                     # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	31,                                 # TriggerID
	'NPC',                              # TriggerType
	'크리스',                           # NPC
	0,                                  # QuestID
	'ConditionType : TalkedBy',         # Conditions
	'ActionType : Ask
		ScriptID : 500' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	29,                                                                          # TriggerID
	'NPC',                                                                       # TriggerType
	'크리스',                                                                    # NPC
	0,                                                                           # QuestID
	'ConditionType : AtFirst',                                                   # Conditions
	'ActionType : SetPosition
		ZoneID : 2021
	 	X : 20
	 	Y : 23
	 	Dir : 1
	 ' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	30,                                                                # TriggerID
	'NPC',                                                             # TriggerType
	'크리스',                                                          # NPC
	0,                                                                 # QuestID
	'ConditionType : EveryTime
		Turn : 555',                          # Conditions
	'ActionType : RandomSay
		StartScriptID : 501
		EndScriptID : 505' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	34,                                                          # TriggerID
	'NPC',                                                       # TriggerType
	'크리스',                                                    # NPC
	0,                                                           # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 500
		AnswerID : 3',# Conditions
	'ActionType : QuitDialogue'                                  # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	32,                                                          # TriggerID
	'NPC',                                                       # TriggerType
	'크리스',                                                    # NPC
	0,                                                           # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 500
		AnswerID : 1',# Conditions
	'ActionType : StashSell'                                     # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	168,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'크리스틴',                                                     # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 2300
		AnswerID : 1
	',# Conditions
	'
	ActionType : StashSell
	'                                    # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	167,                                   # TriggerID
	'NPC',                                 # TriggerType
	'크리스틴',                            # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 2300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	166,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'크리스틴',                                                              # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 777',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 2301
		EndScriptID : 2306
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	170,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'크리스틴',                                                     # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 2300
		AnswerID : 3
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	169,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'크리스틴',                                                     # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 2300
		AnswerID : 2
	',# Conditions
	'
	ActionType : StashOpen
	'                                    # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	165,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'크리스틴',                                                                # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2011
		X : 24
		Y : 21
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	602,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'프리야',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7303
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7306
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	607,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'프리야',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7305
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7304
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	609,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'프리야',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7306
		AnswerID : 1
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	606,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'프리야',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7305
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7303
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	605,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'프리야',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7304
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7306
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	601,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'프리야',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7303
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7305
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	599,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'프리야',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7302
		AnswerID : 4
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7306
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	600,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'프리야',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7303
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7304
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	598,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'프리야',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7302
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7305
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	597,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'프리야',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7302
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7304
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	595,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'프리야',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7301
		AnswerID : 4
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	594,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'프리야',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7301
		AnswerID : 3
	',# Conditions
	'ActionType : Buy'                                               # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	593,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'프리야',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7301
		AnswerID : 2
	',# Conditions
	'ActionType : Sell'                                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	604,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'프리야',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7304
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7305
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	596,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'프리야',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7302
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7303
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	592,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'프리야',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7301
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7302
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	591,                                   # TriggerID
	'NPC',                                 # TriggerType
	'프리야',                              # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 7301
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	590,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'프리야',                                                                # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 549',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 7311
		EndScriptID : 7315
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	589,                                                                        # TriggerID
	'NPC',                                                                      # TriggerType
	'프리야',                                                                   # NPC
	0,                                                                          # QuestID
	'ConditionType : AtFirst',                                                  # Conditions
	'
	ActionType : SetPosition
		ZoneID : 1007
		X : 44
		Y : 108
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	610,                                                      # TriggerID
	'NPC',                                                    # TriggerType
	'프리야',                                                 # NPC
	0,                                                        # QuestID
	'ConditionType : Idle',                                   # Conditions
	'
	ActionType : RegenShop
		NPCID : 365
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	603,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'프리야',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7304
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7303
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	608,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'프리야',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7305
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7306
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	124,                                                     # TriggerID
	'NPC',                                                   # TriggerType
	'크라이프',                                              # NPC
	0,                                                       # QuestID
	'ConditionType : Idle',                                  # Conditions
	'
	ActionType : RegenShop
		NPCID : 23
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	123,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'크라이프',                                                     # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 1700
		AnswerID : 3
	',# Conditions
	'ActionType : QuitDialogue'                                     # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	122,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'크라이프',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 1700
		AnswerID : 2
	',# Conditions
	'
	ActionType : Buy
	'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	121,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'크라이프',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 1700
		AnswerID : 1
	',# Conditions
	'
	ActionType : Sell
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	120,                                   # TriggerID
	'NPC',                                 # TriggerType
	'크라이프',                            # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 1700
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	119,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'크라이프',                                                              # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 555',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 1701
		EndScriptID : 1704
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	118,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'크라이프',                                                                # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2002
		X : 44
		Y : 33
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	103,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'살라맨더',                                                     # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 1400
		AnswerID : 5
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	102,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'살라맨더',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 1400
		AnswerID : 4
	',# Conditions
	'
	ActionType : SetResurrectZone
		ZoneID : 2001
	'              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	100,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'살라맨더',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 1400
		AnswerID : 2
	',# Conditions
	'
	ActionType : Sell
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	99,                                                              # TriggerID
	'NPC',                                                           # TriggerType
	'살라맨더',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 1400
		AnswerID : 1
	',# Conditions
	'
	ActionType : Heal
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	98,                                    # TriggerID
	'NPC',                                 # TriggerType
	'살라맨더',                            # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 1400
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	96,                                                                                                                                                                     # TriggerID
	'NPC',                                                                                                                                                                  # TriggerType
	'살라맨더',                                                                                                                                                             # NPC
	0,                                                                                                                                                                      # QuestID
	'ConditionType : AtFirst',                                                                                                                                              # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2001
		X : 42
		Y : 36
		Dir : 1
	ActionType : PrepareShop
		NPCID : 98
		MarketConditionBuy : 25
		MarketConditionSell : 100
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	101,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'살라맨더',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 1400
		AnswerID : 3
	',# Conditions
	'
	ActionType : Buy
	'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	97,                                                                      # TriggerID
	'NPC',                                                                   # TriggerType
	'살라맨더',                                                              # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 811',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 1401
		EndScriptID : 1405
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	496,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'헌트',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 900',                              # Conditions
	'ActionType : RandomSay
		StartScriptID : 4900
		EndScriptID : 4905
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	495,                                                                      # TriggerID
	'NPC',                                                                    # TriggerType
	'헌트',                                                                   # NPC
	0,                                                                        # QuestID
	'ConditionType : AtFirst',                                                # Conditions
	'ActionType : SetPosition
		ZoneID : 1103
		X : 24
		Y : 113
		Dir : 7
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	271,                                                     # TriggerID
	'NPC',                                                   # TriggerType
	'카파티니',                                              # NPC
	0,                                                       # QuestID
	'ConditionType : Idle',                                  # Conditions
	'
	ActionType : RegenShop
		NPCID : 93
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	270,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'카파티니',                                                     # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3500
		AnswerID : 5
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	269,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카파티니',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 3500
		AnswerID : 4
	',# Conditions
	'
	ActionType : Buy
	'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	268,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카파티니',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 3500
		AnswerID : 3
	',# Conditions
	'
	ActionType : Sell
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	267,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카파티니',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 3500
		AnswerID : 2
	',# Conditions
	'
	ActionType : StashOpen
	'                                     # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	266,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'카파티니',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 3500
		AnswerID : 1
	',# Conditions
	'
	ActionType : StashSell
	'                                     # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	265,                                   # TriggerID
	'NPC',                                 # TriggerType
	'카파티니',                            # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 3500
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	264,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'카파티니',                                                              # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 897',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 3501
		EndScriptID : 3504
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	263,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'카파티니',                                                                # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 1003
		X : 27
		Y : 73
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	95,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'케빈',                                                         # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 1300
		AnswerID : 3
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	94,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'케빈',                                                         # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 1300
		AnswerID : 2
	',# Conditions
	'
	ActionType : StashOpen
	'                                    # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	91,                                                                      # TriggerID
	'NPC',                                                                   # TriggerType
	'케빈',                                                                  # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 432',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 1301
		EndScriptID : 1305
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	92,                                    # TriggerID
	'NPC',                                 # TriggerType
	'케빈',                                # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 1300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	93,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'케빈',                                                         # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 1300
		AnswerID : 1
	',# Conditions
	'
	ActionType : StashSell
	'                                    # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	90,                                                                        # TriggerID
	'NPC',                                                                     # TriggerType
	'케빈',                                                                    # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2001
		X : 22
		Y : 22
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	45,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'하스브로',                                                     # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 700
		AnswerID : 1
	',# Conditions
	'
	ActionType : Sell
	'                                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	46,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'하스브로',                                                     # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 700
		AnswerID : 2
	',# Conditions
	'
	ActionType : Buy
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	47,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'하스브로',                                                     # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 700
		AnswerID : 3
	',# Conditions
	'
	ActionType : SilverCoating
	'                                # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	49,                                                       # TriggerID
	'NPC',                                                    # TriggerType
	'하스브로',                                               # NPC
	0,                                                        # QuestID
	'ConditionType : Idle',                                   # Conditions
	'
	ActionType : RegenShop
		NPCID : 110
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	48,                                                            # TriggerID
	'NPC',                                                         # TriggerType
	'하스브로',                                                    # NPC
	0,                                                             # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 700
		AnswerID : 4
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	43,                                                                    # TriggerID
	'NPC',                                                                 # TriggerType
	'하스브로',                                                            # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 987',                              # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 701
		EndScriptID : 703
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	44,                                   # TriggerID
	'NPC',                                # TriggerType
	'하스브로',                           # NPC
	0,                                    # QuestID
	'ConditionType : TalkedBy',           # Conditions
	'ActionType : Ask
		ScriptID : 700
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	42,                                                                        # TriggerID
	'NPC',                                                                     # TriggerType
	'하스브로',                                                                # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2023
		X : 13
		Y : 46
		Dir : 3
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	75,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'코난',                                                         # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 1020
		AnswerID : 7
	',# Conditions
	'ActionType : QuitDialogue'                                     # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	74,                                                                # TriggerID
	'NPC',                                                             # TriggerType
	'코난',                                                            # NPC
	0,                                                                 # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 1020
		AnswerID : 6
	',   # Conditions
	'
	ActionType : QuitDialogue
	ActionType : GiveSpecialEventItem
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	73,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'코난',                                                         # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 1020
		AnswerID : 5
	',# Conditions
	'ActionType : TakeDonation
		Amount : 1000000
	'                # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	72,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'코난',                                                         # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 1020
		AnswerID : 4
	',# Conditions
	'ActionType : TakeDonation
		Amount : 500000
	'                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	71,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'코난',                                                         # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 1020
		AnswerID : 3
	',# Conditions
	'ActionType : TakeDonation
		Amount : 100000
	'                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	70,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'코난',                                                         # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 1020
		AnswerID : 2
	',# Conditions
	'ActionType : TakeDonation
		Amount : 50000
	'                  # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	68,                                           # TriggerID
	'NPC',                                        # TriggerType
	'코난',                                       # NPC
	0,                                            # QuestID
	'ConditionType : TalkedBy',                   # Conditions
	'ActionType : AskDynamic
		ScriptID : 1020
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	67,                                                                      # TriggerID
	'NPC',                                                                   # TriggerType
	'코난',                                                                  # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 932',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 1001
		EndScriptID : 1011
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	66,                                                                        # TriggerID
	'NPC',                                                                     # TriggerType
	'코난',                                                                    # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2023
		X : 35
		Y : 61
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	69,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'코난',                                                         # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 1020
		AnswerID : 1
	',# Conditions
	'ActionType : TakeDonation
		Amount : 10000
	'                  # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	524,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'테리',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 5600
		AnswerID : 1
	',# Conditions
	'ActionType : Sell'                                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	523,                                   # TriggerID
	'NPC',                                 # TriggerType
	'테리',                                # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 5600
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	526,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'테리',                                                         # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 5600
		AnswerID : 3
	',# Conditions
	'ActionType : QuitDialogue'                                     # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	525,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'테리',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 5600
		AnswerID : 2
	',# Conditions
	'ActionType : Buy'                                               # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	527,                                                      # TriggerID
	'NPC',                                                    # TriggerType
	'테리',                                                   # NPC
	0,                                                        # QuestID
	'ConditionType : Idle',                                   # Conditions
	'
	ActionType : RegenShop
		NPCID : 302
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	521,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'테리',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : AtFirst',                                             # Conditions
	'ActionType : SetPosition
		ZoneID : 2101
		X : 45
		Y : 82
		Dir : 1' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	522,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'테리',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1400',                             # Conditions
	'ActionType : RandomSay
		StartScriptID : 5601
		EndScriptID : 5605
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	520,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'키키',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1300',                             # Conditions
	'ActionType : RandomSay
		StartScriptID : 5501
		EndScriptID : 5505
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	519,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'키키',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : AtFirst',                                             # Conditions
	'ActionType : SetPosition
		ZoneID : 2101
		X : 41
		Y : 55
		Dir : 1' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	516,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'존',                                                                  # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1100',                             # Conditions
	'ActionType : RandomSay
		StartScriptID : 5301
		EndScriptID : 5305
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	515,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'존',                                                                  # NPC
	0,                                                                     # QuestID
	'ConditionType : AtFirst',                                             # Conditions
	'ActionType : SetPosition
		ZoneID : 2101
		X : 28
		Y : 20
		Dir : 7' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	427,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'타냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4305
		AnswerID : 1
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	426,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'타냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4304
		AnswerID : 3
	',# Conditions
	'ActionType : Ask
		ScriptID : 4305
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	428,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'타냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4306
		AnswerID : 1
	',# Conditions
	'ActionType : TeachSkill
		DomainType : HEAL
	'                  # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	424,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'타냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4304
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 4303
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	420,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'타냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4302
		AnswerID : 4
	',# Conditions
	'ActionType : Ask
		ScriptID : 4305
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	419,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'타냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4302
		AnswerID : 3
	',# Conditions
	'ActionType : Tutorial
		Interface : COMPUTER
	'                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	418,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'타냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4302
		AnswerID : 2
	',# Conditions
	'ActionType : Ask
		ScriptID : 4304
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	417,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'타냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4302
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 4303
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	416,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'타냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4301
		AnswerID : 4
	',# Conditions
	'ActionType : Ask
		ScriptID : 4306
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	415,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'타냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4301
		AnswerID : 3
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	414,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'타냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4301
		AnswerID : 2
	',# Conditions
	'ActionType : Tutorial
		Interface : COMPUTER
	'                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	413,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'타냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4301
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 4302
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	411,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'타냐',                                                                  # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 1123',                               # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 4307
		EndScriptID : 4317
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	410,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'타냐',                                                                    # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2101
		X : 70
		Y : 63
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	412,                                   # TriggerID
	'NPC',                                 # TriggerType
	'타냐',                                # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 4301
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	423,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'타냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4303
		AnswerID : 3
	',# Conditions
	'ActionType : Ask
		ScriptID : 4305
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	421,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'타냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4303
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 4304
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	422,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'타냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4303
		AnswerID : 2
	',# Conditions
	'ActionType : Tutorial
		Interface : COMPUTER
	'                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	425,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'타냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4304
		AnswerID : 2
	',# Conditions
	'ActionType : Tutorial
		Interface : COMPUTER
	'                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	433,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'타냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4306
		AnswerID : 6
	',# Conditions
	'ActionType : Ask
		ScriptID : 4305
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	432,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'타냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4306
		AnswerID : 5
	',# Conditions
	'ActionType : Tutorial
		Interface : COMPUTER
	'                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	431,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'타냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4306
		AnswerID : 4
	',# Conditions
	'ActionType : Ask
		ScriptID : 4304
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	430,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'타냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4306
		AnswerID : 3
	',# Conditions
	'ActionType : Ask
		ScriptID : 4303
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	429,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'타냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4306
		AnswerID : 2
	',# Conditions
	'ActionType : TeachSkill
		DomainType : ENCHANT
	'               # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	547,                                                                    # TriggerID
	'NPC',                                                                  # TriggerType
	'조나단',                                                               # NPC
	0,                                                                      # QuestID
	'ConditionType : AtFirst',                                              # Conditions
	'ActionType : SetPosition
		ZoneID : 2101
		X : 100
		Y : 83
		Dir : 3' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	548,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'조나단',                                                              # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 850',                              # Conditions
	'ActionType : RandomSay
		StartScriptID : 6401
		EndScriptID : 6405
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	213,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'샤모르',                                                                  # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2013
		X : 20
		Y : 33
		Dir : 3
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	219,                                                      # TriggerID
	'NPC',                                                    # TriggerType
	'샤모르',                                                 # NPC
	0,                                                        # QuestID
	'ConditionType : Idle',                                   # Conditions
	'
	ActionType : RegenShop
		NPCID : 162
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	218,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'샤모르',                                                       # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3000
		AnswerID : 3
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	217,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'샤모르',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 3000
		AnswerID : 2
	',# Conditions
	'
	ActionType : Buy
	'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	216,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'샤모르',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 3000
		AnswerID : 1
	',# Conditions
	'
	ActionType : Sell
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	215,                                   # TriggerID
	'NPC',                                 # TriggerType
	'샤모르',                              # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 3000
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	214,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'샤모르',                                                                # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 533',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 3001
		EndScriptID : 3006
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	559,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'캐롤',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1275',                             # Conditions
	'ActionType : RandomSay
		StartScriptID : 6701
		EndScriptID : 6705
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	558,                                                                    # TriggerID
	'NPC',                                                                  # TriggerType
	'캐롤',                                                                 # NPC
	0,                                                                      # QuestID
	'ConditionType : AtFirst',                                              # Conditions
	'ActionType : SetPosition
		ZoneID : 2101
		X : 89
		Y : 138
		Dir : 3' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	682,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'레이븐',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7801
		AnswerID : 3
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	683,                                                      # TriggerID
	'NPC',                                                    # TriggerType
	'레이븐',                                                 # NPC
	0,                                                        # QuestID
	'ConditionType : Idle',                                   # Conditions
	'
	ActionType : RegenShop
		NPCID : 370
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	679,                                   # TriggerID
	'NPC',                                 # TriggerType
	'레이븐',                              # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 7801
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	680,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'레이븐',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7801
		AnswerID : 1
	',# Conditions
	'ActionType : Sell'                                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	681,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'레이븐',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7801
		AnswerID : 2
	',# Conditions
	'ActionType : Buy'                                               # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	678,                                                                    # TriggerID
	'NPC',                                                                  # TriggerType
	'레이븐',                                                               # NPC
	0,                                                                      # QuestID
	'ConditionType : AtFirst',                                              # Conditions
	'ActionType : SetPosition
		ZoneID : 34
		X : 35
		Y : 190
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	474,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'레베카',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4701
		AnswerID : 2
	',# Conditions
	'ActionType : Ask
		ScriptID : 4708
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	492,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'레베카',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4708
		AnswerID : 6
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	491,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'레베카',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4708
		AnswerID : 5
	',# Conditions
	'ActionType : TakeDonation
		Amount : 1000000'                   # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	490,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'레베카',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4708
		AnswerID : 4
	',# Conditions
	'ActionType : TakeDonation
		Amount : 500000'                    # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	489,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'레베카',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4708
		AnswerID : 3
	',# Conditions
	'ActionType : TakeDonation
		Amount : 100000'                    # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	488,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'레베카',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4708
		AnswerID : 2
	',# Conditions
	'ActionType : TakeDonation
		Amount : 50000'                     # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	487,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'레베카',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4708
		AnswerID : 1
	',# Conditions
	'ActionType : TakeDonation
		Amount : 10000'                     # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	486,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'레베카',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4707
		AnswerID : 1
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	485,                                                                                           # TriggerID
	'NPC',                                                                                         # TriggerType
	'레베카',                                                                                      # NPC
	0,                                                                                             # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4706
		AnswerID : 1
	',                              # Conditions
	'ActionType : QuitDialogue
	ActionType : ActivatePortal
		ZoneID : 1105
		X : 108
		Y : 215
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	475,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'레베카',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4701
		AnswerID : 3
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	484,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'레베카',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4705
		AnswerID : 2
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	483,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'레베카',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4705
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 4707
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	482,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'레베카',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4704
		AnswerID : 2
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	481,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'레베카',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4704
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 4706
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	480,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'레베카',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4703
		AnswerID : 3
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	479,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'레베카',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4703
		AnswerID : 2
	',# Conditions
	'ActionType : Ask
		ScriptID : 4705
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	478,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'레베카',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4703
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 4704
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	477,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'레베카',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4702
		AnswerID : 2
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	476,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'레베카',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4702
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 4703
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	473,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'레베카',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4701
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 4702
	'                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	472,                                 # TriggerID
	'NPC',                               # TriggerType
	'레베카',                            # NPC
	0,                                   # QuestID
	'ConditionType : TalkedBy',          # Conditions
	'ActionType : Ask
		ScriptID : 4701' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	471,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'레베카',                                                              # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1123',                             # Conditions
	'ActionType : RandomSay
		StartScriptID : 4710
		EndScriptID : 4717
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	470,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'레베카',                                                                # NPC
	0,                                                                       # QuestID
	'ConditionType : AtFirst',                                               # Conditions
	'ActionType : SetPosition
		ZoneID : 1104
		X : 36
		Y : 27
		Dir : 2
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	1,                                                                       # TriggerID
	'NPC',                                                                   # TriggerType
	'그루버',                                                                # NPC
	0,                                                                       # QuestID
	'ConditionType : AtFirst',                                               # Conditions
	'ActionType : SetPosition
		ZoneID : 2022
		X : 38
		Y : 25
		Dir : 3
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	3,                                    # TriggerID
	'NPC',                                # TriggerType
	'그루버',                             # NPC
	0,                                    # QuestID
	'ConditionType : TalkedBy',           # Conditions
	'ActionType : Ask
		ScriptID : 100
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	5,                                                              # TriggerID
	'NPC',                                                          # TriggerType
	'그루버',                                                       # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 100
		AnswerID : 2
	',# Conditions
	'ActionType : Buy'                                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	6,                                                             # TriggerID
	'NPC',                                                         # TriggerType
	'그루버',                                                      # NPC
	0,                                                             # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 100
		AnswerID : 3
	',# Conditions
	'ActionType : QuitDialogue '                                   # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	4,                                                              # TriggerID
	'NPC',                                                          # TriggerType
	'그루버',                                                       # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 100
		AnswerID : 1
	',# Conditions
	'ActionType : Sell'                                             # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	2,                                                                   # TriggerID
	'NPC',                                                               # TriggerType
	'그루버',                                                            # NPC
	0,                                                                   # QuestID
	'ConditionType : EveryTime
		Turn : 674',                            # Conditions
	'ActionType : RandomSay
		StartScriptID : 101
		EndScriptID : 105
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	7,                                                      # TriggerID
	'NPC',                                                  # TriggerType
	'그루버',                                               # NPC
	0,                                                      # QuestID
	'ConditionType : Idle',                                 # Conditions
	' ActionType : RegenShop
		NPCID : 95
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	171,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'그리픈',                                                                  # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2011
		X : 35
		Y : 26
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	174,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'그리픈',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 2400
		AnswerID : 1
	',# Conditions
	'
	ActionType : Repair
	'                                        # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	173,                                   # TriggerID
	'NPC',                                 # TriggerType
	'그리픈',                              # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 2400
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	172,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'그리픈',                                                                # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 576',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 2401
		EndScriptID : 2404
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	175,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'그리픈',                                                       # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 2400
		AnswerID : 2
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	469,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'게리',                                                                    # NPC
	0,                                                                         # QuestID
	'ConditionType : Idle',                                                    # Conditions
	'ActionType : Wander
		X : 10
		Y : 9
		Radius : 2
		MovePercentage : 5
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	468,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'게리',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4420
		AnswerID : 3
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	467,                                                                                        # TriggerID
	'NPC',                                                                                      # TriggerType
	'게리',                                                                                     # NPC
	0,                                                                                          # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4420
		AnswerID : 2
	',                           # Conditions
	'ActionType : QuitDialogue
	ActionType : ActivatePortal
		ZoneID : 2004
		X : 7
		Y : 13
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	466,                                                                                        # TriggerID
	'NPC',                                                                                      # TriggerType
	'게리',                                                                                     # NPC
	0,                                                                                          # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4420
		AnswerID : 1
	',                           # Conditions
	'ActionType : QuitDialogue
	ActionType : ActivatePortal
		ZoneID : 2024
		X : 7
		Y : 13
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	465,                                   # TriggerID
	'NPC',                                 # TriggerType
	'게리',                                # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 4420
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	464,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'게리',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1123',                             # Conditions
	'ActionType : RandomSay
		StartScriptID : 4521
		EndScriptID : 4524
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	463,                                                                    # TriggerID
	'NPC',                                                                  # TriggerType
	'게리',                                                                 # NPC
	0,                                                                      # QuestID
	'ConditionType : AtFirst',                                              # Conditions
	'ActionType : SetPosition
		ZoneID : 2014
		X : 10
		Y : 9
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	193,                                   # TriggerID
	'NPC',                                 # TriggerType
	'니콜라이',                            # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 2700
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	197,                                                      # TriggerID
	'NPC',                                                    # TriggerType
	'니콜라이',                                               # NPC
	0,                                                        # QuestID
	'ConditionType : Idle',                                   # Conditions
	'
	ActionType : RegenShop
		NPCID : 160
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	196,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'니콜라이',                                                     # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 2700
		AnswerID : 3
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	195,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'니콜라이',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 2700
		AnswerID : 2
	',# Conditions
	'
	ActionType : Buy
	'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	194,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'니콜라이',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 2700
		AnswerID : 1
	',# Conditions
	'
	ActionType : Sell
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	192,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'니콜라이',                                                              # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 432',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 2701
		EndScriptID : 2704
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	191,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'니콜라이',                                                                # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2012
		X : 33
		Y : 24
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	518,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'리사',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1200',                             # Conditions
	'ActionType : RandomSay
		StartScriptID : 5401
		EndScriptID : 5405
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	517,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'리사',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : AtFirst',                                             # Conditions
	'ActionType : SetPosition
		ZoneID : 2101
		X : 29
		Y : 42
		Dir : 1' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	198,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'리차드슨',                                                                # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2012
		X : 42
		Y : 33
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	204,                                                      # TriggerID
	'NPC',                                                    # TriggerType
	'리차드슨',                                               # NPC
	0,                                                        # QuestID
	'ConditionType : Idle',                                   # Conditions
	'
	ActionType : RegenShop
		NPCID : 161
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	202,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'리차드슨',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 2800
		AnswerID : 2
	',# Conditions
	'
	ActionType : Buy
	'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	201,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'리차드슨',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 2800
		AnswerID : 1
	',# Conditions
	'
	ActionType : Sell
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	203,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'리차드슨',                                                     # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 2800
		AnswerID : 3
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	199,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'리차드슨',                                                              # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 555',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 2801
		EndScriptID : 2805
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	200,                                   # TriggerID
	'NPC',                                 # TriggerType
	'리차드슨',                            # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 2800
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	450,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'매튜',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1123',                             # Conditions
	'ActionType : RandomSay
		StartScriptID : 4401
		EndScriptID : 4405
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	449,                                                                    # TriggerID
	'NPC',                                                                  # TriggerType
	'매튜',                                                                 # NPC
	0,                                                                      # QuestID
	'ConditionType : AtFirst',                                              # Conditions
	'ActionType : SetPosition
		ZoneID : 2024
		X : 10
		Y : 9
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	452,                                                                                        # TriggerID
	'NPC',                                                                                      # TriggerType
	'매튜',                                                                                     # NPC
	0,                                                                                          # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4400
		AnswerID : 1
	',                           # Conditions
	'ActionType : QuitDialogue
	ActionType : ActivatePortal
		ZoneID : 2004
		X : 7
		Y : 13
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	455,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'매튜',                                                                    # NPC
	0,                                                                         # QuestID
	'ConditionType : Idle',                                                    # Conditions
	'ActionType : Wander
		X : 10
		Y : 9
		Radius : 2
		MovePercentage : 5
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	454,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'매튜',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4400
		AnswerID : 3
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	453,                                                                                         # TriggerID
	'NPC',                                                                                       # TriggerType
	'매튜',                                                                                      # NPC
	0,                                                                                           # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4400
		AnswerID : 2
	',                            # Conditions
	'ActionType : QuitDialogue
	ActionType : ActivatePortal
		ZoneID : 2014 
		X : 7
		Y : 13
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	451,                                   # TriggerID
	'NPC',                                 # TriggerType
	'매튜',                                # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 4400
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	514,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'마크',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1000',                             # Conditions
	'ActionType : RandomSay
		StartScriptID : 5201
		EndScriptID : 5205
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	513,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'마크',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : AtFirst',                                             # Conditions
	'ActionType : SetPosition
		ZoneID : 2101
		X : 31
		Y : 17
		Dir : 7' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	544,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'요코',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1050',                             # Conditions
	'ActionType : RandomSay
		StartScriptID : 6201
		EndScriptID : 6205
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	543,                                                                    # TriggerID
	'NPC',                                                                  # TriggerType
	'요코',                                                                 # NPC
	0,                                                                      # QuestID
	'ConditionType : AtFirst',                                              # Conditions
	'ActionType : SetPosition
		ZoneID : 2101
		X : 117
		Y : 64
		Dir : 3' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	16,                                   # TriggerID
	'NPC',                                # TriggerType
	'요한',                               # NPC
	0,                                    # QuestID
	'ConditionType : TalkedBy',           # Conditions
	'ActionType : Ask
		ScriptID : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	17,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'요한',                                                         # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 300
		AnswerID : 1
	',# Conditions
	'
	ActionType : Heal
	'                                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	14,                                                                                                                                                                      # TriggerID
	'NPC',                                                                                                                                                                   # TriggerType
	'요한',                                                                                                                                                                  # NPC
	0,                                                                                                                                                                       # QuestID
	'ConditionType : AtFirst',                                                                                                                                               # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2021
		X : 43
		Y : 39
		Dir : 1
	ActionType : PrepareShop
		NPCID : 101
		MarketConditionBuy : 25
		MarketConditionSell : 100
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	18,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'요한',                                                         # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 300
		AnswerID : 2
	',# Conditions
	'
	ActionType : Sell
	'                                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	15,                                                                    # TriggerID
	'NPC',                                                                 # TriggerType
	'요한',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 546',                              # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 301
		EndScriptID : 305
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	21,                                                            # TriggerID
	'NPC',                                                         # TriggerType
	'요한',                                                        # NPC
	0,                                                             # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 300
		AnswerID : 5
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	20,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'요한',                                                         # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 300
		AnswerID : 4
	',# Conditions
	'
	ActionType : SetResurrectZone
		ZoneID : 2021
	'             # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	19,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'요한',                                                         # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 300
		AnswerID : 3
	',# Conditions
	'
	ActionType : Buy
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	53,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'여와',                                                         # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 800
		AnswerID : 1
	',# Conditions
	'
	ActionType : TeachSkill
		DomainType : BLADE
	'              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	51,                                                                    # TriggerID
	'NPC',                                                                 # TriggerType
	'여와',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1024',                             # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 801
		EndScriptID : 806
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	56,                                                            # TriggerID
	'NPC',                                                         # TriggerType
	'여와',                                                        # NPC
	0,                                                             # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 800
		AnswerID : 4
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	57,                                                      # TriggerID
	'NPC',                                                   # TriggerType
	'여와',                                                  # NPC
	0,                                                       # QuestID
	'ConditionType : Idle',                                  # Conditions
	'
	ActionType : RegenShop
		NPCID : 14
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	55,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'여와',                                                         # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 800
		AnswerID : 3
	',# Conditions
	'
	ActionType : Buy
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	50,                                                                        # TriggerID
	'NPC',                                                                     # TriggerType
	'여와',                                                                    # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2023
		X : 41
		Y : 30
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	52,                                   # TriggerID
	'NPC',                                # TriggerType
	'여와',                               # NPC
	0,                                    # QuestID
	'ConditionType : TalkedBy',           # Conditions
	'ActionType : Ask
		ScriptID : 800
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	54,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'여와',                                                         # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 800
		AnswerID : 2
	',# Conditions
	'
	ActionType : Sell
	'                                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	23,                                                                    # TriggerID
	'NPC',                                                                 # TriggerType
	'요시하라',                                                            # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 444',                              # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 401
		EndScriptID : 406
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	26,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'요시하라',                                                     # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 400
		AnswerID : 2
	',# Conditions
	'
	ActionType : Buy
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	28,                                                       # TriggerID
	'NPC',                                                    # TriggerType
	'요시하라',                                               # NPC
	0,                                                        # QuestID
	'ConditionType : Idle',                                   # Conditions
	'
	ActionType : RegenShop
		NPCID : 100
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	25,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'요시하라',                                                     # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 400
		AnswerID : 1
	',# Conditions
	'
	ActionType : Sell
	'                                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	27,                                                            # TriggerID
	'NPC',                                                         # TriggerType
	'요시하라',                                                    # NPC
	0,                                                             # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 400
		AnswerID : 3
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	24,                                   # TriggerID
	'NPC',                                # TriggerType
	'요시하라',                           # NPC
	0,                                    # QuestID
	'ConditionType : TalkedBy',           # Conditions
	'ActionType : Ask
		ScriptID : 400
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	22,                                                                        # TriggerID
	'NPC',                                                                     # TriggerType
	'요시하라',                                                                # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2022
		X : 19
		Y : 25
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	539,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'에드',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : AtFirst',                                             # Conditions
	'ActionType : SetPosition
		ZoneID : 2101
		X : 97
		Y : 19
		Dir : 5' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	540,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'에드',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1250',                             # Conditions
	'ActionType : RandomSay
		StartScriptID : 6001
		EndScriptID : 6005
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	446,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'에르체베트 바토리',                                             # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4605
		AnswerID : 2
	',# Conditions
	'ActionType : Ask
		ScriptID : 4607'                             # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	445,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'에르체베트 바토리',                                             # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4605
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 4606'                             # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	444,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'에르체베트 바토리',                                             # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4604
		AnswerID : 1
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	442,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'에르체베트 바토리',                                             # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4602
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 4603'                             # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	439,                                                           # TriggerID
	'NPC',                                                         # TriggerType
	'에르체베트 바토리',                                           # NPC
	0,                                                             # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4601
		AnswerID : 1',# Conditions
	'ActionType : Ask
		ScriptID : 4604
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	441,                                                           # TriggerID
	'NPC',                                                         # TriggerType
	'에르체베트 바토리',                                           # NPC
	0,                                                             # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4601
		AnswerID : 3',# Conditions
	'ActionType : Ask
		ScriptID : 4605
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	438,                                                           # TriggerID
	'NPC',                                                         # TriggerType
	'에르체베트 바토리',                                           # NPC
	0,                                                             # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4600
		AnswerID : 2',# Conditions
	'ActionType : QuitDialogue'                                    # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	448,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'에르체베트 바토리',                                             # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4607
		AnswerID : 1
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	447,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'에르체베트 바토리',                                             # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4606
		AnswerID : 1
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	443,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'에르체베트 바토리',                                             # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4603
		AnswerID : 1
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	440,                                                           # TriggerID
	'NPC',                                                         # TriggerType
	'에르체베트 바토리',                                           # NPC
	0,                                                             # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4601
		AnswerID : 2',# Conditions
	'ActionType : Ask
		ScriptID : 4602
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	437,                                                           # TriggerID
	'NPC',                                                         # TriggerType
	'에르체베트 바토리',                                           # NPC
	0,                                                             # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4600
		AnswerID : 1',# Conditions
	'ActionType : Ask
		ScriptID : 4601
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	435,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'에르체베트 바토리',                                                     # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 748',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 4609
		EndScriptID : 4626
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	436,                                   # TriggerID
	'NPC',                                 # TriggerType
	'에르체베트 바토리',                   # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 4600
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	434,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'에르체베트 바토리',                                                     # NPC
	0,                                                                       # QuestID
	'ConditionType : AtFirst',                                               # Conditions
	'ActionType : SetPosition
		ZoneID : 1104
		X : 23
		Y : 21
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	564,                                                                    # TriggerID
	'NPC',                                                                  # TriggerType
	'엘렌',                                                                 # NPC
	0,                                                                      # QuestID
	'ConditionType : AtFirst',                                              # Conditions
	'ActionType : SetPosition
		ZoneID : 2102
		X : 23
		Y : 100
		Dir : 1' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	565,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'엘렌',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1575',                             # Conditions
	'ActionType : RandomSay
		StartScriptID : 7001
		EndScriptID : 7005
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	190,                                                      # TriggerID
	'NPC',                                                    # TriggerType
	'예브게니',                                               # NPC
	0,                                                        # QuestID
	'ConditionType : Idle',                                   # Conditions
	'
	ActionType : RegenShop
		NPCID : 159
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	189,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'예브게니',                                                     # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 2600
		AnswerID : 3
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	187,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'예브게니',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 2600
		AnswerID : 1
	',# Conditions
	'
	ActionType : Sell
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	186,                                   # TriggerID
	'NPC',                                 # TriggerType
	'예브게니',                            # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 2600
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	185,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'예브게니',                                                              # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 677',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 2601
		EndScriptID : 2606
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	184,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'예브게니',                                                                # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2012
		X : 17
		Y : 29
		Dir : 3
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	188,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'예브게니',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 2600
		AnswerID : 2
	',# Conditions
	'
	ActionType : Buy
	'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	546,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'랄프',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 950',                              # Conditions
	'ActionType : RandomSay
		StartScriptID : 6301
		EndScriptID : 6305
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	545,                                                                    # TriggerID
	'NPC',                                                                  # TriggerType
	'랄프',                                                                 # NPC
	0,                                                                      # QuestID
	'ConditionType : AtFirst',                                              # Conditions
	'ActionType : SetPosition
		ZoneID : 2101
		X : 109
		Y : 70
		Dir : 3' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	225,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'라흐마노프',                                                    # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 3100
		AnswerID : 3
	',# Conditions
	'
	ActionType : Buy
	'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	222,                                   # TriggerID
	'NPC',                                 # TriggerType
	'라흐마노프',                          # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 3100
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	223,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'라흐마노프',                                                    # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 3100
		AnswerID : 1
	',# Conditions
	'
	ActionType : TeachSkill
		DomainType : HEAL
	'                # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	221,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'라흐마노프',                                                            # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 657',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 3101
		EndScriptID : 3103
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	220,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'라흐마노프',                                                              # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2013
		X : 42
		Y : 33
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	227,                                                      # TriggerID
	'NPC',                                                    # TriggerType
	'라흐마노프',                                             # NPC
	0,                                                        # QuestID
	'ConditionType : Idle',                                   # Conditions
	'
	ActionType : RegenShop
		NPCID : 163
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	226,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'라흐마노프',                                                   # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3100
		AnswerID : 4
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	224,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'라흐마노프',                                                    # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 3100
		AnswerID : 2
	',# Conditions
	'
	ActionType : Sell
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	677,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'라르바',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7705
		AnswerID : 1
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	669,                                                                    # TriggerID
	'NPC',                                                                  # TriggerType
	'라르바',                                                               # NPC
	0,                                                                      # QuestID
	'ConditionType : AtFirst',                                              # Conditions
	'ActionType : SetPosition
		ZoneID : 23
		X : 129
		Y : 86
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	675,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'라르바',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7703
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 7704'                             # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	674,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'라르바',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7702
		AnswerID : 2
	',# Conditions
	'ActionType : Ask
		ScriptID : 7705'                             # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	673,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'라르바',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7702
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 7703'                             # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	676,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'라르바',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7704
		AnswerID : 1
	',# Conditions
	'ActionType : QuitDialogue
	ActionType : Restore'                # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	672,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'라르바',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7701
		AnswerID : 2
	',# Conditions
	'ActionType : Ask
		ScriptID : 7705'                             # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	671,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'라르바',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7701
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 7702'                             # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	670,                                   # TriggerID
	'NPC',                                 # TriggerType
	'라르바',                              # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 7701
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	552,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'폴',                                                            # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 6500
		AnswerID : 1
	',# Conditions
	'ActionType : Sell'                                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	551,                                   # TriggerID
	'NPC',                                 # TriggerType
	'폴',                                  # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 6500
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	554,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'폴',                                                           # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 6500
		AnswerID : 3
	',# Conditions
	'ActionType : QuitDialogue'                                     # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	553,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'폴',                                                            # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 6500
		AnswerID : 2
	',# Conditions
	'ActionType : Buy'                                               # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	555,                                                      # TriggerID
	'NPC',                                                    # TriggerType
	'폴',                                                     # NPC
	0,                                                        # QuestID
	'ConditionType : Idle',                                   # Conditions
	'
	ActionType : RegenShop
		NPCID : 311
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	550,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'폴',                                                                  # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1175',                             # Conditions
	'ActionType : RandomSay
		StartScriptID : 6501
		EndScriptID : 6505
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	549,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'폴',                                                                  # NPC
	0,                                                                     # QuestID
	'ConditionType : AtFirst',                                             # Conditions
	'ActionType : SetPosition
		ZoneID : 2101
		X : 74
		Y : 88
		Dir : 1' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	563,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'트리스탄',                                                            # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1475',                             # Conditions
	'ActionType : RandomSay
		StartScriptID : 6901
		EndScriptID : 6905
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	562,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'트리스탄',                                                            # NPC
	0,                                                                     # QuestID
	'ConditionType : AtFirst',                                             # Conditions
	'ActionType : SetPosition
		ZoneID : 2102
		X : 21
		Y : 86
		Dir : 7' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	536,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'파비안',                                                              # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1450',                             # Conditions
	'ActionType : RandomSay
		StartScriptID : 5801
		EndScriptID : 5805
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	535,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'파비안',                                                              # NPC
	0,                                                                     # QuestID
	'ConditionType : AtFirst',                                             # Conditions
	'ActionType : SetPosition
		ZoneID : 2101
		X : 61
		Y : 14
		Dir : 1' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	567,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'패트리샤',                                                            # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1675',                             # Conditions
	'ActionType : RandomSay
		StartScriptID : 7101
		EndScriptID : 7105
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	566,                                                                    # TriggerID
	'NPC',                                                                  # TriggerType
	'패트리샤',                                                             # NPC
	0,                                                                      # QuestID
	'ConditionType : AtFirst',                                              # Conditions
	'ActionType : SetPosition
		ZoneID : 2102
		X : 31
		Y : 102
		Dir : 3' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	541,                                                                    # TriggerID
	'NPC',                                                                  # TriggerType
	'브랜다',                                                               # NPC
	0,                                                                      # QuestID
	'ConditionType : AtFirst',                                              # Conditions
	'ActionType : SetPosition
		ZoneID : 2101
		X : 103
		Y : 50
		Dir : 1' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	542,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'브랜다',                                                              # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1150',                             # Conditions
	'ActionType : RandomSay
		StartScriptID : 6101
		EndScriptID : 6105
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	251,                                                               # TriggerID
	'NPC',                                                             # TriggerType
	'브리콜라카스',                                                    # NPC
	0,                                                                 # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3400
		AnswerID : 3
	',   # Conditions
	'
	ActionType : QuitDialogue
	ActionType : GiveSpecialEventItem
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	256,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'브리콜라카스',                                                 # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3409
		AnswerID : 4
	',# Conditions
	'ActionType : QuitDialogue'                                     # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	249,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'브리콜라카스',                                                  # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 3400
		AnswerID : 1
	',# Conditions
	'ActionType : TeachSkill
		DomainType : VAMPIRE
	'               # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	246,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'브리콜라카스',                                                            # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 1003
		X : 91
		Y : 56
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	247,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'브리콜라카스',                                                          # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 549',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 3451
		EndScriptID : 3457
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	262,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'브리콜라카스',                                                 # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3412
		AnswerID : 2
	',# Conditions
	'ActionType : QuitDialogue'                                     # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	253,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'브리콜라카스',                                                 # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3409
		AnswerID : 1
	',# Conditions
	'ActionType : Ask
		ScriptID : 3410'                            # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	257,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'브리콜라카스',                                                 # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3410
		AnswerID : 1
	',# Conditions
	'ActionType : RedistributeAttr
		AttrType : STR'                # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	255,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'브리콜라카스',                                                 # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3409
		AnswerID : 3
	',# Conditions
	'ActionType : Ask
		ScriptID : 3412'                            # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	254,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'브리콜라카스',                                                 # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3409
		AnswerID : 2
	',# Conditions
	'ActionType : Ask
		ScriptID : 3411'                            # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	261,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'브리콜라카스',                                                 # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3412
		AnswerID : 1
	',# Conditions
	'ActionType : RedistributeAttr
		AttrType : INT'                # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	259,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'브리콜라카스',                                                 # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3411
		AnswerID : 1
	',# Conditions
	'ActionType : RedistributeAttr
		AttrType : DEX'                # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	260,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'브리콜라카스',                                                 # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3411
		AnswerID : 2
	',# Conditions
	'ActionType : QuitDialogue'                                     # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	258,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'브리콜라카스',                                                 # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3410
		AnswerID : 2
	',# Conditions
	'ActionType : QuitDialogue'                                     # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	252,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'브리콜라카스',                                                 # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3400
		AnswerID : 4
	',# Conditions
	'ActionType : QuitDialogue'                                     # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	250,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'브리콜라카스',                                                 # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3400
		AnswerID : 2
	',# Conditions
	'ActionType : Ask
		ScriptID : 3409
	'                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	248,                                          # TriggerID
	'NPC',                                        # TriggerType
	'브리콜라카스',                               # NPC
	0,                                            # QuestID
	'ConditionType : TalkedBy',                   # Conditions
	'ActionType : AskDynamic
		ScriptID : 3400
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	667,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'블라드 테페즈',                                                 # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7606
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7607
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	658,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'블라드 테페즈',                                                 # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7601
		AnswerID : 2
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	664,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'블라드 테페즈',                                                 # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7604
		AnswerID : 1
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	657,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'블라드 테페즈',                                                 # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7601
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7602
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	655,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'블라드 테페즈',                                                         # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 549',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 7611
		EndScriptID : 7615
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	668,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'블라드 테페즈',                                                 # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7607
		AnswerID : 1
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	663,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'블라드 테페즈',                                                 # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7603
		AnswerID : 1
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	661,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'블라드 테페즈',                                                 # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7602
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7605
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	665,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'블라드 테페즈',                                                 # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7604
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7603
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	666,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'블라드 테페즈',                                                 # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7605
		AnswerID : 1
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	654,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'블라드 테페즈',                                                           # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 1114
		X : 23
		Y : 16
		Dir : 3
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	662,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'블라드 테페즈',                                                 # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7602
		AnswerID : 4
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7606
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	660,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'블라드 테페즈',                                                 # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7602
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7604
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	659,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'블라드 테페즈',                                                 # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7602
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7603
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	656,                                   # TriggerID
	'NPC',                                 # TriggerType
	'블라드 테페즈',                       # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 7601
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	177,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'싱',                                                                    # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 986',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 2501
		EndScriptID : 2506
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	178,                                   # TriggerID
	'NPC',                                 # TriggerType
	'싱',                                  # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 2500
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	179,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'싱',                                                            # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 2500
		AnswerID : 1
	',# Conditions
	'
	ActionType : Heal
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	176,                                                                                                                                                                    # TriggerID
	'NPC',                                                                                                                                                                  # TriggerType
	'싱',                                                                                                                                                                   # NPC
	0,                                                                                                                                                                      # QuestID
	'ConditionType : AtFirst',                                                                                                                                              # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2011
		X : 42
		Y : 39
		Dir : 1
	ActionType : PrepareShop
		NPCID : 13
		MarketConditionBuy : 25
		MarketConditionSell : 100
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	183,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'싱',                                                           # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 2500
		AnswerID : 5
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	181,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'싱',                                                            # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 2500
		AnswerID : 3
	',# Conditions
	'
	ActionType : Buy
	'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	182,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'싱',                                                            # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 2500
		AnswerID : 4
	',# Conditions
	'
	ActionType : SetResurrectZone
		ZoneID : 2011
	'              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	180,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'싱',                                                            # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 2500
		AnswerID : 2
	',# Conditions
	'
	ActionType : Sell
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	281,                                   # TriggerID
	'NPC',                                 # TriggerType
	'쎄쓰',                                # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 3700
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	280,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'쎄쓰',                                                                  # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 587',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 3701
		EndScriptID : 3706
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	283,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'쎄쓰',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 3700
		AnswerID : 2
	',# Conditions
	'
	ActionType : Buy
	'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	282,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'쎄쓰',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 3700
		AnswerID : 1
	',# Conditions
	'
	ActionType : Sell
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	285,                                                      # TriggerID
	'NPC',                                                    # TriggerType
	'쎄쓰',                                                   # NPC
	0,                                                        # QuestID
	'ConditionType : Idle',                                   # Conditions
	'
	ActionType : RegenShop
		NPCID : 219
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	284,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'쎄쓰',                                                         # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3700
		AnswerID : 3
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	279,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'쎄쓰',                                                                    # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 1003
		X : 46
		Y : 98
		Dir : 3
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	457,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'스킵',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1123',                             # Conditions
	'ActionType : RandomSay
		StartScriptID : 4411
		EndScriptID : 4414
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	462,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'스킵',                                                                    # NPC
	0,                                                                         # QuestID
	'ConditionType : Idle',                                                    # Conditions
	'ActionType : Wander
		X : 10
		Y : 9
		Radius : 2
		MovePercentage : 5
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	459,                                                                                        # TriggerID
	'NPC',                                                                                      # TriggerType
	'스킵',                                                                                     # NPC
	0,                                                                                          # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4410
		AnswerID : 1
	',                           # Conditions
	'ActionType : QuitDialogue
	ActionType : ActivatePortal
		ZoneID : 2024
		X : 7
		Y : 13
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	456,                                                                    # TriggerID
	'NPC',                                                                  # TriggerType
	'스킵',                                                                 # NPC
	0,                                                                      # QuestID
	'ConditionType : AtFirst',                                              # Conditions
	'ActionType : SetPosition
		ZoneID : 2004
		X : 10
		Y : 9
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	461,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'스킵',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4410
		AnswerID : 3
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	458,                                   # TriggerID
	'NPC',                                 # TriggerType
	'스킵',                                # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 4410
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	460,                                                                                        # TriggerID
	'NPC',                                                                                      # TriggerType
	'스킵',                                                                                     # NPC
	0,                                                                                          # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 4410
		AnswerID : 2
	',                           # Conditions
	'ActionType : QuitDialogue
	ActionType : ActivatePortal
		ZoneID : 2014
		X : 7
		Y : 13
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	235,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'스토야노프',                                                   # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3200
		AnswerID : 5
	',# Conditions
	'ActionType : TakeDonation
		Amount : 1000000
	'                # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	234,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'스토야노프',                                                   # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3200
		AnswerID : 4
	',# Conditions
	'ActionType : TakeDonation
		Amount : 500000
	'                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	236,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'스토야노프',                                                   # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3200
		AnswerID : 6
	',# Conditions
	'ActionType : QuitDialogue'                                     # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	233,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'스토야노프',                                                   # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3200
		AnswerID : 3
	',# Conditions
	'ActionType : TakeDonation
		Amount : 100000
	'                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	228,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'스토야노프',                                                              # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2013
		X : 34
		Y : 57
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	231,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'스토야노프',                                                   # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3200
		AnswerID : 1
	',# Conditions
	'ActionType : TakeDonation
		Amount : 10000
	'                  # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	230,                                   # TriggerID
	'NPC',                                 # TriggerType
	'스토야노프',                          # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 3200
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	229,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'스토야노프',                                                            # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 999',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 3201
		EndScriptID : 3211
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	232,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'스토야노프',                                                   # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3200
		AnswerID : 2
	',# Conditions
	'ActionType : TakeDonation
		Amount : 50000
	'                  # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	8,                                                                     # TriggerID
	'NPC',                                                                 # TriggerType
	'스마이로비치',                                                        # NPC
	0,                                                                     # QuestID
	'ConditionType : AtFirst',                                             # Conditions
	'ActionType : SetPosition
		ZoneID : 2021
		X : 31
		Y : 17
		Dir : 1' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	10,                                   # TriggerID
	'NPC',                                # TriggerType
	'스마이로비치',                       # NPC
	0,                                    # QuestID
	'ConditionType : TalkedBy',           # Conditions
	'ActionType : Ask
		ScriptID : 200
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	12,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'스마이로비치',                                                 # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 200
		AnswerID : 2
	',# Conditions
	'
	ActionType : SilverCoating
	'                                # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	13,                                                            # TriggerID
	'NPC',                                                         # TriggerType
	'스마이로비치',                                                # NPC
	0,                                                             # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 200
		AnswerID : 3
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	9,                                                                    # TriggerID
	'NPC',                                                                # TriggerType
	'스마이로비치',                                                       # NPC
	0,                                                                    # QuestID
	'ConditionType : EveryTime
		Turn : 1112',                            # Conditions
	' ActionType : RandomSay
		StartScriptID : 201
		EndScriptID : 205
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	11,                                                             # TriggerID
	'NPC',                                                          # TriggerType
	'스마이로비치',                                                 # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 200
		AnswerID : 1
	',# Conditions
	'ActionType : Repair'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	137,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'스파르탄',                                                     # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 1900
		AnswerID : 3
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	133,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'스파르탄',                                                              # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 724',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 1901
		EndScriptID : 1906
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	136,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'스파르탄',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 1900
		AnswerID : 2
	',# Conditions
	'
	ActionType : Buy
	'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	132,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'스파르탄',                                                                # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2003
		X : 21
		Y : 34
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	134,                                   # TriggerID
	'NPC',                                 # TriggerType
	'스파르탄',                            # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 1900
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	138,                                                     # TriggerID
	'NPC',                                                   # TriggerType
	'스파르탄',                                              # NPC
	0,                                                       # QuestID
	'ConditionType : Idle',                                  # Conditions
	'
	ActionType : RegenShop
		NPCID : 12
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	135,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'스파르탄',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 1900
		AnswerID : 1
	',# Conditions
	'
	ActionType : Sell
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	152,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'스미스',                                                       # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 2100
		AnswerID : 3
	',# Conditions
	'ActionType : TakeDonation
		Amount : 100000
	'                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	148,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'스미스',                                                                # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 948',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 2101
		EndScriptID : 2106
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	153,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'스미스',                                                       # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 2100
		AnswerID : 4
	',# Conditions
	'ActionType : TakeDonation
		Amount : 500000
	'                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	151,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'스미스',                                                       # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 2100
		AnswerID : 2
	',# Conditions
	'ActionType : TakeDonation
		Amount : 50000
	'                  # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	155,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'스미스',                                                       # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 2100
		AnswerID : 6
	',# Conditions
	'ActionType : QuitDialogue'                                     # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	150,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'스미스',                                                       # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 2100
		AnswerID : 1
	',# Conditions
	'ActionType : TakeDonation
		Amount : 10000
	'                  # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	147,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'스미스',                                                                  # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2003
		X : 30
		Y : 52
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	154,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'스미스',                                                       # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 2100
		AnswerID : 5
	',# Conditions
	'ActionType : TakeDonation
		Amount : 1000000
	'                # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	149,                                   # TriggerID
	'NPC',                                 # TriggerType
	'스미스',                              # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 2100
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	109,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'소냐',                                                         # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 1500
		AnswerID : 3
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	108,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'소냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 1500
		AnswerID : 2
	',# Conditions
	'
	ActionType : Buy
	'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	104,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'소냐',                                                                  # NPC
	0,                                                                       # QuestID
	'ConditionType : AtFirst',                                               # Conditions
	'ActionType : SetPosition
		ZoneID : 2002
		X : 31
		Y : 21
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	106,                                   # TriggerID
	'NPC',                                 # TriggerType
	'소냐',                                # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 1500
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	110,                                                     # TriggerID
	'NPC',                                                   # TriggerType
	'소냐',                                                  # NPC
	0,                                                       # QuestID
	'ConditionType : Idle',                                  # Conditions
	'
	ActionType : RegenShop
		NPCID : 99
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	105,                                                                    # TriggerID
	'NPC',                                                                  # TriggerType
	'소냐',                                                                 # NPC
	0,                                                                      # QuestID
	'ConditionType : EveryTime
		Turn : 647',                               # Conditions
	' ActionType : RandomSay
		StartScriptID : 1501
		EndScriptID : 1506
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	107,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'소냐',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 1500
		AnswerID : 1
	',# Conditions
	'
	ActionType : Sell
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	640,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아이만',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7502
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7503
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	645,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아이만',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7503
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7505
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	634,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'아이만',                                                                # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 549',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 7511
		EndScriptID : 7515
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	636,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아이만',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7501
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7502
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	638,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아이만',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7501
		AnswerID : 3
	',# Conditions
	'ActionType : Repair'                                            # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	649,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아이만',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7504
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7506
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	637,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아이만',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7501
		AnswerID : 2
	',# Conditions
	'ActionType : StashOpen'                                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	646,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아이만',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7503
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7506
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	641,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아이만',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7502
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7504
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	643,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아이만',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7502
		AnswerID : 4
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7506
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	648,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아이만',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7504
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7505
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	639,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아이만',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7501
		AnswerID : 4
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	644,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아이만',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7503
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7504
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	635,                                   # TriggerID
	'NPC',                                 # TriggerType
	'아이만',                              # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 7501
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	652,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아이만',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7505
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7506
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	650,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아이만',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7505
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7503
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	647,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아이만',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7504
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7503
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	653,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아이만',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7506
		AnswerID : 3
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	633,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'아이만',                                                                  # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 1007
		X : 23
		Y : 81
		Dir : 3
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	651,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아이만',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7505
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7504
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	642,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아이만',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7502
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7505
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	629,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아그네',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7405
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7404
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	615,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아그네',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7401
		AnswerID : 2
	',# Conditions
	'ActionType : Sell'                                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	613,                                   # TriggerID
	'NPC',                                 # TriggerType
	'아그네',                              # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 7401
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	624,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아그네',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7403
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7406
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	622,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아그네',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7403
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7404
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	619,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아그네',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7402
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7404
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	621,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아그네',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7402
		AnswerID : 4
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7406
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	618,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아그네',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7402
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7403
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	628,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아그네',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7405
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7403
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	616,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아그네',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7401
		AnswerID : 3
	',# Conditions
	'ActionType : Buy'                                               # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	611,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'아그네',                                                                  # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 1007
		X : 94
		Y : 73
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	620,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아그네',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7402
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7405
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	630,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아그네',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7405
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7406
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	631,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아그네',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7406
		AnswerID : 1
	',# Conditions
	'ActionType : QuitDialogue'                                      # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	632,                                                      # TriggerID
	'NPC',                                                    # TriggerType
	'아그네',                                                 # NPC
	0,                                                        # QuestID
	'ConditionType : Idle',                                   # Conditions
	'
	ActionType : RegenShop
		NPCID : 362
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	617,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아그네',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7401
		AnswerID : 4
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7406
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	627,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아그네',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7404
		AnswerID : 3
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7406
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	612,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'아그네',                                                                # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 549',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 7411
		EndScriptID : 7415
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	626,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아그네',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7404
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7405
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	625,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아그네',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7404
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7403
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	623,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아그네',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7403
		AnswerID : 2
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7405
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	614,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'아그네',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 7401
		AnswerID : 1
	',# Conditions
	'
	ActionType : Ask
		ScriptID : 7402
	'                         # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	505,                                                                                                                                                                     # TriggerID
	'NPC',                                                                                                                                                                   # TriggerType
	'야마모토',                                                                                                                                                              # NPC
	0,                                                                                                                                                                       # QuestID
	'ConditionType : AtFirst',                                                                                                                                               # Conditions
	'
	ActionType : SetPosition
		ZoneID : 2102
		X : 32
		Y : 94
		Dir : 1
	ActionType : PrepareShop
		NPCID : 296
		MarketConditionBuy : 25
		MarketConditionSell : 100
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	507,                                   # TriggerID
	'NPC',                                 # TriggerType
	'야마모토',                            # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 5100
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	506,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'야마모토',                                                              # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 546',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 5101
		EndScriptID : 5105
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	508,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'야마모토',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 5100
		AnswerID : 1
	',# Conditions
	'ActionType : Heal'                                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	511,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'야마모토',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 5100
		AnswerID : 4
	',# Conditions
	'ActionType : Repair'                                            # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	512,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'야마모토',                                                     # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 5100
		AnswerID : 5
	',# Conditions
	'ActionType : QuitDialogue'                                     # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	509,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'야마모토',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 5100
		AnswerID : 2
	',# Conditions
	'ActionType : Sell'                                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	510,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'야마모토',                                                      # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 5100
		AnswerID : 3
	',# Conditions
	'ActionType : Buy'                                               # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	494,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'바룬',                                                                  # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 1100',                               # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 4800
		EndScriptID : 4804
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	493,                                                                      # TriggerID
	'NPC',                                                                    # TriggerType
	'바룬',                                                                   # NPC
	0,                                                                        # QuestID
	'ConditionType : AtFirst',                                                # Conditions
	'ActionType : SetPosition
		ZoneID : 1103
		X : 18
		Y : 108
		Dir : 3
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	273,                                                                     # TriggerID
	'NPC',                                                                   # TriggerType
	'발레리',                                                                # NPC
	0,                                                                       # QuestID
	'ConditionType : EveryTime
		Turn : 657',                                # Conditions
	'
	ActionType : RandomSay
		StartScriptID : 3601
		EndScriptID : 3604
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	272,                                                                       # TriggerID
	'NPC',                                                                     # TriggerType
	'발레리',                                                                  # NPC
	0,                                                                         # QuestID
	'ConditionType : AtFirst',                                                 # Conditions
	'
	ActionType : SetPosition
		ZoneID : 1003
		X : 69
		Y : 29
		Dir : 1
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	276,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'발레리',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 3600
		AnswerID : 2
	',# Conditions
	'
	ActionType : Buy
	'                                           # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	274,                                   # TriggerID
	'NPC',                                 # TriggerType
	'발레리',                              # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 3600
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	278,                                                     # TriggerID
	'NPC',                                                   # TriggerType
	'발레리',                                                # NPC
	0,                                                       # QuestID
	'ConditionType : Idle',                                  # Conditions
	'
	ActionType : RegenShop
		NPCID : 94
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	275,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'발레리',                                                        # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 3600
		AnswerID : 1
	',# Conditions
	'
	ActionType : Sell
	'                                          # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	277,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'발레리',                                                       # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 3600
		AnswerID : 3
	',# Conditions
	'
	ActionType : QuitDialogue
	'                                 # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	560,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'나탈리',                                                              # NPC
	0,                                                                     # QuestID
	'ConditionType : AtFirst',                                             # Conditions
	'ActionType : SetPosition
		ZoneID : 2101
		X : 69
		Y : 41
		Dir : 1' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	561,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'나탈리',                                                              # NPC
	0,                                                                     # QuestID
	'ConditionType : EveryTime
		Turn : 1375',                             # Conditions
	'ActionType : RandomSay
		StartScriptID : 6801
		EndScriptID : 6805
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	530,                                   # TriggerID
	'NPC',                                 # TriggerType
	'낸시',                                # NPC
	0,                                     # QuestID
	'ConditionType : TalkedBy',            # Conditions
	'ActionType : Ask
		ScriptID : 5700
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	529,                                                                    # TriggerID
	'NPC',                                                                  # TriggerType
	'낸시',                                                                 # NPC
	0,                                                                      # QuestID
	'ConditionType : EveryTime
		Turn : 1500',                              # Conditions
	'ActionType : RandomSay 
		StartScriptID : 5701
		EndScriptID : 5705
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	534,                                                      # TriggerID
	'NPC',                                                    # TriggerType
	'낸시',                                                   # NPC
	0,                                                        # QuestID
	'ConditionType : Idle',                                   # Conditions
	'
	ActionType : RegenShop
		NPCID : 303
		Period : 300
	' # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	533,                                                            # TriggerID
	'NPC',                                                          # TriggerType
	'낸시',                                                         # NPC
	0,                                                              # QuestID
	'ConditionType : AnsweredBy
		ScriptID : 5700
		AnswerID : 3
	',# Conditions
	'ActionType : QuitDialogue'                                     # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	532,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'낸시',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 5700
		AnswerID : 2
	',# Conditions
	'ActionType : Buy'                                               # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	531,                                                             # TriggerID
	'NPC',                                                           # TriggerType
	'낸시',                                                          # NPC
	0,                                                               # QuestID
	'ConditionType : AnsweredBy 
		ScriptID : 5700
		AnswerID : 1
	',# Conditions
	'ActionType : Sell'                                              # Actions
);


INSERT INTO Triggers(TriggerID,TriggerType,NPC,QuestID,Conditions,Actions)
VALUES (
	528,                                                                   # TriggerID
	'NPC',                                                                 # TriggerType
	'낸시',                                                                # NPC
	0,                                                                     # QuestID
	'ConditionType : AtFirst',                                             # Conditions
	'ActionType : SetPosition
		ZoneID : 2101
		X : 48
		Y : 84
		Dir : 1' # Actions
);
