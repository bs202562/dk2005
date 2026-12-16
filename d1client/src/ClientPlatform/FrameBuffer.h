#pragma once

#include <windows.h>

using QWORD = unsigned __int64;

class CPixelSurface;

class CFrameBuffer
{
public:
    enum SCREENMODE { FULLSCREEN, WINDOWMODE };

    static bool Init(HWND window, WORD width, WORD height, SCREENMODE mode);
    static void ReleaseAll();
    static void Flip();
    static void WindowToGame(HWND window, POINT* point);
    static void SetFullscreen(bool fullscreen);
    static void SetGammaRamp(WORD step = 0xffff);
    static void RestoreGammaRamp();
    static void SetAddGammaRamp(short red = 0, short green = 0, short blue = 0);

    static HWND GetHwnd() { return m_window; }
    static WORD GetScreenWidth() { return m_width; }
    static WORD GetScreenHeight() { return m_height; }
    static bool IsFullscreen() { return m_fullscreen; }
    static bool Is565() { return m_b565; }
    static bool IsSupportGammaControl() { return true; }
    static constexpr bool IsMMX() { return false; }

    static void InitMask(bool rgb565);
    static DWORD Get_R_Bitmask() { return Is565() ? 0xf800 : 0x7c00; }
    static DWORD Get_G_Bitmask() { return Is565() ? 0x07e0 : 0x03e0; }
    static constexpr DWORD Get_BPP() { return 32; } // RGBA output. The masks describe the WORD mirror.
    static DWORD Get_B_Bitmask() { return 0x001f; }

protected:
    static CPixelSurface* m_backSurface;

private:
    static HWND m_window;
    static WORD m_width;
    static WORD m_height;
    static bool m_fullscreen;
    static bool m_b565;
    static WORD m_gamma;
    static short m_addedGamma[3];

public:
	//     0RRRRRGG GGGBBBBB
	// --> RRRRRGGG GG0BBBBB
	static inline WORD	Convert555to565(WORD pixel)		// 5:5:5를 5:6:5로 바꿀 때
	{
		return ((pixel & 0x7FE0)<<1)	// RRRRRGGG GG000000
				| (pixel & 0x001F);		// 00000000 000BBBBB
	}

	//     RRRRRGGG GGGBBBBB
	// --> 0RRRRRGG GGGBBBBB
	static inline WORD Convert565to555(WORD pixel)		// 5:6:5를 5:5:5로 바꿀 때
	{
		return (((pixel & 0xFFE0) >> 1)		// 0RRRRRGG GGGG0000
				& 0x7FE0)					// 0RRRRRGG GGG00000
				| (pixel & 0x001F);			// 00000000 000BBBBB
	}

	//-----------------------------------
	// (R,G,B) <--> RGB
	//-----------------------------------
	// 5:5:5이면 (32,32,32)
	// 5:6:5이면 (32,64,32)
	// `단순히 합치기만 한다.
	static inline WORD	Color(const BYTE& r, const BYTE& g, const BYTE& b)
	{
		return (r << s_bSHIFT_R) | (g << s_bSHIFT_G) | b;
	}

	// Red값
	static inline BYTE	Red(const WORD& c)
	{
		return (c >> s_bSHIFT_R);
	}

	// Green값
	static inline BYTE	Green(const WORD& c)
	{
		//return ((c >> s_bSHIFT_G) & s_bMASK_G);

		BYTE g;
		g = c >> s_bSHIFT_G;
		g &= 0x1F;
		return g;
	}

	// Blue값
	static inline BYTE	Blue(const WORD& c)
	{
		return (c & 0x1F);
	}

public :
	// Shift Mask
	static WORD		s_wMASK_SHIFT[5];
	static DWORD	s_dwMASK_SHIFT[5];
	static QWORD	s_qwMASK_SHIFT[5];

	// Rgb Mask - R,G,B,RG,RB,GB
	static WORD		s_wMASK_RGB[6];
	static DWORD	s_dwMASK_RGB[6];
	static QWORD	s_qwMASK_RGB[6];

	// Alpha Mask
	static QWORD	s_qwMASK_ALPHA0;
	static QWORD	s_qwMASK_ALPHA1;
	static DWORD	s_dwMASK_ALPHA0;
	static DWORD	s_dwMASK_ALPHA1;
	static WORD		s_wMASK_ALPHA0;
	static WORD		s_wMASK_ALPHA1;

	// 1 Byte ShiftCount & Mask
	static BYTE		s_bSHIFT_R;
	static BYTE		s_bSHIFT_G;
	static BYTE		s_bSHIFT_B;

	// 1 Byte ShiftCount & Mask for 4444
	static BYTE		s_bSHIFT4_R;
	static BYTE		s_bSHIFT4_G;
	static BYTE		s_bSHIFT4_B;

	// 기본 색상
	static WORD		RED;
	static WORD		GREEN;
	static WORD		BLUE;
	static WORD		WHITE;

};
