#pragma once
#include <algorithm>
#include <cmath>
#include <vector>
#include "DisplayViewport.h"

namespace World3D {
// Coordinates here belong to the logical HUD. On a wide monitor they also
// extend to the left and right of the legacy 4:3 canvas.
struct PlateRect {
    int x,y,w,h;
    int center() const { return x+w/2; }
    bool overlaps(const PlateRect& other) const {
        return x < other.x+other.w && x+w > other.x && y < other.y+other.h && y+h > other.y;
    }
};
class PlateLayout {
    int left,top,right,bottom;
    std::vector<PlateRect> occupied;
public:
    PlateLayout(DisplayViewport v,int pixelsX,int pixelsY,int w,int h)
        : left(int(std::ceil(v.logicalX(0)))+3),top(int(std::ceil(v.logicalY(0)))+3),
          right(int(std::floor(v.logicalX(float(pixelsX))))-3),
          bottom(int(std::floor(v.logicalY(float(pixelsY))))-3) {
        // Status, minimap, chat and skill panel are composited *after* 3D.
        occupied.reserve(32);
        reserve({0,0,218,96});
        // Reserve the full height of the original top shortcut strip even
        // when an individual tribe only shows a slim progress indicator.
        reserve({w/2-140,0,280,32});
        reserve({0,h-168,38,45});
        reserve({w-252,0,252,58});
        reserve({w-212,58,212,78});
        reserve({0,h-124,w,124});
        reserve({w-176,h-174,176,174});
    }
    void reserve(PlateRect area) { occupied.push_back(area); }
    bool place(int anchorX,int anchorY,int w,int h,PlateRect& out) {
        if(w>right-left || h>bottom-top || anchorY<top-8 || anchorY>bottom+54) return false;
        const int x=std::max(left,std::min(anchorX-w/2,right-w));
        const int y=std::max(top,std::min(anchorY-h,bottom-h));
        if(std::abs(x+w/2-anchorX)>w/2+6) return false;
        // Prefer a short lift to a sideways jump. Don't detach a caption
        // from its owner just to fit another row into a dense crowd.
        for(int lift:{0,h+1,2*h+2}) {
            if(y-lift<top) break;
            for(int side:{0,-1,1}) {
                int dx=side*std::min(30,w/3);
                PlateRect r{std::max(left,std::min(x+dx,right-w)),y-lift,w,h};
                if(std::abs(r.center()-anchorX)>w/2+6) continue;
                if(std::none_of(occupied.begin(),occupied.end(),[&](PlateRect b){return r.overlaps(b);})) {
                    reserve(r);
                    out=r;
                    return true;
                }
            }
        }
        return false;
    }
};
}
