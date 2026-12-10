#include "client_PCH.h"
#include "SkinManager.h"
#include "RarFile.h"
#include "vs_ui_filepath.h"


#include <fstream>
#include <map>
#include <string>

SkinManager *g_pSkinManager = NULL;

InterfaceInformation::InterfaceInformation()
{
	m_ID = 0;
	m_PointList.clear();
	m_RectList.clear();
}

InterfaceInformation::~InterfaceInformation()
{
}

bool		InterfaceInformation::LoadFromLinePointList( const char *szLine )
{
	POINT pt;

	if (sscanf(szLine, "%ld %ld", &pt.x, &pt.y) != 2)
		return false;
	
	m_PointList.push_back( pt );
	return true;
}

bool		InterfaceInformation::LoadFromLineRectList( const char *szLine )
{
	RECT rect;
	
	if (sscanf(szLine, "%ld %ld %ld %ld", &rect.left, &rect.top, &rect.right, &rect.bottom) != 4)
		return false;

	m_RectList.push_back( rect );
	return true;
}

SkinManager::SkinManager()
{
	Init( INTERFACE_MAX );
}

SkinManager::~SkinManager()
{
}

bool SkinManager::LoadInformation(const char* filename)
{
    std::ifstream looseFile;
#ifdef DK2005_LEGACY_TITLE
    looseFile.open(std::string("Data\\Info\\") + filename);
#endif

    CRarFile archive;
    if (!looseFile.is_open())
    {
        archive.SetRAR(RPK_INFO, RPK_PASSWORD);
        if (!archive.Open(filename) || !archive.IsSet())
            return false;
    }

    Init(INTERFACE_MAX);
    const std::map<std::string, int> sections = {
        { "INFO", INFO }, { "GAME_MENU", GAME_MENU }, { "OPTION", OPTION },
        { "TITLE", TITLE }, { "NEW_CHAR", NEW_CHAR },
#if __CONTENTS(__TITLE_UI_RENWEAL)
        { "LOGIN_1024_768", LOGIN_1024_768 }, { "LOGIN_800_600", LOGIN_800_600 },
#endif
    };
    InterfaceInformation* section = nullptr;
    bool rectangleList = false;
    char line[256];
    while (looseFile.is_open() ? static_cast<bool>(looseFile.getline(line, sizeof(line)))
                              : archive.GetString(line, sizeof(line)))
    {
        if (line[0] == '\0' || line[0] == ';')
            continue;
        if (line[0] == '*')
        {
            section = nullptr;
            char name[40], type[40];
            if (sscanf(line + 1, "%39s %39s", name, type) == 2)
            {
                const auto found = sections.find(name);
                rectangleList = strcmp(type, "RECT_LIST") == 0;
                if (found != sections.end() && (rectangleList || strcmp(type, "POINT_LIST") == 0))
                    section = &m_pTypeInfo[found->second];
            }
        }
        else if (section != nullptr)
        {
            if (rectangleList)
                section->LoadFromLineRectList(line);
            else
                section->LoadFromLinePointList(line);
        }
    }
    return true;
}
