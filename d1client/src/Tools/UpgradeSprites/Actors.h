#pragma once

#include "SpriteLib/Frame32.h"
#include "ClientPlatform/Art4.h"
#include <stdexcept>
#include <filesystem>
#include <fstream>
#include <algorithm>
#include <string>
#include <vector>

namespace Art4 {

// The original animation pack is the authority for facing and body part.
// Never infer facing from an ISPK record number, even for repeated poses.
struct Pose
{
    int hero=-1, facing=0, cx=0, cy=0;
    enum Part { Full, Head, Chest } part=Full;
};
using Poses=std::vector<Pose>;

inline Pose character(const std::string& file,int type)
{
    Pose p;
    if (file=="vampire.ispk" && type>=2) p.hero=4+type%2;
    else if (file=="acvampireman.ispk" && !type) p.hero=4;
    else if (file=="acvampirewoman.ispk" && !type) p.hero=5;
    else if ((file=="ousters.ispk" && type>=1 && type<=3) ||
             (file=="acousters.ispk" && type==1)) p.hero=3;
    else if (file=="creature.ispk" && !type) p.hero=0;
    else if (file=="addon.ispk")
    {
        p.hero=type<25 ? 1 : 2;
        const int t=type%25;
        if (t==0 || (t>=11 && t<=14)) p.part=Pose::Head;
        else if (t==1 || t==15 || t==20 || t==22) p.part=Pose::Chest;
        else p.hero=-1;
    }
    else if (file=="addonman.ispk" || file=="addonwoman.ispk")
    {
        p.hero=file=="addonman.ispk" ? 1 : 2;
        if (type>=10 && type<=16 && type!=13) p.part=Pose::Head;
        else if (type>=17 && type%2) p.part=Pose::Chest;
        else p.hero=-1;
    }
    else if ((file=="acslayerman.ispk" || file=="acslayerwoman.ispk") && type<2)
    {
        p.hero=file=="acslayerman.ispk" ? 1 : 2;
        if (type) p.part=Pose::Head;
    }
    return p;
}

inline Poses poses(std::filesystem::path path,const std::string& file,unsigned n)
{
    if (file.find(".ispk")==std::string::npos) return {};
    std::ifstream f(path.replace_extension(".cfpk"),std::ios::binary);
    if (!f) return {};
    Poses table(n);
    auto read=[&](int bytes)
    {
        int v=0;
        if (!f.read(reinterpret_cast<char*>(&v),bytes))
            throw std::runtime_error("invalid action table for "+file);
        return v;
    };
    int types=read(2);
    for (int t=0;t<types;++t)
    {
        const auto actor=character(file,t);
        int actions=read(1);
        for (int a=0;a<actions;++a)
        {
            int dirs=read(1);
            for (int d=0;d<dirs;++d)
            {
                int frames=read(2);
                for (int j=0;j<frames;++j)
                {
                    unsigned index=read(2);
                    int cx=short(read(2)),cy=short(read(2));
                    if (index>=n || actor.hero<0 || d>=8 || table[index].hero>=0) continue;
                    table[index]=actor;
                    table[index].facing=d;
                    table[index].cx=cx;
                    table[index].cy=cy;
                }
            }
        }
    }
    return table;
}

// Locate the head within the current layer, not the union of the character,
// its equipment, shadow and effects. Skip ambiguous poses (e.g. prone).
inline bool registerPose(const Pose& p,int w,int h,std::vector<Byte>& mask)
{
    if (p.hero<0 || p.cy>-40 || p.cy<-80 || w<5 || w>130 || h<6) return false;
    const int n=w*h;
    int x0=0,y0=0,count=0;
    const bool chest=p.part==Pose::Chest;
    for (int y=0;y<(std::min)(h,8) && count<4;++y)
    {
        int l=0,r=w-1;
        while (l<=r && !mask[y*w+l]) ++l;
        while (r>=l && !mask[y*w+r]) --r;
        if (r-l<2 || r-l>13) continue;
        if (!count) y0=y;
        if (count && std::abs((r+l+1)/2-x0/count)>3) break;
        x0+=(l+r+1)/2;
        ++count;
    }
    if (!chest && count<2) return false;
    x0=count ? (x0+count/2)/count : 24-p.cx;
    if (std::abs(p.cx+x0-24)>18) return false;
    if (chest) y0=-4;
    int mid=0,total=0;
    for (int y=y0+14;y<(std::min)(h,y0+23);++y)
        for (int x=0;x<w;++x)
            if (mask[y*w+x] && std::abs(x-x0)<15) { mid+=x; ++total; }
    const int chestX=total ? (mid+total/2)/total : x0;
    const int id=p.hero*8+p.facing;
    mask[n]=Byte(x0); mask[n+1]=Byte(y0+16); mask[n+2]=Byte(chestX);
    for (int y=0;y<h;++y)
    {
        int dy=y-y0;
        if (dy<0 || dy>=35) continue;
        for (int x=0;x<w;++x)
        {
            auto& m=mask[y*w+x];
            if (!m) continue;
            if (!chest && dy<13 && x>=x0-6 && x<x0+6) m=Byte(Head+id);
            else if (p.part!=Pose::Head && total>=40 && dy>=10 && std::abs(x-chestX)<13)
                m=Byte(Chest+id);
            else if (dy<17 && (p.part==Pose::Head || p.hero==3)) m=Skin;
        }
    }
    return true;
}

} // namespace Art4
