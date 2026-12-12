//-----------------------------------------------------------------------------
// CSoundPartManager.h
//-----------------------------------------------------------------------------

#ifndef	__CSOUNDPARTMANAGER_H__
#define __CSOUNDPARTMANAGER_H__


#include "CPartManager.h"
#include "SoundEffects.h"

class CSoundPartManager : public CPartManager<WORD, BYTE, GameSound*> {
	public :
		CSoundPartManager()		{}
		~CSoundPartManager()	{ Release(); }

		void			Release();

		void			Stop();

	protected :

};

#endif
