#pragma once
#include <cmath>

// The same affine transform serves the HUD, world projection and Win32 input.
// Negative logical coordinates are valid on a widescreen monitor.
struct DisplayViewport {
    float x=0, y=0, scale=1;
    static DisplayViewport fit(int w,int h,int canvasW,int canvasH,int percent=100) {
        float sx=float(w)/canvasW, sy=float(h)/canvasH;
        float s=(sx<sy?sx:sy)*(percent*.01f);
        return {(w-canvasW*s)*.5f,(h-canvasH*s)*.5f,s};
    }
    float logicalX(float px) const { return (px-x)/scale; }
    float logicalY(float py) const { return (py-y)/scale; }
    float pixelX(float px) const { return x+px*scale; }
    float pixelY(float py) const { return y+py*scale; }
};
