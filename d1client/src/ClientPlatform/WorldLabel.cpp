#include "WorldLabel.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstring>

namespace World3D {
bool RasterizeName(const std::string& text,int& width,int& height,std::vector<unsigned char>& rgba) {
    if(text.empty() || text.size()>256) return false;
    wchar_t label[256];
    int count=MultiByteToWideChar(936,0,text.data(),int(text.size()),label,256);
    if(!count) return false;
    HDC dc=CreateCompatibleDC(nullptr);
    if(!dc) return false;
    HFONT font=CreateFontW(-29,0,0,0,FW_SEMIBOLD,FALSE,FALSE,FALSE,GB2312_CHARSET,
        OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,DEFAULT_PITCH,L"Microsoft YaHei");
    auto old=SelectObject(dc,font);
    SIZE extent{};
    GetTextExtentPoint32W(dc,label,count,&extent);
    width=extent.cx+4; height=extent.cy+2;
    BITMAPINFO info{};
    auto& header=info.bmiHeader;
    header.biSize=sizeof(header);
    header.biWidth=width; header.biHeight=-height;
    header.biPlanes=1; header.biBitCount=32;
    void* bytes=nullptr;
    auto bitmap=CreateDIBSection(dc,&info,DIB_RGB_COLORS,&bytes,nullptr,0);
    bool ok=false;
    if(bitmap && bytes) {
        auto previous=SelectObject(dc,bitmap);
        std::memset(bytes,0,width*height*4);
        SetBkMode(dc,TRANSPARENT);
        SetTextColor(dc,RGB(255,255,255));
        ok=TextOutW(dc,2,1,label,count)!=0;
        GdiFlush();
        rgba.resize(width*height*4);
        for(size_t i=0;i<rgba.size();i+=4) {
            rgba[i]=rgba[i+1]=rgba[i+2]=255;
            rgba[i+3]=static_cast<unsigned char*>(bytes)[i];
        }
        SelectObject(dc,previous);
    }
    if(bitmap) DeleteObject(bitmap);
    SelectObject(dc,old);
    if(font) DeleteObject(font);
    DeleteDC(dc);
    return ok;
}
}
