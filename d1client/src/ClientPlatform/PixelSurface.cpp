#include "PixelSurface.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <vector>

namespace {

struct Bitmap565
{
    BITMAPINFOHEADER header{};
    DWORD masks[3]{0xf800, 0x07e0, 0x001f};

    Bitmap565(int width, int height)
    {
        header.biSize = sizeof(header);
        header.biWidth = width;
        header.biHeight = -height;
        header.biPlanes = 1;
        header.biBitCount = 16;
        header.biCompression = BI_BITFIELDS;
        header.biSizeImage = ((width * 2 + 3) & ~3) * height;
    }
};

HBITMAP LoadBitmapImage(LPCSTR filename)
{
    HBITMAP image = static_cast<HBITMAP>(LoadImageA(GetModuleHandle(nullptr), filename,
        IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION));
    if (!image)
        image = static_cast<HBITMAP>(LoadImageA(nullptr, filename, IMAGE_BITMAP, 0, 0,
            LR_LOADFROMFILE | LR_CREATEDIBSECTION));
    return image;
}

}

CPixelSurface::~CPixelSurface() { Reset(); }

void CPixelSurface::Reset()
{
    if (m_backSurface == this)
        m_backSurface = nullptr;
    if (m_dc)
    {
        if (m_savedDc)
            ReleaseDC(m_dc);
        if (m_previousBitmap)
            SelectObject(m_dc, m_previousBitmap);
        DeleteDC(m_dc);
    }
    if (m_bitmap)
        DeleteObject(m_bitmap);
    m_bitmap = nullptr;
    m_canvas.reset();
    m_materials.reset();
    terrainX=terrainY=0;
    m_dc = nullptr;
    m_previousBitmap = nullptr;
    m_ddsd = {};
    m_bLock = false;
    m_hasColorKey = false;
    m_Width = m_Height = 0;
    SetClipNULL();
}

bool CPixelSurface::InitOffsurface(int width, int height)
{
    if (width <= 0 || height <= 0 || width > 16384 || height > 16384)
        return false;

    Bitmap565 info(width, height);
    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc)
        return false;
    void* pixels = nullptr;
    HBITMAP bitmap = CreateDIBSection(dc, reinterpret_cast<BITMAPINFO*>(&info), DIB_RGB_COLORS,
        &pixels, nullptr, 0);
    if (!bitmap)
    {
        DeleteDC(dc);
        return false;
    }
    HGDIOBJ oldBitmap = SelectObject(dc, bitmap);
    if (!oldBitmap || oldBitmap == HGDI_ERROR)
    {
        DeleteObject(bitmap);
        DeleteDC(dc);
        return false;
    }

    Reset();
    m_dc = dc;
    m_bitmap = bitmap;
    m_previousBitmap = oldBitmap;
    m_Width = width;
    m_Height = height;
    m_ddsd = {pixels, (width * 2 + 3) & ~3, static_cast<DWORD>(width), static_cast<DWORD>(height)};
    SetClipNULL();
    return true;
}

bool CPixelSurface::InitBacksurface()
{
    if (!InitOffsurface(GetScreenWidth(), GetScreenHeight()))
        return false;
    m_backSurface = this;
    return true;
}

Rgba32::Pixel* CPixelSurface::Canvas32()
{
    if (!m_bitmap) return nullptr;
    if (!m_canvas)
        m_canvas.reset(new Rgba32::Pixel[size_t(m_Width) * m_Height]{});
    return m_canvas.get();
}

Art4::Sample* CPixelSurface::Materials()
{
    if (!m_bitmap) return nullptr;
    if (!m_materials)
        m_materials.reset(new Art4::Sample[size_t(m_Width)*m_Height]{});
    return m_materials.get();
}

const Rgba32::Pixel* CPixelSurface::Resolve32()
{
    auto* canvas = Canvas32();
    if (!canvas) return nullptr;
    const auto* mirror = static_cast<const WORD*>(m_ddsd.lpSurface);
    for (int y = 0; y < m_Height; ++y)
    {
        for (int x = 0; x < m_Width; ++x)
        {
            if (m_materials && Rgba32::pack(canvas[x])!=mirror[x])
                m_materials[y*m_Width+x]={};
            canvas[x] = Rgba32::resolve(canvas[x], mirror[x]);
        }
        canvas += m_Width;
        mirror += m_ddsd.lPitch / sizeof(WORD);
    }
    return m_canvas.get();
}

bool CPixelSurface::InitFromBMP(LPCSTR filename)
{
    HBITMAP image = LoadBitmapImage(filename);
    if (!image)
        return false;
    BITMAP dimensions{};
    const bool loaded = GetObject(image, sizeof(dimensions), &dimensions) &&
        InitOffsurface(dimensions.bmWidth, dimensions.bmHeight) && CopyBitmap(image);
    DeleteObject(image);
    return loaded;
}

bool CPixelSurface::ReLoadBMP(LPCSTR filename)
{
    HBITMAP image = LoadBitmapImage(filename);
    if (!image)
        return false;
    const bool loaded = CopyBitmap(image);
    DeleteObject(image);
    return loaded;
}

bool CPixelSurface::CopyBitmap(HBITMAP image)
{
    BITMAP dimensions{};
    if (!m_dc || !GetObject(image, sizeof(dimensions), &dimensions))
        return false;
    HDC sourceDc = CreateCompatibleDC(m_dc);
    if (!sourceDc)
        return false;
    HGDIOBJ oldBitmap = SelectObject(sourceDc, image);
    const bool copied = oldBitmap && oldBitmap != HGDI_ERROR &&
        StretchBlt(m_dc, 0, 0, m_Width, m_Height, sourceDc, 0, 0,
            dimensions.bmWidth, dimensions.bmHeight, SRCCOPY);
    GdiFlush();
    m_canvas.reset();
    m_materials.reset();
    if (oldBitmap && oldBitmap != HGDI_ERROR)
        SelectObject(sourceDc, oldBitmap);
    DeleteDC(sourceDc);
    return copied;
}

HRESULT CPixelSurface::GetDC(HDC* dc)
{
    if (!dc || !m_dc || m_bLock || m_savedDc)
        return E_FAIL;
    m_savedDc = SaveDC(m_dc);
    if (!m_savedDc)
        return E_FAIL;
    *dc = m_dc;
    return S_OK;
}

HRESULT CPixelSurface::ReleaseDC(HDC dc)
{
    if (!m_savedDc || dc != m_dc)
        return E_FAIL;
    GdiFlush();
    RestoreDC(m_dc, m_savedDc);
    m_savedDc = 0;
    return S_OK;
}

bool CPixelSurface::Lock()
{
    if (!m_bitmap || m_savedDc)
        return false;
    m_bLock = true;
    return true;
}

bool CPixelSurface::Unlock()
{
    m_bLock = false;
    return m_bitmap != nullptr;
}

void CPixelSurface::LockW(WORD*& pixels, WORD& pitch)
{
    const bool locked = Lock();
    pixels = locked ? static_cast<WORD*>(m_ddsd.lpSurface) : nullptr;
    pitch = locked ? static_cast<WORD>(m_ddsd.lPitch) : 0;
}

void CPixelSurface::SetTransparency(DWORD color)
{
    m_hasColorKey = true;
    m_colorKey = static_cast<WORD>(color);
}

void CPixelSurface::FillSurface(WORD color)
{
    RECT bounds{0, 0, m_Width, m_Height};
    FillRect(&bounds, color);
}

void CPixelSurface::FillRect(Rect* rectangle, WORD color)
{
    RECT bounds{rectangle->left, rectangle->top, rectangle->right, rectangle->bottom};
    FillRect(&bounds, color);
}

void CPixelSurface::FillRect(RECT* rectangle, WORD color)
{
    if (!m_bitmap)
        return;
    RECT bounds{0, 0, m_Width, m_Height};
    RECT area{};
    if (!IntersectRect(&area, rectangle, &bounds))
        return;
    const int stride = m_ddsd.lPitch / sizeof(WORD);
    auto* pixels = static_cast<WORD*>(m_ddsd.lpSurface);
    for (long y = area.top; y < area.bottom; ++y)
    {
        std::fill_n(pixels + y * stride + area.left, area.right - area.left, color);
        if (m_materials)
            std::fill_n(m_materials.get()+y*m_Width+area.left,area.right-area.left,Art4::Sample{});
        if (m_canvas)
            std::fill_n(m_canvas.get() + y * m_Width + area.left, area.right - area.left,
                        Rgba32::expand(color));
    }
}

void CPixelSurface::Blt(POINT* point, CPixelSurface* source, RECT* sourceRect)
{
    RECT dest{point->x, point->y, point->x + sourceRect->right - sourceRect->left,
        point->y + sourceRect->bottom - sourceRect->top};
    DrawPixels(dest, *source, *sourceRect, true);
}

void CPixelSurface::BltNoColorkey(POINT* point, CPixelSurface* source, RECT* sourceRect)
{
    RECT dest{point->x, point->y, point->x + sourceRect->right - sourceRect->left,
        point->y + sourceRect->bottom - sourceRect->top};
    DrawPixels(dest, *source, *sourceRect, false);
}

void CPixelSurface::Blt(RECT* destination, CPixelSurface* source, RECT* sourceRect)
{
    DrawPixels(*destination, *source, *sourceRect, true);
}

void CPixelSurface::DrawPixels(const RECT& dest, const CPixelSurface& source, const RECT& src, bool useColorKey)
{
    if (!m_bitmap || !source.m_bitmap || IsRectEmpty(&src) || IsRectEmpty(&dest))
        return;
    RECT bounds{m_ClipLeft, m_ClipTop, m_ClipRight, m_ClipBottom};
    RECT area{};
    if (!IntersectRect(&area, &dest, &bounds))
        return;

    const int stride = m_ddsd.lPitch / sizeof(WORD);
    const int sourceStride = source.m_ddsd.lPitch / sizeof(WORD);
    auto* pixels = static_cast<WORD*>(m_ddsd.lpSurface);
    auto* start = static_cast<const WORD*>(source.m_ddsd.lpSurface);
    const auto sourceWidth = src.right - src.left;
    const auto sourceHeight = src.bottom - src.top;
    const auto width = dest.right - dest.left;
    const auto height = dest.bottom - dest.top;
    const bool keyed = useColorKey && source.m_hasColorKey;
    const auto* mask = source.m_materials.get();
    auto* dstMask = mask || m_materials ? Materials() : nullptr;
    const auto* rgba = source.m_canvas.get();
    auto* target = rgba || m_canvas ? Canvas32() : nullptr;

    if (width == sourceWidth && height == sourceHeight && !keyed)
    {
        RECT sourceBounds{dest.left - src.left, dest.top - src.top,
            dest.left - src.left + source.m_Width, dest.top - src.top + source.m_Height};
        if (!IntersectRect(&area, &area, &sourceBounds))
            return;
        const auto count = (area.right - area.left) * sizeof(WORD);
        const bool reverse = this == &source && dest.top > src.top;
        for (long row = 0; row < area.bottom - area.top; ++row)
        {
            const long y = reverse ? area.bottom - 1 - row : area.top + row;
            if (dstMask)
            {
                auto* dst=dstMask+y*m_Width+area.left;
                if (mask)
                    std::memmove(dst,mask+(src.top+y-dest.top)*source.m_Width+
                        src.left+area.left-dest.left,(area.right-area.left)*sizeof(*mask));
                else std::fill_n(dst,area.right-area.left,Art4::Sample{});
            }
            if (target)
            {
                auto* dest32 = target + y * m_Width + area.left;
                if (rgba)
                    std::memmove(dest32, rgba + (src.top + y - dest.top) * source.m_Width +
                        src.left + area.left - dest.left, (area.right - area.left) * sizeof(*rgba));
                else
                    std::fill_n(dest32, area.right - area.left, Rgba32::Pixel{});
            }
            std::memmove(pixels + y * stride + area.left,
                start + (src.top + y - dest.top) * sourceStride + src.left + area.left - dest.left, count);
        }
        return;
    }

    std::vector<WORD> original;
    std::vector<Rgba32::Pixel> original32;
    std::vector<Art4::Sample> originalMask;
    if (this == &source)
    {
        if (mask)
        {
            originalMask.assign(mask,mask+m_Width*m_Height);
            mask=originalMask.data();
        }
        original.assign(start, start + sourceStride * source.m_Height);
        start = original.data();
        if (rgba)
        {
            original32.assign(rgba, rgba + m_Width * m_Height);
            rgba = original32.data();
        }
    }
    for (long y = area.top; y < area.bottom; ++y)
    {
        const long sy = src.top + static_cast<long>(static_cast<long long>(y - dest.top) * sourceHeight / height);
        if (sy < 0 || sy >= source.m_Height)
            continue;
        for (long x = area.left; x < area.right; ++x)
        {
            const long sx = src.left + static_cast<long>(static_cast<long long>(x - dest.left) * sourceWidth / width);
            if (sx < 0 || sx >= source.m_Width)
                continue;
            const WORD color = start[sy * sourceStride + sx];
            if (!keyed || color != source.m_colorKey)
            {
                pixels[y * stride + x] = color;
                if (dstMask)
                    dstMask[y*m_Width+x]=mask ? mask[sy*source.m_Width+sx] : Art4::Sample{};
                if (target)
                    target[y * m_Width + x] = rgba ? rgba[sy * source.m_Width + sx] : Rgba32::expand(color);
            }
        }
    }
}

void CPixelSurface::GDI_Text(int x, int y, const char* text, COLORREF foreground, COLORREF background, bool transparent)
{
    HDC dc = nullptr;
    if (!text || FAILED(GetDC(&dc)))
        return;
    SetTextColor(dc, foreground);
    SetBkMode(dc, transparent ? TRANSPARENT : OPAQUE);
    SetBkColor(dc, background);
    TextOutA(dc, x, y, text, static_cast<int>(std::strlen(text)));
    ReleaseDC(dc);
}

void CPixelSurface::ShowFPS(int x, int y, COLORREF foreground, COLORREF background)
{
    static DWORD firstTick = GetTickCount();
    static unsigned frames = 0, fps = 0;
    ++frames;
    const DWORD now = GetTickCount();
    if (now - firstTick >= 1000)
    {
        fps = frames * 1000 / (now - firstTick);
        frames = 0;
        firstTick = now;
    }
    char buffer[32];
    std::snprintf(buffer, sizeof(buffer), "FPS = %3u", fps);
    GDI_Text(x, y, buffer, foreground, background, false);
}

bool CPixelSurface::SaveToBMP(const char* filename)
{
    if (!m_bitmap)
        return false;
    const auto* frame = Resolve32();
    BITMAPINFOHEADER info{};
    info.biSize = sizeof(info);
    info.biWidth = m_Width;
    info.biHeight = -m_Height;
    info.biPlanes = 1;
    info.biBitCount = 32;
    info.biCompression = BI_RGB;
    info.biSizeImage = m_Width * m_Height * 4;
    std::vector<Rgba32::Pixel> bgra(frame, frame + m_Width * m_Height);
    for (auto& pixel : bgra) std::swap(pixel.r, pixel.b);
    BITMAPFILEHEADER fileHeader{};
    fileHeader.bfType = 0x4d42;
    fileHeader.bfOffBits = sizeof(fileHeader) + sizeof(info);
    fileHeader.bfSize = fileHeader.bfOffBits + info.biSizeImage;
    FILE* file = nullptr;
    if (fopen_s(&file, filename, "wb") != 0)
        return false;
    const bool written = std::fwrite(&fileHeader, sizeof(fileHeader), 1, file) == 1 &&
        std::fwrite(&info, sizeof(info), 1, file) == 1 &&
        std::fwrite(bgra.data(), info.biSizeImage, 1, file) == 1;
    return std::fclose(file) == 0 && written;
}
