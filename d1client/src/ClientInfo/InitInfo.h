#ifndef __INITINFO_H__
#define __INITINFO_H__

#include <fstream>
#include <climits>
#include "MString.h"

extern const char*	CSV_NULL_VALUE;
extern const char* CSV_TOKEN;

//--------------------------------------------------------------------------
// Save String To Text File
//--------------------------------------------------------------------------
void SaveStringToCSVFile(std::ofstream& file, const MString& value);

//--------------------------------------------------------------------------
// Save Number To Text File
//--------------------------------------------------------------------------

#undef max

template<typename TYPE>
void SaveNumberToCSVFile(std::ofstream& file, typename TYPE value, typename TYPE nullvalue = std::numeric_limits<TYPE>::max());
//--------------------------------------------------------------------------
// Save Bool To Text File
//--------------------------------------------------------------------------
template<typename TYPE>
void SaveBoolToCSVFile(std::ofstream& file, typename TYPE value);

#if __CONTENTS(__ITEMINFO_TABLEATION_PROJECT)

//--------------------------------------------------------------------------
// Load Text File To String
//--------------------------------------------------------------------------
void LoadCSVFileToString(const std::ifstream& file, MString& value);


//--------------------------------------------------------------------------
// Load Text File To Number
//--------------------------------------------------------------------------

#undef max

template<typename TYPE>
void LoadCSVFileToNumber(std::ifstream& file, TYPE value, TYPE null = std::numeric_limits<TYPE>::max());

//--------------------------------------------------------------------------
// Load Text File To Bool
//--------------------------------------------------------------------------
template<typename TYPE>
void LoadCSVFileToBool(std::ifstream& file, TYPE value);

#endif //__ITEMINFO_TABLEATION_PROJECT

#endif //__INITINFO_H__
