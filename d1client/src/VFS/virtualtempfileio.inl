//////////////////////////////////////////////////////////////////////
//
// Filename    : FileIO.inl
// Written By  : chyaya@darkeden.com
// Description : Inline Of *FileIO Class
//
//////////////////////////////////////////////////////////////////////

#include <Assert.h>

VT_FILEIO_INLINE VirtualTempFileIO::~VirtualTempFileIO()
{
	close();
}

VT_FILEIO_INLINE bool VirtualTempFileIO::is_open() const
{
	return m_bOpen;
}

VT_FILEIO_INLINE void VirtualTempFileIO::read(char* buf, int len)
{
	//Assert(FALSE);
}

VT_FILEIO_INLINE int VirtualTempFileIO::gcount() const
{
	//Assert(FALSE);
	return 0;
}

VT_FILEIO_INLINE void VirtualTempFileIO::seekg(long off, int dir)
{
	//Assert(FALSE);
}

VT_FILEIO_INLINE int VirtualTempFileIO::tellg()
{
	//Assert(FALSE);
	return 0;
}

VT_FILEIO_INLINE void VirtualTempFileIO::write(const char* src, int len)
{
	//Assert(FALSE);
}

VT_FILEIO_INLINE void VirtualTempFileIO::seekp(long off, int dir)
{
	//Assert(FALSE);
}

VT_FILEIO_INLINE int VirtualTempFileIO::tellp()
{
	//Assert(FALSE);
	return 0;
}

VT_FILEIO_INLINE bool VirtualTempFileIO::eof() const
{
	//Assert(FALSE);
	return true;
}

VT_FILEIO_INLINE void VirtualTempFileIO::get(char& ch)
{

}

VT_FILEIO_INLINE int VirtualTempFileIO::getline(char* psch, int nCount, char delim)
{
	//Assert(FALSE);
	return 0;
}
