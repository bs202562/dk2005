// Image.cpp : implementation file
//

#include "stdafx.h"
#include "Image.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/******************************************************
				积己磊, 檬扁拳 窃荐
******************************************************/

CImage::CImage()
{
	m_Size		 = CSize(1,1);
	m_hImage	 = NULL;
	m_pPal		 = NULL;
}


bool CImage::InitDIB(bool bCreatePalette)
{
	// 捞固瘤狼 啊肺, 技肺 农扁 汲沥
	char *pDIB = (char *)m_hImage;
	m_Size = CSize((int) ::DIBWidth(pDIB), (int) ::DIBHeight(pDIB));

	if(bCreatePalette)
	{
		if(m_pPal != NULL) delete m_pPal;
		// 迫饭飘 积己
		m_pPal = new CPalette;
		if (CreateDIBPalette() == NULL)
		{
			// 迫饭飘甫 啊瘤瘤 臼绰 版快
			delete m_pPal;
			m_pPal = NULL;
			return FALSE;
		}
	}
	return TRUE;
}

bool CImage::Create(int width, int height, unsigned short depth, CPalette *pal, char *data, bool flip)
{
    LPBITMAPINFOHEADER lpbi ;
	BYTE		*lpPal;
    DWORD       dwSizeImage;
    int         i;

    dwSizeImage = height*(DWORD)((width*depth/8+3)&~3);

	if(depth != 8)
		m_hImage = (char *)malloc(sizeof(BITMAPINFOHEADER)+dwSizeImage);
    else
		m_hImage = (char *)malloc(sizeof(BITMAPINFOHEADER)+dwSizeImage + 1024);

    if (m_hImage == NULL)
        return FALSE;

	if(data)
	{
		int bpp = depth/8;
		int w_margin = dwSizeImage/height - width*bpp;

		for(int i = 0; i < height; i++)
			if(flip)
				memcpy(m_hImage +sizeof(BITMAPINFOHEADER) +(width*bpp+w_margin)*(i), data +width*i*bpp, width*bpp);
			else
				memcpy(m_hImage +sizeof(BITMAPINFOHEADER) +(width*bpp+w_margin)*(height - i -1), data +width*i*bpp, width*bpp);
	}
	else
	{
		memset(m_hImage +sizeof(BITMAPINFOHEADER), 0, dwSizeImage);
	}

	lpbi = (LPBITMAPINFOHEADER)m_hImage;
	lpbi->biSize            = sizeof(BITMAPINFOHEADER) ;
    lpbi->biWidth           = width;
    lpbi->biHeight          = height;
    lpbi->biPlanes          = 1;
    lpbi->biBitCount        = depth;
    lpbi->biCompression     = BI_RGB ;
    lpbi->biSizeImage       = dwSizeImage;
    lpbi->biXPelsPerMeter   = 0 ;
    lpbi->biYPelsPerMeter   = 0 ;
    lpbi->biClrUsed         = 0 ;
    lpbi->biClrImportant    = 0 ;

	lpPal = (BYTE *) lpbi;
	if (depth == 8)
	{
		lpbi->biClrUsed = 256;

		DWORD offDest = sizeof(BITMAPINFOHEADER);
		if(pal==NULL)
			for(i = 0; i < 256; i++)
			{
				lpPal[offDest++] = (BYTE)i;
				lpPal[offDest++] = (BYTE)i;
				lpPal[offDest++] = (BYTE)i;
				lpPal[offDest++] = 0x00;
			}
		else
		{
			PALETTEENTRY RGB[256];
			pal->GetPaletteEntries(0, 256, RGB);
			for(i = 0; i < 256; i++)
			{
				lpPal[offDest++] = RGB[i].peBlue;
				lpPal[offDest++] = RGB[i].peGreen;
				lpPal[offDest++] = RGB[i].peRed;
				lpPal[offDest++] = RGB[i].peFlags;
			}
		}


	}

	InitDIB(FALSE);
	return TRUE;
}

bool CImage::CreateDIBPalette()
{
	LPLOGPALETTE lpPal;      // pointer to a logical palette
	HANDLE hLogPal;          // handle to a logical palette
//	HPALETTE hPal = NULL;    // handle to a palette
	int i;                   // loop index
	WORD wNumColors;         // number of colors in color table
	LPSTR lpbi;              // pointer to packed-DIB
	LPBITMAPINFO lpbmi;      // pointer to BITMAPINFO structure (Win3.0)
	LPBITMAPCOREINFO lpbmc;  // pointer to BITMAPCOREINFO structure (old)
	bool bWinStyleDIB;       // flag which signifies whether this is a Win3.0 DIB
	bool bResult = FALSE;

	/* if handle to DIB is invalid, return FALSE */

	if (m_hImage == NULL)
	  return FALSE;

   lpbi = (LPSTR)m_hImage;

   /* get pointer to BITMAPINFO (Win 3.0) */
   lpbmi = (LPBITMAPINFO)lpbi;

   /* get pointer to BITMAPCOREINFO (old 1.x) */
   lpbmc = (LPBITMAPCOREINFO)lpbi;

   /* get the number of colors in the DIB */
   wNumColors = ::DIBNumColors(lpbi);

   if (wNumColors != 0)
   {
		/* allocate memory block for logical palette */
		hLogPal = malloc(sizeof(LOGPALETTE)	+ sizeof(PALETTEENTRY) * wNumColors);

		/* if not enough memory, clean up and return NULL */
		if (hLogPal == 0)
		{
			return FALSE;
		}

		lpPal = (LPLOGPALETTE) hLogPal;

		/* set version and number of palette entries */
		lpPal->palVersion = PALVERSION;
		lpPal->palNumEntries = (WORD)wNumColors;

		/* is this a Win 3.0 DIB? */
		bWinStyleDIB = IS_WIN30_DIB(lpbi);
		for (i = 0; i < (int)wNumColors; i++)
		{
			if (bWinStyleDIB)
			{
				lpPal->palPalEntry[i].peRed = lpbmi->bmiColors[i].rgbRed;
				lpPal->palPalEntry[i].peGreen = lpbmi->bmiColors[i].rgbGreen;
				lpPal->palPalEntry[i].peBlue = lpbmi->bmiColors[i].rgbBlue;
				lpPal->palPalEntry[i].peFlags = 0;
			}
			else
			{
				lpPal->palPalEntry[i].peRed = lpbmc->bmciColors[i].rgbtRed;
				lpPal->palPalEntry[i].peGreen = lpbmc->bmciColors[i].rgbtGreen;
				lpPal->palPalEntry[i].peBlue = lpbmc->bmciColors[i].rgbtBlue;
				lpPal->palPalEntry[i].peFlags = 0;
			}
		}

		/* create the palette and get handle to it */
		bResult = (m_pPal->CreatePalette(lpPal))?true:false;
		free(hLogPal);
	}

	return bResult;
}

/******************************************************
				家戈磊, 沥府 窃荐
******************************************************/

void CImage::Free()
{
	if( m_hImage )
	{
		free( m_hImage );
		m_hImage = NULL;
	}

	if(m_pPal != NULL)
	{
		delete m_pPal;
		m_pPal = NULL;
	}
}

/******************************************************
				捞固瘤 沥焊甫 掘绰 窃荐
******************************************************/

int CImage::GetBitCount()
{
	if (m_hImage == NULL) return -1;
	LPBITMAPINFOHEADER lpbi;
	lpbi = (LPBITMAPINFOHEADER) m_hImage;
	return lpbi->biBitCount;
}



/******************************************************
						弊府扁
******************************************************/
bool CImage::Draw(HDC hDC, LPRECT lpDIBRect, LPRECT lpDCRect, LPSTR lpDIBBits)
{
	LPSTR	lpDIBHdr;	// BITMAPINFOHEADER甫 啊府懦 器牢磐
//	LPSTR	lpDIBBits;	// DIB 厚飘甫 啊府懦 器牢磐
	bool		bSuccess=FALSE;	 // Success/fail 敲贰弊
	HPALETTE 	hPal=NULL;		 // DIB 迫饭飘
	HPALETTE 	hOldPal=NULL;	 // 捞傈 迫饭飘

	if(lpDIBRect == NULL)lpDIBRect = CRect(0, 0, GetWidth(), GetHeight()); 

	lpDIBHdr  = (LPSTR) m_hImage;
	// DIB 厚飘啊 历厘登绢 乐绰 镑狼 林家甫 掘澜
	if(lpDIBBits == NULL)lpDIBBits = ::FindDIBBits(lpDIBHdr);

	// 迫饭飘甫 掘绢 DC俊 急琶
	if(m_pPal != NULL)
	{
		hPal = (HPALETTE) m_pPal->m_hObject;
		hOldPal = ::SelectPalette(hDC, hPal, TRUE);
	}

	::SetStretchBltMode(hDC, COLORONCOLOR);

	if ((RECTWIDTH(lpDCRect)  == RECTWIDTH(lpDIBRect)) &&
	   (RECTHEIGHT(lpDCRect) == RECTHEIGHT(lpDIBRect)))
		// 盔贰 农扁肺 弊措肺 免仿窍绰 版快
		bSuccess = (::SetDIBitsToDevice(hDC, // hDC
			lpDCRect->left,		 			// DestX
			lpDCRect->top,		 			// DestY
			RECTWIDTH(lpDCRect),	 		// nDestWidth
			RECTHEIGHT(lpDCRect),			// nDestHeight
			lpDIBRect->left,		 		// SrcX
			(int)DIBHeight(lpDIBHdr) - lpDIBRect->top -	RECTHEIGHT(lpDIBRect),   		// SrcY
			0,                          	// nStartScan
			(WORD)DIBHeight(lpDIBHdr),  	// nNumScans
			lpDIBBits,                  	// lpBits
			(LPBITMAPINFO)lpDIBHdr,			// lpBitsInfo
			DIB_RGB_COLORS))?true:false;		// wUsage
	else	// 犬措 肚绰 绵家窍咯 免仿窍绰 版快
		bSuccess = (::StretchDIBits(hDC, 	// hDC
			lpDCRect->left,					// DestX
			lpDCRect->top,					// DestY
			RECTWIDTH(lpDCRect),			// nDestWidth
			RECTHEIGHT(lpDCRect),			// nDestHeight
			lpDIBRect->left,				// SrcX
			lpDIBRect->top,					// SrcY
			RECTWIDTH(lpDIBRect),			// wSrcWidth
			RECTHEIGHT(lpDIBRect),			// wSrcHeight
			lpDIBBits,						// lpBits
			(LPBITMAPINFO)lpDIBHdr,			// lpBitsInfo
			DIB_RGB_COLORS,					// wUsage
			SRCCOPY))?true:false;			// dwROP

	// DC 汗盔
	if (hOldPal != NULL) ::SelectPalette(hDC, hOldPal, TRUE);
	return bSuccess;
}

/******************************************************
				颇老 佬绢坷扁
******************************************************/

bool CImage::Load(LPCTSTR lpszFileName)
{
	CString filetype;
	filetype = lpszFileName;
	filetype.MakeUpper();

	if(filetype.Find(".BMP") > -1) return LoadBMP(lpszFileName);
//	else if(filetype.Find(".TGA") > -1) return LoadTGA(lpszFileName);
	else return FALSE;
}

/******************************************************
  角力 弊贰侨 颇老阑 佬绢坷绰 风凭篮 促澜 颇老俊 乐澜

	ImageFileBmp.cpp : BMP 颇老 (LoadBMP)

******************************************************/


/******************************************************
				DIB客 包访等 傈开 窃荐
******************************************************/

LPSTR WINAPI FindDIBBits(LPSTR lpbi)
{
	return (lpbi + *(LPDWORD)lpbi + ::PaletteSize(lpbi));
}


DWORD WINAPI DIBWidth(LPSTR lpDIB)
{
	LPBITMAPINFOHEADER lpbmi;  // pointer to a Win 3.0-style DIB
	LPBITMAPCOREHEADER lpbmc;  // pointer to an other-style DIB

	/* point to the header (whether Win 3.0 and old) */

	lpbmi = (LPBITMAPINFOHEADER)lpDIB;
	lpbmc = (LPBITMAPCOREHEADER)lpDIB;

	/* return the DIB width if it is a Win 3.0 DIB */
	if (IS_WIN30_DIB(lpDIB))
		return lpbmi->biWidth;
	else  /* it is an other-style DIB, so return its width */
		return (DWORD)lpbmc->bcWidth;
}


DWORD WINAPI DIBHeight(LPSTR lpDIB)
{
	LPBITMAPINFOHEADER lpbmi;  // pointer to a Win 3.0-style DIB
	LPBITMAPCOREHEADER lpbmc;  // pointer to an other-style DIB

	/* point to the header (whether old or Win 3.0 */

	lpbmi = (LPBITMAPINFOHEADER)lpDIB;
	lpbmc = (LPBITMAPCOREHEADER)lpDIB;

	/* return the DIB height if it is a Win 3.0 DIB */
	if (IS_WIN30_DIB(lpDIB))
		return lpbmi->biHeight;
	else  /* it is an other-style DIB, so return its height */
		return (DWORD)lpbmc->bcHeight;
}



WORD WINAPI PaletteSize(LPSTR lpbi)
{
   /* calculate the size required by the palette */
   if (IS_WIN30_DIB (lpbi))
	  return (WORD)(::DIBNumColors(lpbi) * sizeof(RGBQUAD));
   else
	  return (WORD)(::DIBNumColors(lpbi) * sizeof(RGBTRIPLE));
}



WORD WINAPI DIBNumColors(LPSTR lpbi)
{
	WORD wBitCount;  // DIB bit count

	/*  If this is a Windows-style DIB, the number of colors in the
	 *  color table can be less than the number of bits per pixel
	 *  allows for (i.e. lpbi->biClrUsed can be set to some value).
	 *  If this is the case, return the appropriate value.
	 */

	if (IS_WIN30_DIB(lpbi))
	{
		DWORD dwClrUsed;

		dwClrUsed = ((LPBITMAPINFOHEADER)lpbi)->biClrUsed;
		if (dwClrUsed != 0)
			return (WORD)dwClrUsed;
	}

	/*  Calculate the number of colors in the color table based on
	 *  the number of bits per pixel for the DIB.
	 */
	if (IS_WIN30_DIB(lpbi))
		wBitCount = ((LPBITMAPINFOHEADER)lpbi)->biBitCount;
	else
		wBitCount = ((LPBITMAPCOREHEADER)lpbi)->bcBitCount;

	/* return number of colors based on bits per pixel */
	switch (wBitCount)
	{
		case 1:
			return 2;

		case 4:
			return 16;

		case 8:
			return 256;

		default:
			return 0;
	}
}


LPSTR CImage::Lock()
{
	return ::FindDIBBits((LPSTR)m_hImage);
}

#define DIB_HEADER_MARKER   ((WORD) ('M' << 8) | 'B')
/////////////////////////////////////////////////////////////////////////////
// CCImage load/save bmp

bool CImage::LoadBMP(LPCTSTR lpszFileName)
{
	CFile file;
	CFileException fe;
	DWORD dwBitsSize;
	BITMAPFILEHEADER bmfHeader;

	// 읽기 모드로 파일 열기
	if (!file.Open(lpszFileName, CFile::modeRead | CFile::shareDenyWrite, &fe))
		return FALSE;

	// 파일의 길이를 구함
	dwBitsSize = file.GetLength();

	// 파일 헤더 읽기
	if (file.Read((LPSTR)&bmfHeader, sizeof(bmfHeader)) != sizeof(bmfHeader))
		return FALSE;

	// BMP 파일임을 나타내는 "BM" 마커가 있는지 확인
	if (bmfHeader.bfType != DIB_HEADER_MARKER)
		return FALSE;

	// 메모리 할당
	if ((m_hImage = (LPSTR)malloc(dwBitsSize)) == NULL) return FALSE;

	// 파일 읽기
	if (file.Read(m_hImage, dwBitsSize - sizeof(BITMAPFILEHEADER)) != dwBitsSize - sizeof(BITMAPFILEHEADER))
	{
		free(m_hImage);
		return FALSE;
	}

	// DIB 초기화
	InitDIB();

	return TRUE;
}
