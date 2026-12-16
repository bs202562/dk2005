#pragma once

#include "BasicData.h"
#include "FrameBuffer.h"
#include "Rgba32.h"
#include "Art4.h"
#include <memory>

struct SurfacePixels
{
    void* lpSurface = nullptr;
    long lPitch = 0;
    DWORD dwWidth = 0;
    DWORD dwHeight = 0;
};

class CPixelSurface : public CFrameBuffer
{
public:
    CPixelSurface() = default;
    ~CPixelSurface();
    CPixelSurface(const CPixelSurface&) = delete;
    CPixelSurface& operator=(const CPixelSurface&) = delete;

    bool InitBacksurface();
    bool InitOffsurface(int width, int height);
    bool InitFromBMP(LPCSTR filename);
    bool ReLoadBMP(LPCSTR filename);
    bool SaveToBMP(const char* filename);
    bool Restore() const { return m_bitmap != nullptr; }
    void SetTransparency(DWORD color);
    void FillSurface(WORD color);
    void FillRect(RECT* rectangle, WORD color);
    void FillRect(Rect* rectangle, WORD color);
    void Blt(POINT* point, CPixelSurface* source, RECT* sourceRect);
    void BltNoColorkey(POINT* point, CPixelSurface* source, RECT* sourceRect);
    void Blt(RECT* destination, CPixelSurface* source, RECT* sourceRect);

    void* GetSurfacePointer() const { return m_ddsd.lpSurface; }
    long GetSurfacePitch() const { return m_ddsd.lPitch; }
    // RGBA row stride is exactly GetWidth(), even for odd widths.
    Rgba32::Pixel* Canvas32();
    Art4::Sample* Materials();
    const Art4::Sample* MaterialData() const { return m_materials.get(); }
    void SetTerrainOrigin(int x, int y) { terrainX=x; terrainY=y; }
    int TerrainX() const { return terrainX; }
    int TerrainY() const { return terrainY; }
    const Rgba32::Pixel* Resolve32();
    CPixelSurface* GetSurface() { return m_bitmap ? this : nullptr; }
    SurfacePixels* GetDDSD() { return &m_ddsd; }
    int GetWidth() const { return m_Width; }
    int GetHeight() const { return m_Height; }

    bool Lock();
    bool Unlock();
    bool IsLock() const { return m_bLock; }
    void LockW(WORD*& pixels, WORD& pitch);
    HRESULT GetDC(HDC* dc);
    HRESULT ReleaseDC(HDC dc);
    void GDI_Text(int x, int y, const char* text, COLORREF foreground, COLORREF background = 0, bool transparent = true);
    void ShowFPS(int x, int y, COLORREF foreground, COLORREF background);

    void GammaBox555(RECT* rectangle, int step);
    void GammaBox565(RECT* rectangle, int step);
    static void Gamma4Pixel(void* dest, int length, int step) { (*s_GammaFunction)(dest, length, step); }
    static void Gamma4Pixel565(void* dest, int length, int step);
    static void Gamma4Pixel555(void* dest, int length, int step);
    static void SetGammaFunction() { s_GammaFunction = Is565() ? Gamma4Pixel565 : Gamma4Pixel555; }

	inline void		SetClipLeft(int Left)				{ if (Left>=0) m_ClipLeft = Left; }
	inline void		SetClipTop(int Top)					{ if (Top>=0) m_ClipTop = Top; }
	inline void		SetClipLeftTop(int Left, int Top)	{ if (Left>=0) m_ClipLeft = Left;
															if (Top>=0) m_ClipTop = Top; }

	inline void		SetClipRight(int Right)			{ if (Right<=m_Width) m_ClipRight = Right; }
	inline void		SetClipBottom(int Bottom)		{ if (Bottom<=m_Height) m_ClipBottom = Bottom; }
	inline void		SetClipRightBottom(int Right, int Bottom)	{ if (Right<=m_Width) m_ClipRight = Right;
														if (Bottom<=m_Height) m_ClipBottom = Bottom; }

	inline void		SetClip(RECT* pRect)			{ SetClipLeftTop(pRect->left, pRect->top); SetClipRightBottom(pRect->right, pRect->bottom); }
	inline void		SetClipNULL()					{ m_ClipLeft=0; m_ClipTop=0; m_ClipRight=m_Width; m_ClipBottom=m_Height; }

	inline int		GetClipRight() const			{ return m_ClipRight; } // no const...
	inline int		GetClipBottom() const			{ return m_ClipBottom; } // no const...
	inline int		GetClipLeft() const				{ return m_ClipLeft; } // no const...
	inline int		GetClipTop() const				{ return m_ClipTop; } // no const...



protected:
    SurfacePixels m_ddsd;
    int m_Width = 0;
    int m_Height = 0;
    int m_ClipLeft = 0, m_ClipTop = 0, m_ClipRight = 0, m_ClipBottom = 0;
    bool m_bLock = false;

private:
    std::unique_ptr<Rgba32::Pixel[]> m_canvas;
    std::unique_ptr<Art4::Sample[]> m_materials;
    int terrainX=0, terrainY=0;
    void Reset();
    bool CopyBitmap(HBITMAP bitmap);
    void DrawPixels(const RECT& destination, const CPixelSurface& source, const RECT& sourceRect, bool useColorKey);

    HDC m_dc = nullptr;
    HBITMAP m_bitmap = nullptr;
    HGDIOBJ m_previousBitmap = nullptr;
    int m_savedDc = 0;
    bool m_hasColorKey = false;
    WORD m_colorKey = 0;
    static void (*s_GammaFunction)(void*, int, int);
};
