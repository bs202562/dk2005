#ifndef __BGMMANAGER_H__
#define	__BGMMANAGER_H__

#include <windows.h>
#include "TSingleton.h"


//----------------------------------------------------------------------
// BGMManager
//----------------------------------------------------------------------
class BGMManager : public TSingleton<BGMManager>
{
public:
	BGMManager();
	~BGMManager();

	bool	Init();
	bool	Destory();

	bool	IsInit()	{ return m_bInit;	}

	bool	PlayMusic(LPCTSTR fileName);
	bool	StopMusic();

	void	SetVolume(int volume);
	int		GetVolume();


private:
	bool m_bInit = false;
};


#endif


