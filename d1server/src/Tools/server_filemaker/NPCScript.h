//////////////////////////////////////////////////////////////////////////////
// Filename    : NPCScript.h
// Written by  : excel96
// Description : 
//////////////////////////////////////////////////////////////////////////////

#ifndef __NPCSCRIPT_H__
#define __NPCSCRIPT_H__

#include "Types.h"

const int MAX_SUBJECT = 20;
const int MAX_CONTENT = 20;

//////////////////////////////////////////////////////////////////////////////
// NPC 스크립트 파일의 구조
// 
// int TotalNumberOfScript; // 총 script의 수
// {
//   int ScriptID;
//   int OwnerIDSize;
//   string OwnerID;
//   int TotalNumberOfSubject;
//   {
//     int SubjectSize;
//     string Subject
//   } // 반복
//   int TotalNumberOfContent
//   {
//     int ContentSize;
//     string Content;
//   } // 반복
// } // 반복
//
//////////////////////////////////////////////////////////////////////////////
void createNPCScriptFile(const string& filename);

#endif
