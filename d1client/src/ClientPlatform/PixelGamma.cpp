#include "PixelSurface.h"
#include "Shade32.h"

#define GAMMA_MASK565_1PIXEL1				00000000000000001111100000011111b
#define GAMMA_MASK565_1PIXEL2				00000000000000000000011111100000b
#define GAMMA_MASK565_2PIXEL1				11111000000111110000011111100000b
#define GAMMA_MASK565_2PIXEL2				00000111111000001111100000011111b
#define GAMMA_MASK565_4PIXEL_R				11111000000000001111100000000000b
#define GAMMA_MASK565_4PIXEL_G				00000111111000000000011111100000b
#define GAMMA_MASK565_4PIXEL_B				00000000000111110000000000011111b

#define GAMMA_MASK555_1PIXEL1				00000000000000000111110000011111b
#define GAMMA_MASK555_1PIXEL2				00000000000000000000001111100000b
#define GAMMA_MASK555_2PIXEL1				01111100000111110000001111100000b
#define GAMMA_MASK555_2PIXEL2				00000011111000000111110000011111b
#define GAMMA_MASK555_4PIXEL_R				01111100000000000111110000000000b
#define GAMMA_MASK555_4PIXEL_G				00000011111000000000001111100000b
#define GAMMA_MASK555_4PIXEL_B				00000000000111110000000000011111b

//----------------------------------------------------------------------
// static
//----------------------------------------------------------------------
void		(*CPixelSurface::s_GammaFunction)(void *pDest, int len, int p) = Gamma4Pixel565;

void CPixelSurface::GammaBox555(RECT* pRect, int p)
{
	// pRect clipping
	if (pRect->left > m_ClipRight) return;
	if (pRect->top > m_ClipBottom) return;
	if (pRect->left < m_ClipLeft) pRect->left=m_ClipLeft;
	if (pRect->right > m_ClipRight) pRect->right=m_ClipRight;
	if (pRect->top < m_ClipTop) pRect->top=m_ClipTop;
	if (pRect->bottom > m_ClipBottom) pRect->bottom=m_ClipBottom;

	long pitch = m_ddsd.lPitch;
    WORD* lpDest = (WORD*)((BYTE*)m_ddsd.lpSurface +
						pRect->top*pitch + (pRect->left<<1));

    int dLen=pRect->right - pRect->left;

	int i= pRect->bottom - pRect->top;

	if (i > 0)
	{
		do
		{
			Gamma4Pixel555(lpDest, dLen, p);
			lpDest = (WORD*)((BYTE*)lpDest + pitch);
		} while (--i);
	}
}

/*-----------------------------------------------------------------------------
- GammaBox 565
- 0 ~ 32까지..인가?? - -;;
-----------------------------------------------------------------------------*/
void CPixelSurface::GammaBox565(RECT* pRect, int p)
{
    RECT clip{m_ClipLeft,m_ClipTop,m_ClipRight,m_ClipBottom}, area{};
    if (!IntersectRect(&area, pRect, &clip)) return;
    auto* canvas = Canvas32();
    if (!canvas) return;
    auto* mirror = static_cast<WORD*>(GetSurfacePointer());
    const int stride = GetSurfacePitch()/sizeof(WORD);
    const unsigned level = p <= 0 ? 0 : (p >= 32 ? 32 : p) * 256;
    for (int y = area.top; y < area.bottom; ++y)
        for (int x = area.left; x < area.right; ++x)
        {
            auto& pixel = canvas[y*m_Width+x];
            auto& word = mirror[y*stride+x];
            pixel = Rgba32::shade(Rgba32::resolve(pixel,word),level);
            word = Rgba32::pack(pixel);
        }
}

/*-----------------------------------------------------------------------------
- Gamma4Pixel
-
-----------------------------------------------------------------------------*/
void CPixelSurface::Gamma4Pixel565(void *pDest, int len, int p)
{
	__asm
	{
		mov edi, pDest
		mov ecx, len
		shr ecx, 1
		jnc GAMMA_2PIXEL
;;one pixel
		mov edx, p
		mov eax, [edi]

		push eax
		push edx

		and eax, GAMMA_MASK565_1PIXEL1
		mul edx
		shr eax, 5
		and eax, GAMMA_MASK565_1PIXEL1

		mov ebx, eax
		pop edx
		pop eax

		and eax, GAMMA_MASK565_1PIXEL2
		mul edx
		shr eax, 5
		and eax, GAMMA_MASK565_1PIXEL2

		or eax, ebx
		mov [edi], ax
		add edi, 2

GAMMA_2PIXEL:
		shr ecx, 1
		jnc GAMMA_4PIXEL

;;two pixel
		mov edx, p
		mov eax, [edi]

		push eax
		push edx

		and eax, GAMMA_MASK565_2PIXEL1
		shr eax, 5
		mul edx
		and eax, GAMMA_MASK565_2PIXEL1

		mov ebx, eax
		pop edx
		pop eax

		and eax, GAMMA_MASK565_2PIXEL2
		mul edx
		shr eax, 5
		and eax, GAMMA_MASK565_2PIXEL2

		or eax, ebx
		mov [edi], eax
		add edi, 4

GAMMA_4PIXEL:
		test ecx, ecx
		jz GAMMA_END

		movd mm0, p
		punpcklwd mm0, mm0
		punpckldq mm0, mm0

		mov eax, GAMMA_MASK565_4PIXEL_R
		mov ebx, GAMMA_MASK565_4PIXEL_G
		mov edx, GAMMA_MASK565_4PIXEL_B

		movd mm1, eax
		movd mm2, ebx
		movd mm3, edx

		punpckldq mm1, mm1
		punpckldq mm2, mm2
		punpckldq mm3, mm3

GAMMA_4PIXEL_LOOP:
		movq mm4, [edi]
		movq mm5, mm4
		movq mm6, mm4

		pand mm4, mm1 ;; red
		pand mm5, mm2 ;; green

		pand mm6, mm3 ;; blue
		psrlw mm4, 5

		pmullw mm4, mm0
		psrlw mm5, 5

		pand mm4, mm1
		pmullw mm5, mm0

		pand mm5, mm2
		pmullw mm6, mm0

		psrlw mm6, 5
		pand mm6, mm3

		por mm4, mm5
		por mm4, mm6

		movq [edi], mm4

		add edi, 8
		dec ecx
		jnz GAMMA_4PIXEL_LOOP

GAMMA_END:
		emms
	}
}


/*-----------------------------------------------------------------------------
- Gamma4Pixel
-
-----------------------------------------------------------------------------*/
void CPixelSurface::Gamma4Pixel555(void *pDest, int len, int p)
{
	__asm
	{
		mov edi, pDest
		mov ecx, len
		shr ecx, 1
		jnc GAMMA_2PIXEL
;;one pixel
		mov edx, p
		mov eax, [edi]

		push eax
		push edx

		and eax, GAMMA_MASK555_1PIXEL1
		mul edx
		shr eax, 5
		and eax, GAMMA_MASK555_1PIXEL1

		mov ebx, eax
		pop edx
		pop eax

		and eax, GAMMA_MASK555_1PIXEL2
		mul edx
		shr eax, 5
		and eax, GAMMA_MASK555_1PIXEL2

		or eax, ebx
		mov [edi], ax
		add edi, 2

GAMMA_2PIXEL:
		shr ecx, 1
		jnc GAMMA_4PIXEL

;;two pixel
		mov edx, p
		mov eax, [edi]

		push eax
		push edx

		and eax, GAMMA_MASK555_2PIXEL1
		shr eax, 5
		mul edx
		and eax, GAMMA_MASK555_2PIXEL1

		mov ebx, eax
		pop edx
		pop eax

		and eax, GAMMA_MASK555_2PIXEL2
		mul edx
		shr eax, 5
		and eax, GAMMA_MASK555_2PIXEL2

		or eax, ebx
		mov [edi], eax
		add edi, 4

GAMMA_4PIXEL:
		test ecx, ecx
		jz GAMMA_END

		movd mm0, p
		punpcklwd mm0, mm0
		punpckldq mm0, mm0

		mov eax, GAMMA_MASK555_4PIXEL_R
		mov ebx, GAMMA_MASK555_4PIXEL_G
		mov edx, GAMMA_MASK555_4PIXEL_B

		movd mm1, eax
		movd mm2, ebx
		movd mm3, edx

		punpckldq mm1, mm1
		punpckldq mm2, mm2
		punpckldq mm3, mm3

GAMMA_4PIXEL_LOOP:
		movq mm4, [edi]
		movq mm5, mm4
		movq mm6, mm4

		pand mm4, mm1 ;; red
		pand mm5, mm2 ;; green

		pand mm6, mm3 ;; blue
		psrlw mm4, 5

		pmullw mm4, mm0
		psrlw mm5, 5

		pand mm4, mm1
		pmullw mm5, mm0

		pand mm5, mm2
		pmullw mm6, mm0

		psrlw mm6, 5
		pand mm6, mm3

		por mm4, mm5
		por mm4, mm6

		movq [edi], mm4

		add edi, 8
		dec ecx
		jnz GAMMA_4PIXEL_LOOP

GAMMA_END:
		emms
	}
}
