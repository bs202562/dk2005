//////////////////////////////////////////////////////////////////////////////
// Filename    : NPCShopTemplate.h
// Written by  : excel96
// Description : 
//////////////////////////////////////////////////////////////////////////////

#ifndef __NPCSHOPTEMPLATE_H__
#define __NPCSHOPTEMPLATE_H__

#include "Types.h"

//////////////////////////////////////////////////////////////////////////////
// NPC 파일의 구조
// 
// int numberOfNPC; // 총 상점 NPC의 수
// {
//     int currentNPCID;
//     int numberOfShopTemplate
//     {
//         int eachShopTemplateID
//     } // 반복
//     int DescriptionLength;
//     string Description;
// } // 반복
//
//
// SHOPTEMPLATE 파일의 구조
// DWORD numberOfShopTemplate; // 총 샵 템플릿의 갯수
// {
//     uint ID;
//     BYTE rackType;
//     int  itemClass;
//     WORD minItemType;
//     WORD maxItemType;
//     BYTE minOptionLevel;
//     BYTE maxOptionLevel;
// } // 반복
//////////////////////////////////////////////////////////////////////////////

void createNPCShopTemplateFile(string npc_filename, string shop_filename);

#endif

