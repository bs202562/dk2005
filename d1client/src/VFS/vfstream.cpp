//////////////////////////////////////////////////////////////////////////////
/// @file vfstream.cpp
/// @author chyaya
/// @date 2007.06.26
//////////////////////////////////////////////////////////////////////////////

#include "VFS_Precompile.h"
#include "VFS_Macro.h"

#include "vfstream.h"

#include "NormalFileIO.h"
#include "VirtualFileIO.h"

#ifdef _DEBUG
#define PACKAGEFILE_INLINE
#include "vfstream.inl"
#endif

VFSYSTEM iovfs_base::s_VFSystem;


void iovfs_base::open(LPCTSTR szName, int nMode)
{
	if(!szName) return;

	BOOL bVirtualFile = nMode & iovs_ex::virtualfile;
	
	if(!bVirtualFile && nMode & std::ios_base::in)
		bVirtualFile = access(szName, 0);

	if(bVirtualFile)
	{	
		// VF는 대소문자를 가리기 때문에 Unique한 Path로 만들어준다.
		char szUniquePath[MAX_PATH];
		strcpy(szUniquePath, szName);
		make_unique_path(szUniquePath);

		m_pFileIO = new VirtualFileIO(&s_VFSystem);
		m_pFileIO->open(szUniquePath, nMode);
	}
	else
	{
		// 일반 파일은 확장 옵션을 사용할 수 없다.
		nMode &= 0x0FFFFFFF;

		m_pFileIO = new NormalFileIO;
		m_pFileIO->open(szName, nMode);
	}

	if(!m_pFileIO->is_open())
		close();
}


void iovfs_base::close()
{
	if(m_pFileIO) m_pFileIO->close();
	Destory();
}


void iovfs_base::start_vfs(LPCTSTR filename, int flags)
{
	s_VFSystem.Start(filename, flags);
}


void iovfs_base::end_vfs()
{
	s_VFSystem.End();
}


bool iovfs_base::is_virtualfile() const
{
	return dynamic_cast<VirtualFileIO*>(m_pFileIO) != NULL;
}
