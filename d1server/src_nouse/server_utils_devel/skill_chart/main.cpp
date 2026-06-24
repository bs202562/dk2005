//////////////////////////////////////////////////////////////////////////////
// Filename    : main.cpp
// Written by  : excel96
// Description : 
//////////////////////////////////////////////////////////////////////////////

#include "DB.h"
#include "Utility.h"
#include <stdlib.h>
#include <fstream>

enum SkillTypes
{
	SKILL_ATTACK_MELEE,                       // 0
	SKILL_ATTACK_ARMS,                        // 1
	/*
	SKILL_SELF,                               // 2
	SKILL_TILE,                               // 3
	SKILL_OBJECT,                             // 4

	SKILL_DOUBLE_IMPACT,                      // 5
	SKILL_TRIPLE_SLASHER,                     // 6
	SKILL_RAINBOW_SLASHER,                    // 7
	SKILL_THUNDER_SPARK,                      // 8
	SKILL_DANCING_SWORD,                      // 9
	SKILL_CROSS_COUNTER,                      // 10
	SKILL_FLASH_SLIDING,                      // 11
	SKILL_LIGHTNING_HAND,                     // 12
	SKILL_SNAKE_COMBO,                        // 13
	SKILL_SWORD_WAVE,                         // 14
	SKILL_DRAGON_RISING,                      // 15
	SKILL_FIVE_STORM_CRASH,                   // 16
	SKILL_HEAVENS_SWORD,                      // 17

	*/
	SKILL_SINGLE_BLOW,                        // 18
	/*
	SKILL_SPIRAL_SLAY,                        // 19
	SKILL_TRIPLE_BREAK,                       // 20
	SKILL_WILD_SMASH,                         // 21
	SKILL_GHOST_BLADE,                        // 22
	SKILL_POTENTIAL_EXPLOSION,                // 23
	SKILL_SHADOW_WALK,                        // 24
	SKILL_CHARGING_POWER,                     // 25
	SKILL_HURRICANE_COMBO,                    // 26
	SKILL_TORNADO_SEVER,                      // 27
	SKILL_ARMAGEDDON_SLASHER,                 // 28
	SKILL_SOUL_SHOCK,                         // 29
	SKILL_SAINT_BLADE,                        // 30
	SKILL_FAST_RELOAD,                        // 31
	SKILL_QUICK_FIRE,                         // 32
	SKILL_SMG_MASTERY,                        // 33
	SKILL_MULTI_SHOT,                         // 34
	SKILL_HEAD_SHOT,                          // 35
	SKILL_AR_MASTERY,                         // 36
	SKILL_PIERCING,                           // 37
	SKILL_SNIPING,                            // 38
	SKILL_SG_MASTERY,                         // 39
	SKILL_DETECT_MINE,                        // 40
	SKILL_MAKE_BOMB,                          // 41
	SKILL_SR_MASTERY,                         // 42
	SKILL_DISARM_MINE,                        // 43
	SKILL_INSTALL_MINE,                       // 44
	SKILL_MAKE_MINE,                          // 45

	SKILL_CREATE_HOLY_WATER,                  // 46
	SKILL_LIGHT,                              // 47
	SKILL_DETECT_HIDDEN,                      // 48
	SKILL_AURA_BALL,                          // 49
	SKILL_BLESS,                              // 50
	SKILL_CONTINUAL_LIGHT,                    // 51
	SKILL_FLARE,                              // 52
	SKILL_PURIFY,                             // 53
	SKILL_AURA_RING,                          // 54
	SKILL_STRIKING,                           // 55
	SKILL_DETECT_INVISIBILITY,                // 56
	SKILL_IDENTIFY,                           // 57
	SKILL_AURA_SHIELD,                        // 58
	SKILL_ENCHANT,                            // 59
	SKILL_VISIBLE,                            // 60
	SKILL_CHAIN_AURA,                         // 61
	SKILL_SAINT_AURA,                         // 62
	SKILL_CURE_LIGHT_WOUNDS,                  // 63
	SKILL_CURE_POISON,                        // 64
	SKILL_PROTECTION_FROM_POISON,             // 65
	SKILL_CAUSE_LIGHT_WOUNDS,                 // 66
	SKILL_CURE_SERIOUS_WOUNDS,                // 67
	SKILL_REMOVE_CURSE,                       // 68
	SKILL_PROTECTION_FROM_CURSE,              // 69
	SKILL_CAUSE_SERIOUS_WOUNDS,               // 70
	SKILL_CURE_CRITICAL_WOUNDS,               // 71
	SKILL_PROTECTION_FROM_ACID,               // 72
	SKILL_SACRIFICE,                          // 73
	SKILL_CAUSE_CRITICAL_WOUNDS,              // 74
	SKILL_CURE_ALL,                           // 75
	SKILL_REGENERATION,                       // 76
	SKILL_MASS_CURE,                          // 77
	SKILL_MASS_HEAL,                          // 78
	*/

	SKILL_BLOOD_DRAIN,                        // 79

	SKILL_POISONOUS_HANDS,                    // 80
	SKILL_GREEN_POISON,                       // 81
	SKILL_YELLOW_POISON,                      // 82
	SKILL_DARKBLUE_POISON,                    // 83
	SKILL_GREEN_STALKER,                      // 84

	SKILL_ACID_TOUCH,                         // 85
	SKILL_ACID_BOLT,                          // 86
	SKILL_ACID_BALL,                          // 87
	SKILL_ACID_SWAMP,                         // 88

	SKILL_PARALYZE,                           // 89
	SKILL_DOOM,                               // 90
	SKILL_HALLUCINATION,                      // 91
	SKILL_DEATH,                              // 92

	SKILL_BLOODY_NAIL,                        // 93
	SKILL_BLOODY_KNIFE,                       // 94
	SKILL_BLOODY_BALL,                        // 95
	SKILL_BLOODY_WALL,                        // 96
	SKILL_BLOODY_SPEAR,                       // 97

	SKILL_HIDE,                               // 98
	SKILL_DARKNESS,                           // 99
	SKILL_INVISIBILITY,                       // 100
	SKILL_TRANSFORM_TO_WOLF,                  // 101
	SKILL_TRANSFORM_TO_BAT,                   // 102
	SKILL_SUMMON_WOLF,                        // 103
	SKILL_SUMMON_CASKET,                      // 104
	SKILL_RAISING_DEAD,                       // 105
	SKILL_SUMMON_SERVANT,                     // 106

	/*
	SKILL_UN_BURROW,                          // 107
	SKILL_UN_TRANSFORM,                       // 108
	SKILL_UN_INVISIBILITY,                    // 109
	SKILL_THROW_HOLY_WATER,                   // 110

	SKILL_EAT_CORPSE,                         // 111
	SKILL_HOWL,                               // 112

	SKILL_RESTORE,                            // 113

	SKILL_BLOODY_MARKER,                      // 114
	SKILL_BLOODY_TUNNEL,                      // 115

	SKILL_SEDUCTION,                          // 116

	SKILL_WIND_DIVIDER,                       // 117
	SKILL_EARTHQUAKE,                         // 118

	SKILL_RESURRECT,                          // 119
	SKILL_PRAYER,                             // 120
	SKILL_MEDITATION,                         // 121

	SKILL_THUNDER_BOLT,                       // 122
	SKILL_EXPANSION,                          // 123
	SKILL_MIRACLE_SHIELD,                     // 124
	SKILL_THUNDER_FLASH,                      // 125
	SKILL_MASSACRE,                           // 126
	SKILL_INVINCIBLE,                         // 127

	SKILL_BERSERKER,                          // 128
	SKILL_MOONLIGHT_SEVER,                    // 129
	SKILL_SHADOW_DANCING,                     // 130
	SKILL_TYPHOON,                            // 131
	SKILL_PSYCHOKINESIS,                      // 132
	SKILL_EXTERMINATION,                      // 133

	SKILL_MIND_CONTROL,                       // 134
	SKILL_REVOLVING,                          // 135
	SKILL_FATALITY,                           // 136
	SKILL_BLITZ,                              // 137

	SKILL_ACTIVATION,                         // 138
	SKILL_PEACE,                              // 139
	SKILL_ENERGY_DROP,                        // 140
	SKILL_EXORCISM,                           // 141
	SKILL_SANCTUARY,                          // 142
	SKILL_REFLECTION,                         // 143
	SKILL_ARMAGEDDON,                         // 144
	*/

	SKILL_POISON_STRIKE,                      // 145
	SKILL_POISON_STORM,                       // 146
	SKILL_ACID_STRIKE,                        // 147
	SKILL_ACID_STORM,                         // 148
	SKILL_BLOODY_STRIKE,                      // 149
	SKILL_BLOODY_STORM,                       // 150

	SKILL_MAX
};

const string SkillTypes2String[] =
{
	"SKILL_ATTACK_MELEE",                       // 0
	"SKILL_ATTACK_ARMS",                        // 1
	/*
	"SKILL_SELF",                               // 2
	"SKILL_TILE",                               // 3
	"SKILL_OBJECT",                             // 4

	"SKILL_DOUBLE_IMPACT",                      // 5
	"SKILL_TRIPLE_SLASHER",                     // 6
	"SKILL_RAINBOW_SLASHER",                    // 7
	"SKILL_THUNDER_SPARK",                      // 8
	"SKILL_DANCING_SWORD",                      // 9
	"SKILL_CROSS_COUNTER",                      // 10
	"SKILL_FLASH_SLIDING",                      // 11
	"SKILL_LIGHTNING_HAND",                     // 12
	"SKILL_SNAKE_COMBO",                        // 13
	"SKILL_SWORD_WAVE",                         // 14
	"SKILL_DRAGON_RISING",                      // 15
	"SKILL_FIVE_STORM_CRASH",                   // 16
	"SKILL_HEAVENS_SWORD",                      // 17

	*/
	"SKILL_SINGLE_BLOW",                        // 18
	/*
	"SKILL_SPIRAL_SLAY",                        // 19
	"SKILL_TRIPLE_BREAK",                       // 20
	"SKILL_WILD_SMASH",                         // 21
	"SKILL_GHOST_BLADE",                        // 22
	"SKILL_POTENTIAL_EXPLOSION",                // 23
	"SKILL_SHADOW_WALK",                        // 24
	"SKILL_CHARGING_POWER",                     // 25
	"SKILL_HURRICANE_COMBO",                    // 26
	"SKILL_TORNADO_SEVER",                      // 27
	"SKILL_ARMAGEDDON_SLASHER",                 // 28
	"SKILL_SOUL_SHOCK",                         // 29
	"SKILL_SAINT_BLADE",                        // 30
	"SKILL_FAST_RELOAD",                        // 31
	"SKILL_QUICK_FIRE",                         // 32
	"SKILL_SMG_MASTERY",                        // 33
	"SKILL_MULTI_SHOT",                         // 34
	"SKILL_HEAD_SHOT",                          // 35
	"SKILL_AR_MASTERY",                         // 36
	"SKILL_PIERCING",                           // 37
	"SKILL_SNIPING",                            // 38
	"SKILL_SG_MASTERY",                         // 39
	"SKILL_DETECT_MINE",                        // 40
	"SKILL_MAKE_BOMB",                          // 41
	"SKILL_SR_MASTERY",                         // 42
	"SKILL_DISARM_MINE",                        // 43
	"SKILL_INSTALL_MINE",                       // 44
	"SKILL_MAKE_MINE",                          // 45

	"SKILL_CREATE_HOLY_WATER",                  // 46
	"SKILL_LIGHT",                              // 47
	"SKILL_DETECT_HIDDEN",                      // 48
	"SKILL_AURA_BALL",                          // 49
	"SKILL_BLESS",                              // 50
	"SKILL_CONTINUAL_LIGHT",                    // 51
	"SKILL_FLARE",                              // 52
	"SKILL_PURIFY",                             // 53
	"SKILL_AURA_RING",                          // 54
	"SKILL_STRIKING",                           // 55
	"SKILL_DETECT_INVISIBILITY",                // 56
	"SKILL_IDENTIFY",                           // 57
	"SKILL_AURA_SHIELD",                        // 58
	"SKILL_ENCHANT",                            // 59
	"SKILL_VISIBLE",                            // 60
	"SKILL_CHAIN_AURA",                         // 61
	"SKILL_SAINT_AURA",                         // 62
	"SKILL_CURE_LIGHT_WOUNDS",                  // 63
	"SKILL_CURE_POISON",                        // 64
	"SKILL_PROTECTION_FROM_POISON",             // 65
	"SKILL_CAUSE_LIGHT_WOUNDS",                 // 66
	"SKILL_CURE_SERIOUS_WOUNDS",                // 67
	"SKILL_REMOVE_CURSE",                       // 68
	"SKILL_PROTECTION_FROM_CURSE",              // 69
	"SKILL_CAUSE_SERIOUS_WOUNDS",               // 70
	"SKILL_CURE_CRITICAL_WOUNDS",               // 71
	"SKILL_PROTECTION_FROM_ACID",               // 72
	"SKILL_SACRIFICE",                          // 73
	"SKILL_CAUSE_CRITICAL_WOUNDS",              // 74
	"SKILL_CURE_ALL",                           // 75
	"SKILL_REGENERATION",                       // 76
	"SKILL_MASS_CURE",                          // 77
	"SKILL_MASS_HEAL",                          // 78
	*/

	"SKILL_BLOOD_DRAIN",                        // 79

	"SKILL_POISONOUS_HANDS",                    // 80
	"SKILL_GREEN_POISON",                       // 81
	"SKILL_YELLOW_POISON",                      // 82
	"SKILL_DARKBLUE_POISON",                    // 83
	"SKILL_GREEN_STALKER",                      // 84

	"SKILL_ACID_TOUCH",                         // 85
	"SKILL_ACID_BOLT",                          // 86
	"SKILL_ACID_BALL",                          // 87
	"SKILL_ACID_SWAMP",                         // 88

	"SKILL_PARALYZE",                           // 89
	"SKILL_DOOM",                               // 90
	"SKILL_HALLUCINATION",                      // 91
	"SKILL_DEATH",                              // 92

	"SKILL_BLOODY_NAIL",                        // 93
	"SKILL_BLOODY_KNIFE",                       // 94
	"SKILL_BLOODY_BALL",                        // 95
	"SKILL_BLOODY_WALL",                        // 96
	"SKILL_BLOODY_SPEAR",                       // 97

	"SKILL_HIDE",                               // 98
	"SKILL_DARKNESS",                           // 99
	"SKILL_INVISIBILITY",                       // 100
	"SKILL_TRANSFORM_TO_WOLF",                  // 101
	"SKILL_TRANSFORM_TO_BAT",                   // 102
	"SKILL_SUMMON_WOLF",                        // 103
	"SKILL_SUMMON_CASKET",                      // 104
	"SKILL_RAISING_DEAD",                       // 105
	"SKILL_SUMMON_SERVANT",                     // 106

	/*
	"SKILL_UN_BURROW",                          // 107
	"SKILL_UN_TRANSFORM",                       // 108
	"SKILL_UN_INVISIBILITY",                    // 109
	"SKILL_THROW_HOLY_WATER",                   // 110

	"SKILL_EAT_CORPSE",                         // 111
	"SKILL_HOWL",                               // 112

	"SKILL_RESTORE",                            // 113

	"SKILL_BLOODY_MARKER",                      // 114
	"SKILL_BLOODY_TUNNEL",                      // 115

	"SKILL_SEDUCTION",                          // 116
	"SKILL_WIND_DIVIDER",                       // 117
	"SKILL_EARTHQUAKE",                         // 118
	
	"SKILL_RESURRECT",                          // 119
	"SKILL_PRAYER",                             // 120
	"SKILL_MEDITATION",                         // 121

	"SKILL_THUNDER_BOLT",                       // 122
	"SKILL_EXPANSION",                          // 123
	"SKILL_MIRACLE_SHIELD",                     // 124
	"SKILL_THUNDER_FLASH",                      // 125
	"SKILL_MASSACRE",                           // 126
	"SKILL_INVINCIBLE",                         // 127

	"SKILL_BERSERKER",                          // 128
	"SKILL_MOONLIGHT_SEVER",                    // 129
	"SKILL_SHADOW_DANCING",                     // 130
	"SKILL_TYPHOON",                            // 131
	"SKILL_PSYCHOKINESIS",                      // 132
	"SKILL_EXTERMINATION",                      // 133

	"SKILL_MIND_CONTROL",                       // 134
	"SKILL_REVOLVING",                          // 135
	"SKILL_FATALITY",                           // 136
	"SKILL_BLITZ",                              // 137

	"SKILL_ACTIVATION",                         // 138
	"SKILL_PEACE",                              // 139
	"SKILL_ENERGY_DROP",                        // 140
	"SKILL_EXORCISM",                           // 141
	"SKILL_SANCTUARY",                          // 142
	"SKILL_REFLECTION",                         // 143
	"SKILL_ARMAGEDDON",                         // 144
	*/

	"SKILL_POISON_STRIKE",                      // 145
	"SKILL_POISON_STORM",                       // 146
	"SKILL_ACID_STRIKE",                        // 147
	"SKILL_ACID_STORM",                         // 148
	"SKILL_BLOODY_STRIKE",                      // 149
	"SKILL_BLOODY_STORM",                       // 150

	"SKILL_MAX"
};

int main()
{
	ifstream input("Directive.txt", ios::in);
	ofstream output("Output.txt", ios::out | ios::trunc);

	output << "||Name||";

	for (int i=0; i<SKILL_MAX; i++)
	{
		if (i == SKILL_MAX-1)
		{
			output << "[[HTML(<font size=-1>)]]" << SkillTypes2String[i] << "[[HTML(</font>)]]||" << endl;
		}
		else
		{
			output << "[[HTML(<font size=-1>)]]" << SkillTypes2String[i] << "[[HTML(</font>)]]||";
		}
	}

	bool bUseSkill[SKILL_MAX] = { false, };
	string MonsterName = "";

	while (!input.eof())
	{
		char buf[1024] = { 0, };
		memset(buf, 0, 1024);

		input.getline(buf, 1024);

		string text = trim(string(buf));

		if (text.size() == 0) continue;
		if (text[0] == '=')
		{
			output << "||" << MonsterName << "||";

			for (int i=0; i<SKILL_MAX; i++)
			{
				if (bUseSkill[i])
				{
					output << " O " << "||";
				}
				else
				{
					output << "   " << "||";
				}

				bUseSkill[i] = false;
			}

			output << endl;

			continue;
		}

		uint name_pos = text.find("Name", 0);
		uint colon_pos = text.find(':', 0);
		if (name_pos != string::npos)
		{
			MonsterName = text.substr(colon_pos + 1, text.size() - colon_pos);
		}
		else
		{
			for (int i=0; i<SKILL_MAX; i++)
			{
				if (SkillTypes2String[i] == text)
				{
					bUseSkill[i] = true;
				}
			}
		}
	}

	return 0;
}
