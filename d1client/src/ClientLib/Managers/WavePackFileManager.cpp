//--------------------------------------------------------------------------
// WavePackFileManager.cpp
//--------------------------------------------------------------------------
#include "Client_PCH.h"
#include "WavePackFileManager.h"
#include <MMSystem.h>
#include "SoundEffects.h"
#include "Profiler.h"

//--------------------------------------------------------------------------
// Global
//--------------------------------------------------------------------------
WavePackFileManager*	g_pWavePackFileManager = NULL;

//--------------------------------------------------------------------------
//
//					WavePackFileInfo
//
//--------------------------------------------------------------------------
bool		
WavePackFileInfo::SaveToFileData(std::ofstream& file)
{
	if (m_Filename.c_str()==NULL)
	{
		return false;
	}

	const int wavefmtSize = sizeof(WAVEFORMATEX);

	// open a wav file
	HMMIO wavefile;
	char filename[256];
	strcpy(filename, m_Filename.c_str());
	wavefile = mmioOpen(filename, 0, MMIO_READ|MMIO_ALLOCBUF);
	if(wavefile == NULL)
	{
		//DirectSoundFailed("Direct Sound mmioOpen Error!");		
		return false;
	}
	
	// find wave data
	MMCKINFO parent;
	memset(&parent, 0, sizeof(MMCKINFO));
	parent.fccType = mmioFOURCC('W','A','V','E');
	mmioDescend(wavefile, &parent, 0, MMIO_FINDRIFF);

	// find fmt data
	MMCKINFO child;
	memset(&child, 0, sizeof(MMCKINFO));
	child.fccType = mmioFOURCC('f','m','t',' ');
	mmioDescend(wavefile, &child, &parent,0);

	// read the format
	WAVEFORMATEX wavefmt;
	mmioRead(wavefile, (char*)&wavefmt, wavefmtSize);
	if(wavefmt.wFormatTag != WAVE_FORMAT_PCM)
	{
		return false;
	}

	// find the wave data chunk
	mmioAscend(wavefile, &child, 0);
	child.ckid = mmioFOURCC('d','a','t','a');
	mmioDescend(wavefile, &child, &parent, MMIO_FINDCHUNK);

	DWORD cksize = child.cksize;

	char* pBuffer = new char [cksize];
	mmioRead(wavefile, (char*)pBuffer, cksize);
	mmioClose(wavefile, 0);

	//--------------------------------------------------------------
	// file에 저장한다.
	//--------------------------------------------------------------
	file.write((const char*)&cksize, 4);
	file.write((const char*)&wavefmt, wavefmtSize);
	file.write((const char*)pBuffer, cksize);

	delete [] pBuffer;
	
	return true;
}

//--------------------------------------------------------------------------
// Load From File Data
//--------------------------------------------------------------------------
GameSound* WavePackFileInfo::LoadFromFileData(std::ifstream& file)
{
    DWORD size = 0;
    WAVEFORMATEX format{};
    if (!file.read(reinterpret_cast<char*>(&size), sizeof(size)) ||
        !file.read(reinterpret_cast<char*>(&format), sizeof(format)) ||
        size == 0 || size > 64 * 1024 * 1024 || format.wFormatTag != WAVE_FORMAT_PCM)
        return nullptr;

    std::vector<char> data(size);
    if (!file.read(data.data(), size))
        return nullptr;

    return g_SoundEffects.LoadPcm(data.data(), data.size(), format.nSamplesPerSec,
        format.wBitsPerSample, format.nChannels);
}

//--------------------------------------------------------------------------
//
//					WavePackFileManager
//
//--------------------------------------------------------------------------
WavePackFileManager::WavePackFileManager()
{
}

WavePackFileManager::~WavePackFileManager()
{
}

//--------------------------------------------------------------------------
// Load From File Data
//--------------------------------------------------------------------------
GameSound*
WavePackFileManager::LoadFromFileData(TYPE_SOUNDID id)
{
	__BEGIN_PROFILE("WavePackFileManager-Load")

	if (m_DataFilename.c_str()==NULL)
	{
		__END_PROFILE("WavePackFileManager-Load")
		return NULL;
	}

	WavePackFileInfo* pInfo = GetInfo(id);

	if (pInfo!=NULL)
	{
		std::ifstream file(m_DataFilename.c_str(), std::ios::binary);
		file.seekg( pInfo->GetFilePosition() );
		
		GameSound* pBuffer = pInfo->LoadFromFileData(file);

		file.close();

		__END_PROFILE("WavePackFileManager-Load")

		return pBuffer;
	}

	__END_PROFILE("WavePackFileManager-Load")
	return NULL;
}
