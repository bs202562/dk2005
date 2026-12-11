#pragma once

namespace
{
constexpr int TitleHotkeyX = 46;
constexpr int TitleHotkeyY = 80;
constexpr int TitleHotkeyRowHeight = 15;
constexpr int TitleHotkeyRows = 7;
constexpr int TitleHotkeyHeader = 20;
constexpr int TitleForceFeedbackY = 214;

const char* OptionKeyName(BYTE key)
{
	if (gC_ci->IsChinese())
	{
		switch (key)
		{
		case ACCEL_SKILL: return "\274\274\304\334\300\270";
		case ACCEL_INVENTORY: return "\261\263\260\374";
		case ACCEL_GEAR: return "\327\260\261\270";
		case ACCEL_CHARINFO: return "\275\307\311\253\320\305\317\242";
		case ACCEL_SKILLINFO: return "\274\274\304\334\320\305\317\242";
		case ACCEL_GRADE1INFO: return "\275\327\274\266\274\274\304\334";
		case ACCEL_WORLDMAP: return "\312\300\275\347\265\330\315\274";
		case ACCEL_PARTY: return "\327\351\266\323";
		case ACCEL_HELP: return "\260\357\326\372";
		case ACCEL_QUICKITEM_SLOT: return "\277\354\275\335\265\300\276\337\300\270";
		case ACCEL_EXTEND_CHAT: return "\325\271\277\252\301\304\314\354";
		case ACCEL_CHAT: return "\301\304\314\354\317\362\311\317\271\366\266\257";
		case ACCEL_CHAT_DN: return "\301\304\314\354\317\362\317\302\271\366\266\257";
		case ACCEL_NORMALCHAT: return "\306\325\315\250\301\304\314\354";
		case ACCEL_ZONECHAT: return "\307\370\323\362\301\304\314\354";
		case ACCEL_WHISPER: return "\303\334\323\357";
		case ACCEL_PARTYCHAT: return "\266\323\316\351\301\304\314\354";
		case ACCEL_GUILD: return "\271\253\273\341";
		case ACCEL_UNION: return "\301\252\303\313";
		case ACCEL_QUEST: return "\310\316\316\361";
		case ACCEL_MAILBOX: return "\323\312\317\344";
		case ACCEL_PETINFO: return "\263\350\316\357\320\305\317\242";
		case ACCEL_SUMMON_PET: return "\325\331\273\275\263\350\316\357";
		case ACCEL_TRIBE_PRIOR: return "\311\317\322\273\270\366\304\277\261\352";
		case ACCEL_TRIBE_NEXT: return "\317\302\322\273\270\366\304\277\261\352";
		case ACCEL_COER_ATTACK: return "\307\277\326\306\271\245\273\367";
		case ACCEL_SYSRQ: return "\275\330\315\274";
		case ACCEL_MINIMAP: return "\320\241\265\330\315\274";
#if __CONTENTS(__GEAR_SWAP_CHANGE)
		case ACCEL_GEAR_CHANGE: return "\307\320\273\273\327\260\261\270";
		case ACCEL_GEAR_CHANGE_SHOW: return "\327\260\261\270\307\320\273\273\300\270";
#endif
		}
	}
	return g_pKeyAccelerator->GetName(key);
}

void DrawOptionCaption(int left, int top, int width, int height, const char* text, WORD background)
{
	RECT inside = {left + 2, top + 2, left + width - 2, top + height - 2};
	gpC_base->m_p_DDSurface_back->FillRect(&inside, background);
	auto& font = gpC_base->m_chatting_pi;
	g_FL2_GetDC();
	g_PrintColorStr(left + (width - g_GetStringWidth(text, font.hfont)) / 2,
		top + (height - g_GetStringHeight(text, font.hfont)) / 2, text, font, RGB_WHITE);
	g_FL2_ReleaseDC();
}

}
