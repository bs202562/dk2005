#include "World3D.h"
#include "DisplayViewport.h"
#include "WorldPlates.h"
#include "ClientLib/Managers/SkillTimer.h"
#include "WalkMotion.h"
#include "RaylibSpriteSource.h"
#include <raylib.h>
#include <algorithm>
#include <array>
#include <cstdio>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <unordered_map>
using namespace World3D;
namespace {
SpriteSource pack,images;
bool objectPixels(unsigned id,int& w,int& h,std::vector<unsigned short>& raw) {
    if(id>=unsigned(images.Count())) return false;
    w=h=-1;
    return images.Read(id,w,h,raw) || (w==0 && h==0);
}
unsigned long long cells=0,objects=0,effects=0,shadows=0;
LayoutStats totals;
std::ofstream report;
std::string gallery;

using Pixels=std::array<unsigned short,48*24>;
std::unordered_map<unsigned,Pixels> loaded;
int missing=0,portalRecords=0,reliefMaps=0,flatPortals=0;
float steepest=0;
bool bonusIcons() {
    SpriteSource icons;
    std::ifstream in("Data/Info/zh-CN/Skill.inf",std::ios::binary);
    if(!icons.Open("Data/Ui/spk/SkillIcon.spk")) return false;
    auto number = [&] {
        unsigned value=0;
        in.read(reinterpret_cast<char*>(&value),4);
        return value;
    };
    auto name = [&] {
        unsigned size=number();
        if(size>1024) { in.setstate(std::ios::failbit); return std::string(); }
        std::string text(size,'\0');
        in.read(text.data(),size);
        return text;
    };
    if(number()!=400) return false;
    int seen=0;
    for(int id=0;id<400;++id) {
        auto key=name(), localized=name();
        unsigned char info[21]{};
        in.read(reinterpret_cast<char*>(info),sizeof(info));
        unsigned count=number();
        if(!in || count>400) return false;
        in.ignore(count*2);
        if(!in || in.eof()) return false;
        if(id<373 || (id>384 && id<388)) continue;
        int icon=info[12]+256*info[13];
        if(key.find(id<388?"Blood Bible ":"M-03-")!=0 || localized.empty() ||
           !info[18] || icon!=(id<388?230+id-373:342+id-388)) return false;
        std::vector<unsigned short> pixels;
        int w,h;
        if(!icons.Read(icon,w,h,pixels) || w<=0 || h<=0 ||
           std::none_of(pixels.begin(),pixels.end(),[](unsigned short p){return p!=0;})) return false;
        ++seen;
    }
    std::printf("localized_passive_icons=%d\n",seen);
    return seen==24 && in.peek()==EOF;
}
bool loadingPages(const char* path,int expectedWidth,int expectedHeight) {
    SpriteSource pages;
    if(!pages.Open(path) || !pages.Count() || pages.Count()%2) return false;
    for(int i=0;i<pages.Count();i++) {
        std::vector<unsigned short> pixels;
        int w,h;
        if(!pages.Read(i,w,h,pixels) || w!=expectedWidth || h!=expectedHeight ||
            pixels.size()!=size_t(w*h)) return false;
        if(std::none_of(pixels.begin(),pixels.end(),[](unsigned short p){return p!=0;})) return false;
    }
    std::printf("%s frame_pairs=%d\n",path,pages.Count()/2);
    return true;
}
bool readTile(unsigned n,unsigned short* out) {
    if(n==65535) return false;
    auto found=loaded.find(n);
    if(found==loaded.end()) {
        std::vector<unsigned short> raw;
        int w,h;
        if(!pack.Read(n,w,h,raw) || w!=48 || h!=24) { ++missing; return false; }
        Pixels tile;
        std::copy(raw.begin(),raw.end(),tile.begin());
        found=loaded.emplace(n,tile).first;
    }
    std::copy(found->second.begin(),found->second.end(),out);
    return true;
}
constexpr int width=800,height=600,stride=width+2;
std::vector<unsigned short> frame(stride*height,0xbeef);

bool saveFrame(const std::string& path) {
    std::vector<unsigned short> pixels(width*height);
    for(int row=0;row<height;row++)
        std::copy_n(frame.data()+row*stride,width,pixels.data()+row*width);
    Image im{pixels.data(),width,height,1,PIXELFORMAT_UNCOMPRESSED_R5G6B5};
    return ExportImage(im,path.c_str());
}
#include "MapReview.inl"
bool zone(const std::filesystem::path& file,int race) {
    Invalidate();
    auto& s=Current();
    std::ifstream in(file,std::ios::binary);
    // MAP_2000_05_10 with empty local title/description fields.
    char header[46];
    if(!in.read(header,sizeof(header)) || std::memcmp(header+4,"=MAP_2000_05_10=",16)) return false;
    auto word=[&](int offset){unsigned short value;std::memcpy(&value,header+offset,2);return value;};
    s.zone=word(20); s.width=word(42); s.height=word(44);
    if(!s.width || !s.height || s.width>1024 || s.height>1024) return false;
    s.cells.resize(s.width*s.height);
    s.tilePixels=readTile;
    Actor a;
    a.id=1; a.kind=Kind(race%3); a.direction=7; a.female=true;
    int best=0x7fffffff;
    for(int z=0;z<s.height;z++) for(int x=0;x<s.width;x++) {
        auto& c=s.cells[z*s.width+x];
        in.read(reinterpret_cast<char*>(&c.image),2);
        int flags=in.get();
        if(in.get()<0) return false;
        c.block=flags&7;
        int dx=s.width/2-x,dz=s.height/2-z;
        if(!(flags&2) && dx*dx+dz*dz<best) { best=dx*dx+dz*dz; a.x=float(x);a.z=float(z); }
    }
    // Independent MAP reader. Match MZone's variable record layout,
    // including sector incidence lists and the extra animation payload.
    s.objectPixels=objectPixels;
    unsigned count;
    if(!in.read((char*)&count,4) || count>1000000) return false;
    int shadowCount=0,portalStart=portalRecords;
    for(unsigned i=0;i<count;i++) {
        unsigned char bytes[28];
        if(!in.read((char*)bytes,28) || bytes[0]!=bytes[1]) return false;
        auto u16=[&](int n){return int(bytes[n])+int(bytes[n+1])*256;};
        auto i32=[&](int n){int v;std::memcpy(&v,bytes+n,4);return v;};
        int type=bytes[0];
        if(type==3) s.objects.push_back({unsigned(i32(2)),unsigned(u16(14)),unsigned(i32(10)),i32(16),i32(20),u16(24),u16(6)});
        else if(type==4) ++shadowCount;
        else if(type==5) {
            unsigned char extra[19];
            if(!in.read((char*)extra,19)) return false;
            s.effects.push_back({i32(16),i32(20),u16(24),extra[0]+256*extra[1],extra[3]});
        } else return false;
        unsigned short sectors;
        if(!in.read((char*)&sectors,2) || !in.ignore(sectors*4)) return false;
    }
    std::vector<std::pair<int,int>> portals;
    auto info=file;
    std::ifstream mip(info.replace_extension(".mip"),std::ios::binary);
    if(mip) {
        unsigned short dims[2];
        unsigned count;
        if(!mip.read((char*)dims,4) || !mip.read((char*)&count,4) || count>65536) return false;
        if(dims[0]!=s.width || dims[1]!=s.height) return false;
        for(unsigned i=0;i<count;i++) {
            ++portalRecords;
            int type=mip.get();
            int n=type==3?mip.get():1;
            unsigned char rect[4];
            if(n<0 || !mip.ignore(2*n).read((char*)rect,4)) return false;
            if(rect[0]<s.width && rect[1]<s.height) portals.emplace_back(rect[0],rect[1]);
            for(int z=rect[1];z<=rect[3] && z<s.height;z++)
                for(int x=rect[0];x<=rect[2] && x<s.width;x++)
                    s.cells[z*s.width+x].portal=true;
        }
    }
    if(best==0x7fffffff) {a.x=s.width/2.f;a.z=s.height/2.f;}
    // Read all referenced tiles, including those far from the camera.
    for(const auto& cell:s.cells) if(cell.image!=65535 && loaded.find(cell.image)==loaded.end()) {
        Pixels data;
        if(!readTile(cell.image,data.data())) return false;
    }
    const auto original=s.cells;
    s.actors.push_back(a);
    if(!Draw(frame.data(),stride*2,width,height)) return false;
    const auto& l=s.layout;
    if(l.missing || l.models+l.walls+l.surfaces+l.outside+l.empty!=int(s.objects.size())) {
        std::printf("layout mismatch %s missing=%d\n",file.string().c_str(),l.missing);
        return false;
    }
    if(original.size()!=s.cells.size()) return false;
    for(size_t i=0;i<original.size();i++) {
        const auto &c=s.cells[i], &r=original[i];
        if(r.image!=c.image || r.portal!=c.portal || r.block!=c.block) return false;
    }
    float low=0,high=0;
    for(int z=0;z<s.height;++z) for(int x=0;x<s.width;++x) {
        float a=GroundHeight(x-.5f,z-.5f),b=GroundHeight(x+.5f,z-.5f);
        float c=GroundHeight(x-.5f,z+.5f),d=GroundHeight(x+.5f,z+.5f);
        if(!std::isfinite(a+b+c+d) || std::abs(GroundHeight(x,z)-.5f*(b+c))>.0001f) return false;
        low=std::min({low,a,b,c,d});high=std::max({high,a,b,c,d});
        if(original[z*s.width+x].portal) {
            if(a || b || c || d) return false;
            ++flatPortals;
        }
        if(!(original[z*s.width+x].block&2))
            steepest=std::max({steepest,std::abs(a-b),std::abs(a-c),std::abs(b-d),std::abs(c-d)});
    }
    if(high-low>.05f) ++reliefMaps;
    if(!SurfacesLoaded() || !GarmentLoaded(Slayer) || !GarmentLoaded(Vampire) || !GarmentLoaded(Ousters)) return false;
    cells+=original.size(); objects+=s.objects.size();effects+=s.effects.size();shadows+=shadowCount;
    totals.models+=l.models;totals.surfaces+=l.surfaces;totals.walls+=l.walls;
    totals.empty+=l.empty;totals.outside+=l.outside;
    if(report.is_open()) {
        report<<file.filename().string()<<','<<s.zone<<','<<s.width<<','<<s.height<<','<<a.x<<','<<a.z
              <<','<<portalRecords-portalStart<<','<<s.objects.size()<<','<<l.surfaces<<','<<l.walls<<','
              <<l.models<<','<<l.empty<<','<<l.outside<<','<<s.effects.size()<<','<<shadowCount<<'\n';
        std::string stem=gallery+"/"+file.stem().string();
        if(!saveFrame(stem+".png") || !referenceView(s,stem) || !sampleViews(s,portals)) return false;
    }
    for(int y=0;y<height;y++) if(frame[y*stride+width]!=0xbeef) return false;
    return std::any_of(frame.begin()+1,frame.begin()+width*height,[](unsigned short c){return c!=frame[0] && c!=0xbeef;});
}
// Use real zones and the production renderer at two distances, with
// controlled actor poses for reproducible inspection outside a live account.
// Real map positions, including the narrow path from the local session.
bool occlusionCheck(const std::string& prefix) {
    // Use a solid panel with a controlled width, at two known positions.
    // The same projection must be clear in front, outlined behind it, and
    // only partly outlined where the actor peeks around the end of the wall.
    for(int race=0;race<3;race++) {
        int n[3]={},area[3]={},hidden[3]={};
        int winW=race==0?960:race==1?1280:1920;
        int winH=winW*9/16;
        SetWindowSize(winW,winH);
        ConfigureDisplay(race==0?80:100,100);
        for(int test=0;test<3;test++) {
            Invalidate();
            auto& s=Current();
            s.zone=1100;s.width=s.height=32;s.cells.resize(32*32);
            for(auto& t:s.cells) t.image=0;
            s.tilePixels=readTile;
            s.objectPixels=[](unsigned,int& w,int& h,std::vector<unsigned short>& data){
                w=7*48;h=312;data.assign(w*h,0xffff);return true;
            };
            Actor a;a.id=1;a.x=a.z=16;a.direction=7;a.kind=Kind(race);
            s.actors.push_back(a);
            int left=test==1?18:14;
            // x+z is constant along this panel. Only its left edge moves.
            if(test) s.objects.push_back({1,585,0xffffffffu,left*48+(test==1?16:0),7*24,36-left,2});
            if(!Draw(frame.data(),stride*2,width,height) || !SurfacesLoaded()) return false;
            auto f=ConsumeFrame(width,height);
            if(!f.texture) return false;
            Image im=LoadImageFromTexture({f.texture,f.width,f.height,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8});
            ImageFlipVertical(&im);
            Image mask=LoadImageFromTexture({HeroMaskTexture(),f.width,f.height,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8});
            ImageFlipVertical(&mask);
            auto colors=LoadImageColors(im);
            auto pixels=LoadImageColors(mask);
            if(!colors || !pixels) return false;
            for(int i=0;i<im.width*im.height;i++) {
                if(pixels[i].r>127) area[test]++;
                if(pixels[i].g<128) continue;
                hidden[test]++;
                if(!test && hidden[test]<=2) std::printf("clear mask pixel %d,%d\n",i%im.width,i/im.width);
                Color c=colors[i];
                if(c.r>=254 && std::abs(int(c.g)-217)<=1 && std::abs(int(c.b)-107)<=1) n[test]++;
            }
            UnloadImageColors(colors);UnloadImageColors(pixels);UnloadImage(mask);
            bool ok=prefix.empty() || ExportImage(im,(prefix+"-wall-"+std::to_string(race)+"-"+std::to_string(test)+".png").c_str());
            UnloadImage(im);
            if(!ok) return false;
        }
        std::printf("outline race=%d clear=%d partial=%d hidden=%d\n",race,n[0],n[1],n[2]);
        std::printf("mask=%d/%d %d/%d %d/%d\n",hidden[0],area[0],hidden[1],area[1],hidden[2],area[2]);
        if(n[0]>12 || n[1]<18 || n[2]<n[1]+25 || !area[0] ||
           hidden[0]>area[0]/100 || hidden[1]<=area[1]/6 || hidden[1]>=area[1]*5/6 ||
           hidden[2]<area[2]*99/100 || n[2]>=area[2]/4) return false;
    }
    return true;
}
// Coarse coverage checks catch accidental substitution by a different
// material. Skip the moving player and sky and allow lighting variation.
bool realmCheck() {
    bool ok=true;
    for(auto map:{"timore_se","Gdr_illusion_01","guild_army_1F","hexserius_Dungeon1F",
                  "Ousters_dungeon01","Gdr_lair_01","hell_garden_1f","slayers_training","bathory_dungeon_b1f",
                  "guild_army_4f","rasen_training","kali_cave","hell_garden_tower01"}) {
        if(!zone(std::string("Data/Map/")+map+".map",0)) return false;
        auto& s=Current();
        s.hour=14;
        if(s.zone==1100) {
            s.actors.front().x=99;
            s.actors.front().z=49;
        }
        if(!Draw(frame.data(),stride*2,width,height)) return false;
        int clipped=0,chalk=0,neutral=0,violet=0;
        int snow=0,red=0,teal=0,rock=0,hot=0,dark=0,total=0;
        for(int y=height/3;y<height*9/10;y++) for(int x=width/10;x<width*9/10;x++) {
            if(std::abs(x-width/2)<width/8 && std::abs(y-height/2)<height/5) continue;
            unsigned color=frame[y*stride+x];
            int r=color>>11,g=(color>>6)&31,b=color&31;
            clipped+=r==31 && g>=16;
            chalk+=r>=20 && g>16 && r>b+3;
            neutral+=r>=9 && std::abs(r-g)<3 && std::abs(g-b)<3;
            violet+=r>g+2 && b>g+1;
            snow+=r>=10 && b>=19 && b>r+2;
            red+=r>8 && r>2*g && r>2*b;
            teal+=g>r+2 && b>r;
            rock+=r>g && g>b && r>5;
            hot+=r>b+4 && r>9;
            dark+=b>g && b>r+2 && b<19;
            ++total;
        }
        bool match=false;
        switch(s.zone) {
        case 53:case 1410:match=snow>total/5;break;
        case 2001:match=red>total/8 && teal>total/40;break;
        case 1261:case 1321:match=rock>total/10;break;
        case 1412:match=dark>total/4 && snow<total/20;break;
        case 5000:match=hot>total/80;break;
        case 2004:match=chalk>total/150 && neutral>total/3;break;
        case 1008:case 1009:match=rock>total/25 && snow<total/10;break;
        case 5001:match=violet>total/10;break;
        case 1100:match=dark>total/5 && hot>total/80 && clipped<total/20;break;
        case 1001:match=snow<total/30 && red<total/40 && teal<total/10;break;
        }
        std::printf("material %s snow=%d red=%d teal=%d rock=%d hot=%d dark=%d clipped=%d chalk=%d neutral=%d violet=%d area=%d %s\n",
                    map,snow,red,teal,rock,hot,dark,clipped,chalk,neutral,violet,total,match?"ok":"failed");
        ok&=match;
    }
    return ok;
}
bool districts(const std::string& prefix) {
    struct View {const char* map;const char* label;int race,x,z;float yaw,pitch;};
    const View views[]={
        {"guild_cleric_4f","flight",0,12,9,58,-38},
        {"guild_army_4f","landing",0,8,12,0,0},
        {"guild_knight_4f","roof",2,12,9,-176,-8},
        {"hell_garden_tower01","dais",1,21,28,50,-9},
        {"rasen_training","rasen",1,64,64,0,0},
        {"kali_cave","kali",0,0,0,0,0},
        {"bathory_dungeon_b1f","vigil",1,97,47,0,0},
        {"bathory_dungeon_b1f","torch",0,99,49,-100,-30},
        {"bathory_dungeon_B2F","nave",1,0,0,72,-9},
        {"hexserius_Dungeon1F","ledge",0,56,55,0,0},
        {"hexserius_Dungeon2F","chasm",1,0,0,460,-12},
        {"octavus_Dungeon1F","mines",2,0,0,0,0},
        {"Ousters_dungeon01","grotto",2,65,65,0,0},
        {"timore_se","floe",1,128,128,0,0},
        {"timore_nw","winter",0,0,0,-130,-18},
        {"Gdr_illusion_01","glacier",1,69,78,0,0},
        {"Gdr_illusion_02","ice-pillars",0,0,0,330,-18},
        {"Gdr_lair_01","nocturne",2,81,99,0,0},
        {"guild_army_1F","supply",0,29,35,0,0},
        {"guild_knight_3F","order",1,29,35,95,-12},
        {"guild_cleric_2f","lodge",2,0,0,-110,-6},
        {"slayers_training","drill",0,0,0,0,-15},
        {"hell_garden_1f","cinder",1,90,99,0,-12},
        {"perona_nw","perona",0,0,0,0,0},
        {"Ousters_village","ridge",2,89,67,0,0},
        {"Ousters_village","pass",2,78,70,0,0},
        {"Ousters_village","ridge-back",2,89,67,310,-27},
        {"Ousters_village","mouth",2,43,109,-214,-36},
        {"LostTower_1F","tower",1,95,100,0,0},
        {"LostTower_1F","tower-back",1,95,100,352,-27},
        {"LostTower_2F","gallery",0,0,0,-90,-14},
        {"LustTower_1F","regent",1,95,100,-194,20},
        {"LustTower_2F","royal",2,95,100,140,24},
        {"Ousters_dungeon02","vault",2,68,68,0,0},
        {"icen_Dungeon3F","prison",0,64,64,0,0},
        {"bathory_dungeon_b1f","cellar",1,61,64,0,0},
        {"vampire_village","manor",1,28,71,-44,-25}
    };
    ConfigureDisplay(100,100);SetWindowSize(1280,720);
    float yaw=0,pitch=0;
    for(const auto& v:views) {
        Orbit(v.yaw-yaw,v.pitch-pitch);
        yaw=v.yaw; pitch=v.pitch;
        if(!zone(std::string("Data/Map/")+v.map+".map",v.race)) return false;
        auto& s=Current();
        auto& a=s.actors.front();
        if(v.x) { a.x=float(v.x);a.z=float(v.z); }
        a.female=v.race==2;
        a.direction=7;
        s.hour=14;
        if(!Draw(frame.data(),stride*2,width,height)) return false;
        Frame f=ConsumeFrame(width,height);
        if(!f.texture) return false;
        Image capture=LoadImageFromTexture({f.texture,f.width,f.height,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8});
        ImageFlipVertical(&capture);
        bool ok=ExportImage(capture,(prefix+"-"+v.label+".png").c_str());
        UnloadImage(capture);
        if(!ok) return false;
        std::printf("%s (%d,%d) %s\n",v.map,int(a.x),int(a.z),v.label);
    }
    return true;
}
bool artCheck(const std::string& prefix) {
    ConfigureDisplay(100,100);
    SetWindowSize(1280,720);
    const char* maps[]={"eslania_NW","vampire_village","Ousters_village"};
    const char* names[]={"slayer","vampire","ousters"};
    int starts[][2]={{101,164},{28,71},{26,76}};
    for(int i=0;i<3;++i) {
        if(!zone(std::string("Data/Map/")+maps[i]+".map",i)) return false;
        auto& s=Current();
        Actor& hero=s.actors.front();
        hero.female=i==2;
        hero.x=float(starts[i][0]);hero.z=float(starts[i][1]);
        hero.direction=3;hero.blade=i==0;
        s.hour=13;
        auto image=[&](const char* tag){
            if(!Draw(frame.data(),stride*2,width,height)) return false;
            Frame f=ConsumeFrame(width,height);
            if(!f.texture) return false;
            Image capture=LoadImageFromTexture({f.texture,f.width,f.height,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8});
            ImageFlipVertical(&capture);
            bool ok=ExportImage(capture,(prefix+"-"+names[i]+tag+".png").c_str());
            UnloadImage(capture);
            return ok;
        };
        if(!image("-terrain")) return false;
        Zoom(6);Orbit(0,-58);
        for(int j=0;j<24;j++) {
            if(!Draw(frame.data(),stride*2,width,height)) return false;
            ConsumeFrame(width,height);
        }
        if(!image("-armor")) return false;
        // A new ID starts at the requested direction without a turn blend.
        hero.direction=7;hero.id=101;
        if(!image("-mantle")) return false;
        hero.pose=Cast;hero.progress=.48f;hero.element=i==0?Flame:i==1?Blood:Frost;
        if(!image("-chant")) return false;
        Zoom(-6);Orbit(0,58);
        if(!zone(std::string("Data/Map/")+maps[i]+".map",i)) return false;
        Actor& anchor=s.actors.front();
        anchor.female=i==2;anchor.direction=3;
        anchor.x=float(starts[i][0]);anchor.z=float(starts[i][1]);
        s.hour=15;
        auto spawn=[&](Kind type,float x,float z,unsigned id,int style,int sprite) {
            Actor actor;
            actor.kind=type;actor.style=style;actor.sprite=sprite;
            actor.id=id;actor.x=x;actor.z=z;actor.direction=3;
            s.actors.push_back(actor);
        };
        float x=anchor.x,z=anchor.z;
        spawn(Citizen,x-2.3f,z+.5f,2,i==1?255:39,0);
        spawn(Beast,x+1.8f,z-1.8f,3,6,6);
        spawn(Beast,x-2.9f,z-3.4f,4,57,57);
        s.actors.back().flying=true;
        if(!image("-company")) return false;
        s.actors[2].pose=Fall;s.actors[2].progress=1.f;
        s.actors[3].pose=Stagger;s.actors[3].progress=.55f;
        if(!image("-fall")) return false;
        if(i==0) {
            for(int row=0;row<2;++row) {
                s.actors.resize(1);
                const int sprites[2][4]={{5,6,7,8},{9,57,62,106}};
                for(int j=0;j<4;++j) {
                    int sprite=sprites[row][j];
                    float lateral=(j<2?j-2:j-1)*1.22f;
                    spawn(Beast,x+.796f*lateral+.046f,z-.605f*lateral+.061f,5+sprite,sprite,sprite);
                    s.actors.back().flying=sprite==57;
                }
                Zoom(3);Orbit(0,-36);
                for(int j=0;j<18;j++) {
                    if(!Draw(frame.data(),stride*2,width,height)) return false;
                    ConsumeFrame(width,height);
                }
                if(!image(row?"-guard":"-undead")) return false;
                Zoom(-3);Orbit(0,36);
            }
            if(!zone("Data/Map/eslania_SE.map",i)) return false;
            s.actors.front().x=217;s.actors.front().z=179;s.hour=14;
            if(!image("-grove")) return false;
            if(!zone("Data/Map/bathory_dungeon_b1f.map",i)) return false;
            s.hour=11;
            if(!image("-crypt")) return false;
        }
        if(i==2) {
            if(!zone("Data/Map/Ousters_village.map",i)) return false;
            s.actors.front().x=43;s.actors.front().z=109;s.hour=11;
            if(!image("-cavern")) return false;
        }
    }
    return true;
}
// Exercise actual framebuffer sizes, calibrated picking and skill effects.
bool display(const std::string& prefix) {
    if(!zone("Data/Map/eslania_NW.map",0)) return false;
    auto& s=Current();
    s.actors[0].x=101;s.actors[0].z=164;
    s.actors[0].pose=Cast;s.actors[0].progress=.52f;
    s.actors[0].direction=6;
    s.hour=17;
    Actor other;
    other.name="\xb2\xe2\xca\xd4";
    other.id=823; other.kind=Beast;other.x=99;other.z=162;other.hp=100;
    s.actors.push_back(other);
    struct Mode { int w,h,render,hud; };
    for(Mode m: {Mode{960,540,80,90},Mode{900,900,70,80},Mode{1365,763,90,70},
                 Mode{1600,900,100,90},Mode{1920,1080,100,100},Mode{1280,720,100,100}}) {
        SetWindowSize(m.w,m.h);
        ConfigureDisplay(m.render,m.hud);
        if(!Draw(frame.data(),stride*2,width,height)) return false;
        auto native=ConsumeFrame(width,height);
        if(!native.texture || native.width!=m.w*m.render/100 || native.height!=m.h*m.render/100 ||
            !native.background || ConsumeFrame(width,height).texture) return false;
        for(int y=0;y<height;y++)
            if(std::memcmp(frame.data()+y*stride,native.background+y*width,width*2)!=0) return false;
        auto v=DisplayViewport::fit(m.w,m.h,width,height,m.hud);
        // Packing in native render coordinates also applies below 100% scale.
        PlateLayout layout(DisplayViewport::fit(native.width,native.height,width,height,m.hud),
                           native.width,native.height,width,height);
        PlateRect a1{},a2{},a3{},reserved{};
        layout.reserve({330,220,120,26});
        if(!layout.place(390,246,88,26,a1) || !layout.place(390,246,88,26,a2) ||
           a1.overlaps(a2) || a1.overlaps({330,220,120,26}) || a2.overlaps({330,220,120,26}) ||
           (layout.place(width/2,27,84,21,reserved) &&
            reserved.overlaps({width/2-140,0,280,32})) ||
           layout.place(120,55,88,26,reserved) || layout.place(width-80,75,88,26,reserved) ||
           layout.place(width-80,height-15,88,26,reserved)) return false;
        int minX=int(std::ceil(v.logicalX(0))),maxX=int(std::floor(v.logicalX(float(m.w))));
        if(!layout.place(minX,301,94,29,a3) || a3.x<minX ||
           !layout.place(maxX,301,94,29,a3) || a3.x+a3.w>maxX) return false;
        PlateRect notice{8,146,220,24},under{};
        layout.reserve(notice);
        if(!layout.place(120,178,72,26,under) || under.overlaps(notice)) return false;
        if(s.markers.size()!=1) return false;
        auto a=s.markers.front();
        int px=int(v.pixelX(float(a.x))),py=int(v.pixelY(float(a.bottom)));
        int x,z;
        int ux=int(v.logicalX(px+.5f)),uy=int(v.logicalY(py+.5f));
        if(!Ground(ux,uy,x,z) || x!=99 || z!=162 || !Pick(ux,(a.top+uy)/2)) return false;
        std::printf("window=%dx%d world=%dx%d hud=%d projection=pass\n",
                    m.w,m.h,native.width,native.height,m.hud);
    }
    // The left edge is outside the centered 4:3 HUD. Raycast there,
    // put an actor on the returned cell and pick it back by its marker.
    int wingX=0,wingZ=0;
    if(!Ground(-98,332,wingX,wingZ)) return false;
    s.actors[1].x=float(wingX);s.actors[1].z=float(wingZ);
    s.actors[0].pose=Rest;
    s.autoRun=true;
    if(!Draw(frame.data(),stride*2,width,height) || s.markers.size()!=1) return false;
    auto wing=s.markers.front();
    std::printf("widescreen edge marker=%d top=%d bottom=%d half=%d cell=(%d,%d)\n",
                wing.x,wing.top,wing.bottom,wing.halfWidth,wingX,wingZ);
    if(wing.x>=0 || !Pick(wing.x,(wing.top+wing.bottom)/2) || CycleTarget()!=823) return false;
    s.autoRun=false;
    s.actors[1].hp=82;s.actors[1].health=.82f;
    s.selectedName="\xb1\xf9\xcb\xaa";
    s.cooldownMs=2700;s.durationMs=4000;s.selectedElement=Frost;
    if(!Draw(frame.data(),stride*2,width,height) || LockedTarget()!=823) return false;
    auto combat=ConsumeFrame(width,height);
    if(!combat.texture) return false;
    if(!prefix.empty()) {
        Image shot=LoadImageFromTexture({combat.texture,combat.width,combat.height,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8});
        ImageFlipVertical(&shot);
        bool ok=ExportImage(shot,(prefix+"-combat.png").c_str());
        UnloadImage(shot);
        if(!ok) return false;
    }
    // Names of different lengths in a tight formation, including a locked
    // target. They must leave the actual actor hitboxes untouched.
    s.actors.resize(1);
    const char* captions[]={"\xb0\xb5\xd3\xb0\xd6\xae\xd2\xed","\xcd\xf6\xc1\xe9\xce\xd7\xca\xa6",
        "\xca\xd8\xce\xc0","\xb5\xd8\xc0\xce\xca\xd8\xce\xc0","\xc0\xc7\xc8\xcb","\xf7\xbc\xf7\xc3"};
    for(int i=0;i<6;++i) {
        Actor a=other;
        a.name=captions[i]; a.id+=10+i; a.x=97.4f+.83f*i; a.z=164.44f-.67f*i;
        const unsigned sprites[]={57,106,9,6,8,5};
        a.sprite=a.style=sprites[i]; a.direction=3;
        a.hp=100-8*i; a.health=a.hp*.01f;
        s.actors.push_back(a);
    }
    SetTarget(other.id+12);
    if(!Draw(frame.data(),stride*2,width,height) || s.markers.size()!=6 ||
       LockedTarget()!=other.id+12) return false;
    auto crowd=ConsumeFrame(width,height);
    if(!crowd.texture) return false;
    for(auto& m:s.markers) if(!Pick(m.x,(m.top+m.bottom)/2)) return false;
    if(!prefix.empty()) {
        Image shot=LoadImageFromTexture({crowd.texture,crowd.width,crowd.height,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8});
        ImageFlipVertical(&shot);
        bool ok=ExportImage(shot,(prefix+"-crowd.png").c_str());
        UnloadImage(shot);
        if(!ok) return false;
    }
    s.cooldownMs=s.durationMs=0;
    s.actors.resize(1);
    // Reset transient damage indicators for the element previews.
    if(!zone("Data/Map/eslania_NW.map",0)) return false;
    s.actors[0].x=101;s.actors[0].z=164;s.actors[0].direction=6;
    s.actors[0].progress=.52f;s.hour=17;
    const char* labels[]={"\xbb\xd3\xbf\xb3","\xb1\xf9\xcb\xaa","\xbb\xf0\xd1\xe6","\xb6\xbe\xcb\xd8","\xcf\xca\xd1\xaa","\xca\xa5\xb9\xe2"};
    const char* names[]={"arc","frost","flame","venom","blood","radiance"};
    for(int i=0;i<=5;i++) {
        auto& hero=s.actors[0];
        s.selectedName=labels[i];
        s.skillReady=true;
        hero.element=Element(i);
        hero.pose=i==0?Slash:i==Blood?Drain:Cast;
        s.spells.clear();
        if(i) s.spells={{99.0f,164.3f,0,Element(i),false,4},
                        {102.7f,162.3f,0,Element(i),false,5},
                        {101.45f,163.4f,1.44f,Element(i),true,6}};
        if(!Draw(frame.data(),stride*2,width,height)) return false;
        auto f=ConsumeFrame(width,height);
        if(!f.texture) return false;
        if(prefix.empty()) continue;
        Image capture=LoadImageFromTexture({f.texture,f.width,f.height,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8});
        ImageFlipVertical(&capture);
        bool ok=ExportImage(capture,(prefix+"-"+names[i]+".png").c_str());
        UnloadImage(capture);
        if(!ok) return false;
    }
    Invalidate();
    return !ConsumeFrame(width,height).texture;
}
// Repeat a fixed route over real terrain for the render benchmark.
bool route(const char* prefix) {
    if(!zone("Data/Map/eslania_NW.map",0)) return false;
    auto& s=Current();
    s.actors[0].female=false;
    std::vector<double> times;
    for (int i=0;i<230;i++) {
        auto& a=s.actors[0];
        a.x=101.f+float(i/3)/12;
        a.z=164.f-float(i/3)/12;
        a.pose=Run;
        s.hour=12;
        auto start=GetTime();
        if(!Draw(frame.data(),stride*2,width,height)) return false;
        if(i>=20) times.push_back((GetTime()-start)*1000);
    }
    std::sort(times.begin(),times.end());
    std::printf("3D render only, %zu samples, median=%.2f ms p95=%.2f ms max=%.2f ms\n",
        times.size(),times[times.size()/2],times[times.size()*95/100],times.back());
    auto capture=[&](int x,int z,int hour,const char* name) {
        auto& a=s.actors[0];
        a.x=float(x);a.z=float(z);a.pose=Rest;s.hour=float(hour);
        if(!Draw(frame.data(),stride*2,width,height)) return false;
        return saveFrame(std::string(prefix)+name+".png");
    };
    return capture(101,164,12,"-road") && capture(117,145,12,"-town")
        && capture(117,145,0,"-night") && zone("Data/Map/vampire_village.map",1)
        && capture(28,71,12,"-village") && capture(42,51,0,"-lamps")
        && zone("Data/Map/Ousters_village.map",2) && capture(26,76,12,"-wood");
}
bool steps() {
    for(int side:{-1,1}) {
        float start=side>0?PI*.5f:PI*1.5f;
        auto touch=footStep(start,side);
        for(int j=1;j<60;j++) {
            float travel=j*(PI/gaitRadiansPerCell)/60;
            auto planted=footStep(start+travel*gaitRadiansPerCell,side);
            if(std::abs(planted.forward+travel-touch.forward)>.00001f || planted.lift>.00001f) return false;
        }
        if(footStep(start+1.5f*PI,side).lift<.19f) return false;
    }
    std::printf("locomotion stance=pass recovery=pass\n");
    for(int fps:{30,60,120}) {
        WalkMotion fixed;
        fixed.update(0,0,0,true,0,0);
        for(int i=1;i<=fps*2;++i) {
            float t=i*1000.f/(fps*62.f);
            unsigned tick=unsigned(t);
            fixed.update(tick*.125f,0,1.f/fps,true,tick,t-tick);
            if(std::abs(fixed.x-std::max(0.f,t-1)*.125f)>.0001f) return false;
        }
        fixed.update(90,42,1.f/fps,true,100,.3f);
        if(fixed.x!=90 || fixed.z!=42 || fixed.weight!=0) return false;
        WalkMotion m;
        m.update(0,0,0,true);
        float maxStep=0,rawStep=0,last=0;
        int stationary=0;
        for(int i=1;i<=fps*2;++i) {
            // Simulate sprite offsets quantized at 15 updates per second.
            float goal=(i*15/fps)*.2f;
            float old=m.x;
            m.update(goal,0,1.f/fps,true);
            if(m.x>goal || m.x<old || goal-m.x>.39f) return false;
            if(i>fps/2 && old==m.x) ++stationary;
            maxStep=std::max(maxStep,m.x-old);
            rawStep=std::max(rawStep,goal-last);
            last=goal;
        }
        std::printf("walk fps=%d step_before=%.3f step_after=%.3f held_frames=%d\n",fps,rawStep,maxStep,stationary);
        if(stationary || maxStep>=rawStep) return false;
        for(int i=0;i<fps/3;++i) m.update(6,0,1.f/fps,true);
        if(m.x!=6 || m.weight>.05f) return false;
        m.update(90,42,1.f/fps,true);
        if(m.x!=90 || m.z!=42 || m.weight!=0) return false;
    }
    return true;
}
bool interactions() {
    if(!zone("Data/Map/eslania_NW.map",0)) return false;
    auto& s=Current();
    s.actors.front().x=111;s.actors.front().z=138;
    Actor beast;
    beast.id=2;beast.kind=Beast;beast.x=109;beast.z=136;
    s.actors.push_back(beast);
    for(int i=0;i<24;i++) {
        s.actors[0].kind=Kind(i/8);s.actors[0].pose=Pose(i%8);s.actors[0].progress=.46f;
        s.hour=float(i);s.snow=i==4;s.rain=i==7;
        s.spells={{110,135,.5f,Element(i%6),i%2!=0}};
        if(!Draw(frame.data(),stride*2,width,height)) return false;
        if(s.markers.empty()) return false;
        auto& mark=s.markers.front();
        auto hit=Pick(mark.x,(mark.top+mark.bottom)/2);
        if(!hit || hit->id!=2 || CycleTarget()!=2) return false;
        int x,z;
        if(!Ground(mark.x,mark.bottom,x,z) || x!=109 || z!=136) return false;
        Orbit(2,.5f);
        Zoom(i%2==0?1:-1);
    }
    s.hour=12;
    if(!Draw(frame.data(),stride*2,width,height)) return false;
    auto noon=frame;
    s.hour=0;
    if(!Draw(frame.data(),stride*2,width,height)) return false;
    int changed=0;
    for(size_t i=0;i<frame.size();i++) if(frame[i]!=noon[i]) ++changed;
    if(changed<width*height/4) return false;
    for(int shape=0;shape<3;shape++) {
        s.actors[1].wolf=shape==0;
        s.actors[1].bat=shape==1;
        s.actors[1].sprite=shape==2?5:59;
        s.actors[1].pose=Run;
        if(!Draw(frame.data(),stride*2,width,height) || s.markers.empty()) return false;
    }
    // Include the daylight silhouette pass, which must not move actors,
    // add extra hit boxes, or consume the current selection.
    s.hour=13;
    for(unsigned sprite:{5u,6u,7u,8u,9u,57u,62u,106u}) {
        auto& m=s.actors[1];
        m.sprite=sprite; m.flying=sprite==57;
        SetTarget(m.id);
        for(Pose pose:{Run,Slash,Stagger}) {
            m.pose=pose;m.progress=.48f;
            if(!Draw(frame.data(),stride*2,width,height) || s.markers.size()!=1 || LockedTarget()!=m.id) return false;
            const auto& mark=s.markers.front();
            auto hit=Pick(mark.x,(mark.top+mark.bottom)/2);
            if(!hit || hit->id!=m.id || mark.top>=mark.bottom) return false;
        }
    }
    s.actors[1]=beast;
    beast.id=3;beast.x=111;beast.z=137;
    s.actors.push_back(beast);
    SetTarget(0);
    if(!Draw(frame.data(),stride*2,width,height) || CycleTarget()!=3 || CycleTarget()!=2 || CycleTarget(true)!=3) return false;
    s.actors.back().pose=Fall;
    if(!Draw(frame.data(),stride*2,width,height) || LockedTarget()!=0 || CycleTarget()!=2) return false;
    s.actors.resize(1);
    if(!Draw(frame.data(),stride*2,width,height) || LockedTarget()!=0 || CycleTarget()!=0) return false;
    Actor drop;
    drop.x=112;drop.z=138;drop.id=5;
    s.actors.push_back(drop);
    Orbit(0,100);
    for(auto kind:{Remains,Loot}) {
        s.actors.back().kind=kind;
        if(!Draw(frame.data(),stride*2,width,height) || s.markers.size()!=1) return false;
        const auto& m=s.markers.front();
        if(m.halfWidth<12 || m.bottom-m.top<15 || !Pick(m.x+10,m.bottom-3)) return false;
    }
    if(!NearestInteraction() || NearestInteraction()->id!=5) return false;
    s.actors.back().kind=Remains;
    s.actors.back().emptyCorpse=true;
    if(NearestInteraction()) return false;
    s.actors.back().emptyCorpse=false;
    s.actors.back().x=120;
    if(NearestInteraction()) return false;
    s.actors.back().x=111;
    s.actors.back().kind=Citizen;
    if(!NearestInteraction() || NearestInteraction()->id!=5) return false;
    Toggle();
    int x,z;
    if(Ground(400,300,x,z) || LockedTarget() || Pick(400,300)) return false;
    Toggle();
    return true;
}
}
int main(int argc,char** argv) {
    SetConfigFlags(FLAG_WINDOW_HIDDEN|FLAG_WINDOW_RESIZABLE);
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(width,height,"3D regression");
    if(!IsWindowReady() || !pack.Open("Data/Image/tile.spk")) return 1;
    if(!images.Open("Data/Image/ImageObject.spk")) return 1;
    if(argc==2 && std::strcmp(argv[1],"--realms")==0) {
        bool ok=realmCheck();Shutdown();CloseWindow();
        return ok?0:9;
    }
    if(argc>=2 && std::strcmp(argv[1],"--occlusion")==0) {
        bool ok=occlusionCheck(argc==3?argv[2]:"");Shutdown();CloseWindow();
        return ok?0:8;
    }
    if(argc==3 && std::strcmp(argv[1],"--districts")==0) {
        bool ok=districts(argv[2]);Shutdown();CloseWindow();
        return ok?0:7;
    }
    if(argc==3 && std::strcmp(argv[1],"--art")==0) {
        bool ok=artCheck(argv[2]);Shutdown();CloseWindow();
        return ok?0:7;
    }
    if(argc>=2 && std::strcmp(argv[1],"--display")==0) {
        bool ok=display(argc==3?argv[2]:"");
        Shutdown();CloseWindow();
        return ok?0:6;
    }
    if(argc==3 && std::strcmp(argv[1],"--tiles")==0) {
        std::ifstream ids(argv[2]);
        Image sheet=GenImageColor(1200,960,Color{51,67,73,255});
        for(int j=0;j<120;j++) {
            int id;
            if(!(ids>>id)) break;
            Pixels raw;
            if(!readTile(id,raw.data())) continue;
            Image src{raw.data(),48,24,1,PIXELFORMAT_UNCOMPRESSED_R5G6B5};
            float x=j%10*120.f,y=j/10*80.f;
            ImageDraw(&sheet,src,{0,0,48,24},{x,y,108,54},WHITE);
            ImageDrawText(&sheet,TextFormat("%d",id),int(x),int(y)+55,12,RAYWHITE);
        }
        bool ok=ExportImage(sheet,"../build/world-regression/tiles.png");
        UnloadImage(sheet);
        CloseWindow();
        return ok?0:6;
    }
    if(argc==3 && std::strcmp(argv[1],"--catalog")==0) {
        std::ifstream ranks(argv[2]);
        Image sheet=GenImageColor(1200,1080,Color{51,67,73,255});
        for(int j=0;j<180;j++) {
            int id,w,h;
            if(!(ranks>>id)) break;
            std::vector<unsigned short> raw;
            if(!images.Read(id,w,h,raw)) continue;
            Image src{raw.data(),w,h,1,PIXELFORMAT_UNCOMPRESSED_R5G6B5};
            float s=std::min(76.f/w,70.f/h),x=j%15*80.f,y=j/15*90.f;
            ImageDraw(&sheet,src,{0,0,float(w),float(h)},{x,y,w*s,h*s},WHITE);
            ImageDrawText(&sheet,TextFormat("%d",id),int(x),int(y)+71,12,RAYWHITE);
        }
        bool ok=ExportImage(sheet,"../build/world-regression/catalog.png");
        UnloadImage(sheet);
        CloseWindow();
        return ok?0:6;
    }
    if(argc==3 && std::strcmp(argv[1],"--gallery")==0) {
        gallery=argv[2];
        std::filesystem::create_directories(gallery);
        report.open(gallery+"/layout.csv");
        if(!report) return 6;
        report<<"map,zone,width,height,x,z,portals,objects,surfaces,walls,models,empty,outside,effects,shadows\n";
    }
    if(argc==3 && std::strcmp(argv[1],"--route")==0) {
        bool ok=route(argv[2]);
        Shutdown(); CloseWindow();
        return ok?0:5;
    }
    if(!bonusIcons()) return 4;
    if(!loadingPages("Data/UI/SPK/ProgressEvent.spk",800,600) ||
       !loadingPages("Data/UI/SPK/ProgressEvent_1024.spk",1024,768)) return 3;
    int failures=0,n=0;
    for(const auto& f:std::filesystem::directory_iterator("Data/Map")) {
        auto ext=f.path().extension().string();
        if(ext!=".map" && ext!=".MAP") continue;
        if(!zone(f.path(),n++)) { std::printf("failed: %s\n",f.path().filename().string().c_str()); ++failures; }
    }
    std::printf("relief_maps=%d portal_sectors=%d max_walkable_edge=%.3f\n",reliefMaps,flatPortals,steepest);
    std::printf("portal_records=%d extra_views=%d\n",portalRecords,sampled);
    std::printf("cells=%llu objects=%llu surfaces=%d walls=%d models=%d empty=%d outside=%d effects=%llu shadows=%llu\n",
        cells,objects,totals.surfaces,totals.walls,totals.models,totals.empty,totals.outside,effects,shadows);
    report.close();
    bool controls=steps() && interactions();
    std::printf("zones=%d failures=%d distinct_tiles=%zu missing=%d poses_and_picking=%s\n",
        n,failures,loaded.size(),missing,controls?"pass":"fail");
    Shutdown();
    CloseWindow();
    return !controls || !n || failures || missing || steepest>.171f || !reliefMaps ? 2:0;
}
