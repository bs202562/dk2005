// Image.h : header file
//

#ifndef __IMAGE_H__
#define __IMAGE_H__

// DIB constants
#define PALVERSION   0x300

// DIB Macros
#define IS_WIN30_DIB(lpbi) ((*(LPDWORD)(lpbi)) == sizeof(BITMAPINFOHEADER))
#define RECTWIDTH(lpRect)  ((lpRect)->right - (lpRect)->left)
#define RECTHEIGHT(lpRect) ((lpRect)->bottom - (lpRect)->top)
#define WIDTHBYTES(bits)   (((bits) + 31) / 32 * 4)

/******************************************************
						전역 함수
******************************************************/
LPSTR WINAPI FindDIBBits(LPSTR lpbi);
DWORD WINAPI DIBWidth(LPSTR lpDIB);
DWORD WINAPI DIBHeight(LPSTR lpDIB);
WORD WINAPI PaletteSize(LPSTR lpbi);
WORD WINAPI DIBNumColors(LPSTR lpbi);
/////////////////////////////////////////////////////////////////////////////

class CImage
{
/******************************************************
						멤버 변수
******************************************************/
protected:
	char *m_hImage;		//image handle
	CSize m_Size;		//image size
	CPalette * m_pPal;	//image palette


/******************************************************
						멤버 함수
******************************************************/
public:
	// 생성자, 초기화 함수
	CImage();
  	bool InitDIB(bool bCreatePalette = TRUE);
	bool Create(int width, int height, unsigned short depth, CPalette *pal = NULL, char *data = NULL, bool flip = false);
	bool CreateDIBPalette();

	// 소멸자, 정리 함수
	virtual ~CImage() { Free(); }
	void Free();


	// 이미지 정보를 얻는 함수
	int GetBitCount();
	bool IsDataNull()		{return (m_hImage == NULL);}
	CSize GetSize()			{return m_Size;}	
	int GetHeight()			{return m_Size.cy;}
	int GetWidth()			{return m_Size.cx;}
	int GetRealWidth()		{return WIDTHBYTES((GetWidth()*GetBitCount()));}
	CPalette *GetPalette()	{return m_pPal;}
	LPSTR Lock();

	// 그리기
//	bool Draw(HDC hDC, LPRECT lpDIBRect=NULL, LPRECT lpDCRect=NULL, LPSTR lpDIBBits=NULL);
	bool Draw(HDC hDC, LPRECT lpDIBRect=NULL, LPRECT lpDCRect=NULL, LPSTR lpDIBBits=NULL);

	// 파일 읽어오기, 저장하기
	bool Load(LPCTSTR lpszFileName);

protected:
	// 실제 파일 읽어오기
	bool LoadBMP(LPCTSTR lpszFileName);
//	bool LoadTGA(LPCTSTR lpszFileName);
//	bool LoadJPG(LPCTSTR lpszFileName);

};

#endif