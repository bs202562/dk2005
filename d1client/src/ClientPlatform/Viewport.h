#pragma once

namespace ClientPlatform {
struct Viewport
{
    int x, y, w, h;

    // Rendering and both mouse paths must agree even on odd-sized windows.
    static Viewport fit(int clientW, int clientH, int logicalW, int logicalH)
    {
        if (clientW<=0 || clientH<=0 || logicalW<=0 || logicalH<=0) return {0,0,1,1};
        int w=clientW, h=clientH;
        if (clientW*logicalH>clientH*logicalW) w=clientH*logicalW/logicalH;
        else h=clientW*logicalH/logicalW;
        if (w<1) w=1;
        if (h<1) h=1;
        return {(clientW-w)/2,(clientH-h)/2,w,h};
    }
};
}
