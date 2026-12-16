#include "FrameBuffer.h"
#include "Viewport.h"
#include "PixelSurface.h"
#include "RaylibWindow.h"

HWND CFrameBuffer::m_window = nullptr;
WORD CFrameBuffer::m_width = 0;
WORD CFrameBuffer::m_height = 0;
bool CFrameBuffer::m_fullscreen = false;
bool CFrameBuffer::m_b565 = true;
WORD CFrameBuffer::m_gamma = 100;
short CFrameBuffer::m_addedGamma[3] = {};
CPixelSurface* CFrameBuffer::m_backSurface = nullptr;

bool CFrameBuffer::Init(HWND window, WORD width, WORD height, SCREENMODE mode)
{
    if (!window || !width || !height)
        return false;
    m_window = window;
    m_width = width;
    m_height = height;
    m_b565 = true;
    InitMask(true);
    SetFullscreen(mode == FULLSCREEN);
    return true;
}

void CFrameBuffer::ReleaseAll()
{
    m_backSurface = nullptr;
    m_window = nullptr;
}

void CFrameBuffer::WindowToGame(HWND window, POINT* point)
{
    ScreenToClient(window,point);
    RECT r{};
    if (m_width && m_height && GetClientRect(window,&r) && r.right && r.bottom)
    {
        const auto view=ClientPlatform::Viewport::fit(r.right,r.bottom,m_width,m_height);
        point->x=MulDiv(point->x-view.x,m_width,view.w);
        point->y=MulDiv(point->y-view.y,m_height,view.h);
    }
}

void CFrameBuffer::Flip()
{
    if (m_backSurface)
        ClientPlatform::PresentRgba32(m_backSurface->Resolve32(),
            m_backSurface->GetWidth(), m_backSurface->GetHeight(), m_backSurface->MaterialData());
}

void CFrameBuffer::SetFullscreen(bool fullscreen)
{
    ClientPlatform::SetFullscreen(fullscreen);
    m_fullscreen = fullscreen;
}

void CFrameBuffer::SetGammaRamp(WORD step)
{
    if (step != 0xffff)
        m_gamma = step;
    ClientPlatform::SetFrameGamma(m_gamma, m_addedGamma[0], m_addedGamma[1], m_addedGamma[2]);
}

void CFrameBuffer::RestoreGammaRamp()
{
    ClientPlatform::SetFrameGamma(100, 0, 0, 0);
}

void CFrameBuffer::SetAddGammaRamp(short red, short green, short blue)
{
    m_addedGamma[0] = red;
    m_addedGamma[1] = green;
    m_addedGamma[2] = blue;
    SetGammaRamp();
}

// Mask
WORD								CFrameBuffer::s_wMASK_SHIFT[5];
DWORD								CFrameBuffer::s_dwMASK_SHIFT[5];
QWORD								CFrameBuffer::s_qwMASK_SHIFT[5];

WORD								CFrameBuffer::s_wMASK_RGB[6];
DWORD								CFrameBuffer::s_dwMASK_RGB[6];
QWORD								CFrameBuffer::s_qwMASK_RGB[6];

QWORD								CFrameBuffer::s_qwMASK_ALPHA0;
QWORD								CFrameBuffer::s_qwMASK_ALPHA1;
DWORD								CFrameBuffer::s_dwMASK_ALPHA0;
DWORD								CFrameBuffer::s_dwMASK_ALPHA1;
WORD								CFrameBuffer::s_wMASK_ALPHA0;
WORD								CFrameBuffer::s_wMASK_ALPHA1;

BYTE								CFrameBuffer::s_bSHIFT_R;
BYTE								CFrameBuffer::s_bSHIFT_G;
BYTE								CFrameBuffer::s_bSHIFT_B;

// 1 Byte ShiftCount for 4444
BYTE								CFrameBuffer::s_bSHIFT4_R;
BYTE								CFrameBuffer::s_bSHIFT4_G;
BYTE								CFrameBuffer::s_bSHIFT4_B;

// 기본 색상
WORD								CFrameBuffer::RED	= 0xF800;
WORD								CFrameBuffer::GREEN	= 0x07D0;
WORD								CFrameBuffer::BLUE	= 0x001F;
WORD								CFrameBuffer::WHITE	= 0xFFFF;

void CFrameBuffer::InitMask(bool b565)
{
	//---------------------------------------------
	// 5:6:5
	//---------------------------------------------
	if (b565)
	{
		//---------------------------------------------
		// Shift Mask
		//---------------------------------------------
		s_qwMASK_SHIFT[0]	= 0xFFFFFFFFFFFFFFFF;
		s_dwMASK_SHIFT[0]	= 0xFFFFFFFF;
		s_wMASK_SHIFT[0]	= 0xFFFF;

		// 01111 011111 01111
		// 0111 1011 1110 1111
		//    7    B    E    F
		s_qwMASK_SHIFT[1]	= 0x7BEF7BEF7BEF7BEF;
		s_dwMASK_SHIFT[1]	= 0x7BEF7BEF;
		s_wMASK_SHIFT[1]	= 0x7BEF;

		// 00111 001111 00111
		// 0011 1001 1110 0111
		//    3    9    E    7
		s_qwMASK_SHIFT[2]	= 0x39E739E739E739E7;
		s_dwMASK_SHIFT[2]	= 0x39E739E7;
		s_wMASK_SHIFT[2]	= 0x39E7;

		// 00011 000111 00011
		// 0001 1000 1110 0011
		//    1    8    E    3
		s_qwMASK_SHIFT[3]	= 0x18E318E318E318E3;
		s_dwMASK_SHIFT[3]	= 0x18E318E3;
		s_wMASK_SHIFT[3]	= 0x18E3;

		// 00001 000011 00001
		// 0000 1000 0110 0001
		//    0    8    6    1
		s_qwMASK_SHIFT[4]	= 0x0861086108610861;
		s_dwMASK_SHIFT[4]	= 0x08610861;
		s_wMASK_SHIFT[4]	= 0x0861;

		//---------------------------------------------
		// RGB Mask
		//---------------------------------------------
		s_qwMASK_RGB[0]	= 0xF800F800F800F800;	// R
		s_dwMASK_RGB[0]	= 0xF800F800;
		s_wMASK_RGB[0]	= 0xF800;

		s_qwMASK_RGB[1]	= 0x07E007E007E007E0;	// G
		s_dwMASK_RGB[1]	= 0x07E007E0;
		s_wMASK_RGB[1]	= 0x07E0;

		s_qwMASK_RGB[2]	= 0x001F001F001F001F;	// B
		s_dwMASK_RGB[2]	= 0x001F001F;
		s_wMASK_RGB[2]	= 0x001F;

		s_qwMASK_RGB[3]	= 0xFFE0FFE0FFE0FFE0;	// RG
		s_dwMASK_RGB[3]	= 0xFFE0FFE0;
		s_wMASK_RGB[3]	= 0xFFE0;

		s_qwMASK_RGB[4]	= 0xF81FF81FF81FF81F;	// RB
		s_dwMASK_RGB[4]	= 0xF81FF81F;
		s_wMASK_RGB[4]	= 0xF81F;

		s_qwMASK_RGB[5]	= 0x07FF07FF07FF07FF;	// GB
		s_dwMASK_RGB[5]	= 0x07FF07FF;
		s_wMASK_RGB[5]	= 0x07FF;



		//---------------------------------------------
		// ALPHA Mask
		//---------------------------------------------
		// 1111 1000 0001 1111
		// 0000 0111 1110 0000
		s_qwMASK_ALPHA0 = 0xF81F07E0F81F07E0;
		s_qwMASK_ALPHA1 = 0x07E0F81F07E0F81F;
		s_dwMASK_ALPHA0 = 0xF81F07E0;
		s_dwMASK_ALPHA1 = 0x07E0F81F;
		s_wMASK_ALPHA0	= 0xF81F;
		s_wMASK_ALPHA1	= 0x07E0;

		//---------------------------------------------
		// 1 Byte RGB ShiftCount & Mask
		//---------------------------------------------
		s_bSHIFT_R		= 11;
		s_bSHIFT_G		= 6;
		s_bSHIFT_B		= 0;

		//---------------------------------------------
		// 1 Byte RGB ShiftCount & Mask for 4444
		//---------------------------------------------
		s_bSHIFT4_R		= 12;
		s_bSHIFT4_G		= 7;
		s_bSHIFT4_B		= 1;

		//---------------------------------------------
		// 기본 색상
		//---------------------------------------------
		RED				= 0xF800;
		GREEN			= 0x07E0;
		BLUE			= 0x001F;
		WHITE			= 0xFFFF;
	}

	//---------------------------------------------
	// 5:5:5
	//---------------------------------------------
	else
	{
		//---------------------------------------------
		// Shift Mask
		//---------------------------------------------
		s_qwMASK_SHIFT[0]	= 0x7FFF7FFF7FFF7FFF;
		s_dwMASK_SHIFT[0]	= 0x7FFF7FFF;
		s_wMASK_SHIFT[0]	= 0x7FFF;

		// 0 01111 01111 01111
		// 0011 1101 1110 1111
		//    3    D    E    F
		s_qwMASK_SHIFT[1]	= 0x3DEF3DEF3DEF3DEF;
		s_dwMASK_SHIFT[1]	= 0x3DEF3DEF;
		s_wMASK_SHIFT[1]	= 0x3DEF;

		// 0 00111 00111 00111
		// 0001 1100 1110 0111
		//    1    C    E    7
		s_qwMASK_SHIFT[2]	= 0x1CE71CE71CE71CE7;
		s_dwMASK_SHIFT[2]	= 0x1CE71CE7;
		s_wMASK_SHIFT[2]	= 0x1CE7;

		// 0 00011 00011 00011
		// 0000 1100 0110 0011
		//    0    C    6    3
		s_qwMASK_SHIFT[3]	= 0x0C630C630C630C63;
		s_dwMASK_SHIFT[3]	= 0x0C630C63;
		s_wMASK_SHIFT[3]	= 0x0C63;

		// 0 00001 00001 00001
		// 0000 0100 0010 0001
		//    0    4    2    1
		s_qwMASK_SHIFT[4]	= 0x0421042104210421;
		s_dwMASK_SHIFT[4]	= 0x04210421;
		s_wMASK_SHIFT[4]	= 0x0421;

		//---------------------------------------------
		// RGB Mask
		//---------------------------------------------
		s_qwMASK_RGB[0]	= 0x7C007C007C007C00;	// R
		s_dwMASK_RGB[0]	= 0x7C007C00;
		s_wMASK_RGB[0]	= 0x7C00;

		s_qwMASK_RGB[1]	= 0x03E003E003E003E0;	// G
		s_dwMASK_RGB[1]	= 0x03E003E0;
		s_wMASK_RGB[1]	= 0x03E0;

		s_qwMASK_RGB[2]	= 0x001F001F001F001F;	// B
		s_dwMASK_RGB[2]	= 0x001F001F;
		s_wMASK_RGB[2]	= 0x001F;

		s_qwMASK_RGB[3]	= 0x7FE07FE07FE07FE0;	// RG
		s_dwMASK_RGB[3]	= 0x7FE07FE0;
		s_wMASK_RGB[3]	= 0x7FE0;

		s_qwMASK_RGB[4]	= 0x7C1F7C1F7C1F7C1F;	// RB
		s_dwMASK_RGB[4]	= 0x7C1F7C1F;
		s_wMASK_RGB[4]	= 0x7C1F;

		s_qwMASK_RGB[5]	= 0x03FF03FF03FF03FF;	// GB
		s_dwMASK_RGB[5]	= 0x03FF03FF;
		s_wMASK_RGB[5]	= 0x03FF;

		//---------------------------------------------
		// ALPHA Mask
		//---------------------------------------------
		s_qwMASK_ALPHA0 = 0x7C1F03E07C1F03E0;
		s_qwMASK_ALPHA1 = 0x03E07C1F03E07C1F;
		s_dwMASK_ALPHA0 = 0x7C1F03E0;
		s_dwMASK_ALPHA1 = 0x03E07C1F;
		s_wMASK_ALPHA0	= 0x7C1F;
		s_wMASK_ALPHA1	= 0x03E0;

		//---------------------------------------------
		// 1 Byte RGB ShiftCount & Mask
		//---------------------------------------------
		s_bSHIFT_R		= 10;
		s_bSHIFT_G		= 5;
		s_bSHIFT_B		= 0;

		//---------------------------------------------
		// 1 Byte RGB ShiftCount & Mask for 4444
		//---------------------------------------------
		s_bSHIFT4_R		= 11;
		s_bSHIFT4_G		= 6;
		s_bSHIFT4_B		= 1;

		//---------------------------------------------
		// 기본 색상
		//---------------------------------------------
		RED				= 0x7C00;
		GREEN			= 0x03E0;
		BLUE			= 0x001F;
		WHITE			= 0x7FFF;
	}
}
