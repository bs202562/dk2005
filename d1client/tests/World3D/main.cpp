#include "World3D.h"
#include "WearCatalog.h"
#include "DisplayViewport.h"
#include "WorldPlates.h"
#include "ClientLib/Managers/SkillTimer.h"
#include "ActorMotion.h"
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
namespace fitting {
    bool outfit(Actor&);
    bool regalia(Actor&);
}
bool occlusionCheck(const std::string& prefix) {
    // Use a solid panel with a controlled width, at two known positions.
    // The same projection must be clear in front, outlined behind it, and
    // only partly outlined where the actor peeks around the end of the wall.
    for(bool worn:{false,true}) for(int race=0;race<3;race++) {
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
            a.female=race==Ousters;
            a.wearKnown=true;
            if(worn && !fitting::outfit(a)) return false;
            s.previewSeconds=1.43f;
            s.actors.push_back(a);
            int left=test==1?18:14;
            // x+z is constant along this panel. Only its left edge moves.
            if(test) s.objects.push_back({1,585,0xffffffffu,left*48+(test==1?13:0),7*24,36-left,2});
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
            bool ok=prefix.empty() || ExportImage(im,(prefix+(worn?"-wall-":"-base-wall-")+std::to_string(race)+"-"+std::to_string(test)+".png").c_str());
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
// Real entrance in Bathory B1. The close side of a five-sector wall could
// fill most of the window after turning to the right twice at (114,71).
bool corridor(const std::string& prefix) {
    ConfigureDisplay(100,100);
    SetWindowSize(1280,720);
    bool pass=true;
    int previous=0;
    for(int turn:{0,32,64,96,128}) {
        Orbit(float(previous-turn),0);
        previous=turn;
        if(!zone("Data/Map/bathory_dungeon_b1f.map",1)) return false;
        auto& s=Current();
        auto& a=s.actors.front();
        a.x=114;a.z=71;a.direction=7;a.female=false;
        // The new base body has no implicit cape. Exercise the actual
        // ceremonial outfit against the original dungeon obstruction.
        if(!fitting::regalia(a)) return false;
        s.previewSeconds=1.43f;
        s.hour=10;
        if(!Draw(frame.data(),stride*2,width,height)) return false;
        auto f=ConsumeFrame(width,height);
        if(!f.texture || f.width!=1280 || f.height!=720) return false;
        Image shot=LoadImageFromTexture({f.texture,f.width,f.height,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8});
        if(!shot.data) return false;
        ImageFlipVertical(&shot);
        if(!prefix.empty() && !ExportImage(shot,(prefix+"-door"+std::to_string(turn)+".png").c_str()))
            pass=false;
        const auto* rgba=static_cast<const Color*>(shot.data);
        int cape=0;
        for(int y=260;y<455;++y) for(int x=520;x<760;++x) {
            Color c=rgba[y*f.width+x];
            if(c.r>78 && c.r>c.g*2 && c.r>c.b*1.18f && c.b>c.g) ++cape;
        }
        std::printf("corridor turn=%d cape_pixels=%d\n",turn,cape);
        if(turn==64 && cape<500) pass=false;
        UnloadImage(shot);
    }
    return pass;
}
// Count broad colour regions, not exact pixels. The flame, foliage and
// spell animation phases vary between runs and between GPU drivers.
bool checkCourt(const Image& capture,const char* label) {
    if(capture.width!=1280 || capture.height!=720 || !capture.data) return false;
    std::string view=label;
    auto pixels=static_cast<const Color*>(capture.data);
    int rose=0,verdant=0,teal=0,gold=0;
    for(int y=0;y<720;y++) for(int x=0;x<1280;x++) {
        Color c=pixels[y*1280+x];
        if(y>110 && y<253 && x>518 && x<693 && c.r>145 && c.r>c.g*1.48 && c.r>c.b*2) ++rose;
        if(c.g>75 && c.g>c.r*1.12 && c.g>c.b*1.4) ++verdant;
        if(c.g>133 && c.b>104 && c.g>c.r*1.48) ++teal;
        if(c.r>140 && c.g>93 && c.r>c.b*1.75) ++gold;
    }
    std::printf("%s rose=%d leaves=%d teal=%d gold=%d\n",label,rose,verdant,teal,gold);
    if(view=="belfry") return rose>800;
    if(view=="threshold") return teal>1200;
    if(view=="glen" || view=="shrine") return verdant>9000;
    if(view=="cloister") return teal>700 && gold>500;
    return true;
}
bool districts(const std::string& prefix,bool court=false) {
    struct View {const char* map;const char* label;int race,x,z;float yaw,pitch;int zoom=0,hour=14;};
    const View closeups[]={
        {"vampire_village","belfry",1,26,71,-16,-89,-8},
        {"vampire_village","vespers",1,24,72,35,-89,-7,20},
        {"vampire_village","threshold",1,29,65,81,18,3},
        {"vampire_village","wagon",1,21,74,-64,-19,1},
        {"vampire_village","chimes",1,15,75,59,-36,3,19},
        {"vampire_village","crates",1,26,88,-64,-17,2},
        {"eslania_NW","shipyard",0,97,186,140,-22,-1},
        {"eslania_NW","bank",0,108,178,159,-23,1},
        {"eslania_SE","glen",0,215,179,21,-31,-2},
        {"Ousters_village","bracken",2,50,55,-133,-21,-2},
        {"Ousters_village","shrine",2,26,76,57,-42,-3},
        {"bathory_dungeon_b1f","vigil-night",1,99,49,-25,-36,0,0},
        {"bathory_dungeon_b1f","arcade",1,114,71,-5,-37,0},
        {"asylion_dungeon","priory",0,113,105,207,-24,0},
        {"LostTower_2F","cloister",0,95,100,-90,-14,0},
        {"eslania_NW","boulevard",0,101,164,0,-76,-1},
        {"eslania_NW","gaslight",0,101,164,0,-76,-1,21},
        {"eslania_NW","kiosks",0,101,164,392,-45,1},
        {"eslania_NW","encampment",0,128,200,108,0,1},
        {"eslania_NW","canopy",0,88,148,141,-52,-4},
        {"eslania_NW","market",0,208,96,62,-44,-2}
    };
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
        {"vampire_village","manor",1,28,71,-44,-25},
        {"Ousters_village","wellside",2,51,51,0,-9},
        {"Ousters_dungeon01","tubs",2,111,107,0,-9},
        {"castle_octavus","stores",0,37,80,0,-12},
        {"asylion_dungeon","stack",0,113,105,0,0},
        {"drobeta_NW","drums",1,63,106,0,0},
        {"castalo_NE","benches",0,32,78,0,0}
    };
    ConfigureDisplay(100,100);SetWindowSize(1280,720);
    float yaw=0,pitch=0;
    int zoom=0;
    const auto* list=court?closeups:views;
    for(size_t i=0;i<(court?std::size(closeups):std::size(views));++i) {
        const auto& v=list[i];
        Zoom(v.zoom-zoom);
        zoom=v.zoom;
        Orbit(v.yaw-yaw,v.pitch-pitch);
        yaw=v.yaw; pitch=v.pitch;
        if(!zone(std::string("Data/Map/")+v.map+".map",v.race)) return false;
        auto& s=Current();
        auto& a=s.actors.front();
        if(v.x) { a.x=float(v.x);a.z=float(v.z); }
        a.female=v.race==2;
        a.direction=7;
        s.hour=v.hour;
        if(!Draw(frame.data(),stride*2,width,height)) return false;
        Frame f=ConsumeFrame(width,height);
        if(!f.texture) return false;
        Image capture=LoadImageFromTexture({f.texture,f.width,f.height,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8});
        if(!capture.data) return false;
        ImageFlipVertical(&capture);
        bool ok=prefix.empty() || ExportImage(capture,(prefix+"-"+v.label+".png").c_str());
        if(court && !checkCourt(capture,v.label)) ok=false;
        UnloadImage(capture);
        if(!ok) return false;
        std::printf("%s (%d,%d) %s\n",v.map,int(a.x),int(a.z),v.label);
    }
    return true;
}
// A fixed camera and real Creature.inf sprite numbers make it possible to
// compare old and new silhouettes independently of labels or HUD scaling.
bool bestiary(const std::string& prefix) {
    ConfigureDisplay(100,100);
    SetWindowSize(1280,720);
    if(!zone("Data/Map/eslania_NW.map",0)) return false;
    auto& s=Current();
    s.hour=13;
    auto& a=s.actors.front();
    a.x=101;a.z=164;a.direction=3;
    Zoom(4);Orbit(0,-49);
    for(int j=0;j<36;++j) {
        if(!Draw(frame.data(),stride*2,width,height)) return false;
        ConsumeFrame(width,height);
    }
    struct View { int sprite; const char* name; int direction; Pose pose; bool flying=false; };
    const View views[]={
        {40,"effigy",3,Rest},{107,"granite",3,Rest},{107,"granite-swing",4,Slash},
        {132,"gargoyle",3,Rest,true},{132,"gargoyle-side",4,Rest,true},
        {133,"medusa",3,Rest},{133,"medusa-side",4,Cast},
        {60,"carapace",3,Rest},{60,"carapace-side",4,Slash},
        {71,"marshal",3,Rest},{103,"oracle",3,Cast},{8,"shambler",3,Rest}
    };
    for(const auto& v:views) {
        a.kind=Beast;a.sprite=v.sprite;a.style=v.sprite;a.id++;
        a.direction=v.direction;a.pose=v.pose;a.progress=.55f;a.flying=v.flying;
        if(!Draw(frame.data(),stride*2,width,height) || !SurfacesLoaded()) return false;
        auto f=ConsumeFrame(width,height);
        if(!f.texture) return false;
        Image image=LoadImageFromTexture({f.texture,f.width,f.height,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8});
        if(!image.data) return false;
        ImageFlipVertical(&image);
        bool ok=prefix.empty() || ExportImage(image,(prefix+"-"+v.name+".png").c_str());
        if(prefix.empty()) {
            // In the test the selected monster occupies the local slot.
            // Inspect only the model mask so the sky, street and floor
            // cannot satisfy a material check on their own.
            Image mask=LoadImageFromTexture({HeroMaskTexture(),f.width,f.height,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8});
            if(!mask.data) {UnloadImage(image);return false;}
            ImageFlipVertical(&mask);
            int area=0,amber=0,cyan=0,jade=0,lime=0;
            int left=f.width,right=0,top=f.height,bottom=0;
            for(int y=0;y<f.height;++y) for(int x=0;x<f.width;++x) {
                if(GetImageColor(mask,x,y).r<128) continue;
                auto c=GetImageColor(image,x,y);
                ++area;
                left=std::min(left,x);right=std::max(right,x);
                top=std::min(top,y);bottom=std::max(bottom,y);
                amber+=c.r>146 && c.g>53 && c.r>1.55*c.b;
                cyan+=c.g>164 && c.b>164 && c.g>1.45*c.r;
                jade+=c.g>80 && c.g>1.5*c.r && c.g>1.1*c.b;
                lime+=c.g>145 && c.g>c.r && c.g>1.65*c.b;
            }
            UnloadImage(mask);
            std::printf("%s area=%d extent=%dx%d top=%d amber=%d cyan=%d jade=%d lime=%d\n",
                v.name,area,right-left,bottom-top,top,amber,cyan,jade,lime);
            ok=area>4500 && top>4 && right<f.width-4 && bottom<f.height-4 && left>4;
            if(v.direction==3 && v.pose==Rest) {
                if(v.sprite==40) ok&=amber>800;
                if(v.sprite==107) ok&=cyan>90;
                if(v.sprite==132) ok&=right-left>235;
                if(v.sprite==133) ok&=jade>900;
                if(v.sprite==60) ok&=lime>32 && bottom-top<280;
            }
            // The antennae reach above the head in front view. Use the
            // side view for the silhouette ratio of the trailing tail.
            if(v.sprite==60 && v.direction==4) ok&=right-left>bottom-top;
        }
        UnloadImage(image);
        if(!ok) return false;
    }
    return true;
}
#include "FittingRoom.inl"
#include "WardrobeStudio.inl"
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
        fitting::regalia(hero);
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
        Actor original=hero;
        hero.direction=4;hero.id=102;
        if(!image("-profile")) return false;
        hero.direction=3;hero.id=103;
        if(i==0) hero.female=true;
        if(i==1) {hero.kind=Citizen;hero.style=255;}
        if(i==2) {hero.kind=Beast;hero.sprite=0;hero.female=false;}
        if(!image("-portrait")) return false;
        hero=original;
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
// Export a real render path with the 62 ms clock and quantized one-sixth
// cell offsets observed in the dungeon. The view changes, not the map data.
// Optional raw frames are RGBA8 at 960x540, 60 fps, in presentation order.
bool patrol(const std::string& prefix,bool film) {
    ConfigureDisplay(100,100);
    SetWindowSize(960,540);
    std::ofstream video;
    if(film) {
        video.open(prefix+"-patrol.rgba",std::ios::binary);
        if(!video) return false;
    }
    for(int take=0;take<5;++take) {
        const int map=take==3?0:take==4?1:take;
        if(!zone(map==1?"Data/Map/Ousters_village.map":map?"Data/Map/bathory_dungeon_b1f.map":
                 "Data/Map/eslania_NW.map",map==1?2:map?1:0)) return false;
        auto& s=Current();
        auto& a=s.actors[0];
        float x=map==1?26:(map==2?101:102),z=map==1?76:(map==2?59:163);
        a.x=x;a.z=z;a.direction=7;
        s.hour=take==2?0:13;
        int count=take==1?2:3;
        for(int i=0;i<count;i++) {
            Actor b;b.id=101+i+(take==2?3:0);b.kind=Beast;b.direction=3;
            const unsigned sprites[]={5,6,8};
            b.sprite=b.style=take==1?(i?19:59):sprites[i];
            b.wolf=take==1 && !i;b.bat=take==1 && i;
            if(take==1) {b.direction=i?1:5; b.flying=i!=0;}
            if(take>=3) {
                const unsigned extra[]={40,107,103,60,133,132};
                b.style=b.sprite=extra[(take-3)*3+i];
                b.flying=b.sprite==132;
            }
            b.moveRatio=2;
            s.actors.push_back(b);
        }
        if(!take) { Zoom(2);Orbit(-16,-32); }
        // Start each take on an established sample, then move towards the
        // camera. Small differences in start time break up the formation.
        double next=GetTime();
        for(int j=-2;j<(film?150:68);++j) {
            int frameNo=std::max(j,0);
            float time=frameNo*1000.f/(60.f*62);
            unsigned tick=unsigned(time);
            for(int i=0;i<count;i++) {
                auto& b=s.actors[i+1];
                float lateral=i==0?-2.85f:i==1?-1.39f:1.81f;
                if(take>=3) lateral=i==0?-3.04f:i==1?-1.29f:1.72f;
                int step=std::min(17,std::max(0,(int(tick)+1-i*2)/2));
                float d=-2.87f+step/6.f;
                if(take==1) {
                    lateral=(i?1.f:-1.f)*(2.99f-step*.235702f);
                    d=i?-1.58f:.76f;
                }
                b.pose=step>0 && int(tick)<35+i*2?Run:Rest;
                b.x=x+d+lateral*.7071f;
                b.z=z+d-lateral*.7071f;
            }
            SetTick(tick,time-tick);
            if(!Draw(frame.data(),stride*2,width,height)) return false;
            auto f=ConsumeFrame(width,height);
            if(!f.texture || f.width!=960 || f.height!=540 || s.markers.size()!=size_t(count)) return false;
            if(j==67 || (film && j>=0)) {
                Image shot=LoadImageFromTexture({f.texture,f.width,f.height,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8});
                if(!shot.data) return false;
                ImageFlipVertical(&shot);
                bool ok=true;
                const char* names[]={"-muster","-wild","-dungeon","-sentries","-brood"};
                if(j==67) ok=ExportImage(shot,(prefix+names[take]+".png").c_str());
                if(film) video.write(static_cast<const char*>(shot.data),size_t(f.width)*f.height*4);
                UnloadImage(shot);
                if(!ok || (film && !video)) return false;
            }
            if(film) {
                next=std::max(next+1./60,GetTime());
                if(next>GetTime()) WaitTime(next-GetTime());
            }
        }
        std::printf("patrol take=%d actors=%d projection=pass\n",take,count);
    }
    return true;
}
bool checkMotion() {
    for(int fps:{30,60,120,144}) for(unsigned ratio:{1u,2u,3u,4u}) {
        ActorPresentation p;
        std::vector<Actor> src(3);
        src[0].id=13;
        src[1].kind=Beast;src[1].id=8;src[1].sprite=5;
        src[2].kind=Beast;src[2].id=17;src[2].sprite=8;
        src[1].moveRatio=src[2].moveRatio=ratio;
        float last=20,prev=20,maxRaw=0,maxStep=0;
        int oldHolds=0,holds=0;
        for(int frame=0;frame<=fps*3;frame++) {
            float ticks=frame*1000.f/(fps*62);
            unsigned tick=unsigned(ticks);
            float pos=(tick/ratio)/6.f;
            src[1].pose=src[2].pose=Run;
            src[1].x=20+pos; src[1].z=10+pos;
            src[2].x=17-pos;
            if(frame%2) std::swap(src[1],src[2]);
            p.advance(src,1.f/fps,tick,ticks-tick);
            auto& v=p.list[frame%2?2:1];
            auto& other=p.list[frame%2?1:2];
            if(frame%2) std::swap(src[1],src[2]);
            float expect=std::max(0.f,ticks/ratio-1.f)/6.f;
            if(std::abs(v.x-20-expect)>.00002f || std::abs(v.z-10-expect)>.00002f ||
               std::abs(other.x-17+expect)>.00002f || v.x>src[1].x+.00001f ||
               src[1].x!=20+pos || v.x<last) return false;
            if(ticks>ratio+1) {
                if(prev==src[1].x) ++oldHolds;
                if(last==v.x) ++holds;
                maxRaw=std::max(maxRaw,src[1].x-prev);
                maxStep=std::max(maxStep,v.x-last);
            }
            last=v.x;prev=src[1].x;
        }
        std::printf("monsters fps=%d ratio=%u held=%d->%d peak=%.4f->%.4f\n",fps,ratio,oldHolds,holds,maxRaw,maxStep);
        if(!oldHolds || holds || maxStep>=maxRaw) return false;
        src[1].pose=Rest;
        for(int i=1;i<=fps;++i) {
            float ticks=(3*fps+i)*1000.f/(fps*62);
            p.advance(src,1.f/fps,unsigned(ticks),ticks-std::floor(ticks));
        }
        if(p.list[1].x!=src[1].x || p.list[1].pose!=Rest || p.list[1].stride>.001f) return false;
    }
    ActorPresentation p;
    std::vector<Actor> a(2);
    auto& b=a[1];
    b.kind=Beast;b.id=1;b.x=31;b.z=45;b.sprite=5;b.pose=Run;b.moveRatio=2;
    p.advance(a,.016f,10,0);
    b.x+=.25f;
    p.advance(a,.016f,11,.5f);
    if(p.list[1].x!=31.0625f) return false;
    // An early correction is allowed to shorten a stride, never to overshoot it.
    b.x=31;
    p.advance(a,.016f,12,.2f);
    if(p.list[1].x>31.0625f || p.list[1].x<31) return false;
    b.x=49; b.z=50;
    p.advance(a,.016f,13,.5f);
    if(p.list[1].x!=49 || p.list[1].z!=50 || p.list[1].stride!=0) return false;
    b.pose=Slash;b.progress=.2f;
    p.advance(a,.016f,14,.5f);
    b.progress=.6f;
    p.advance(a,.016f,15,.5f);
    if(std::abs(p.list[1].progress-.4f)>.0001f) return false;
    b.pose=Fall;b.progress=.05f;
    p.advance(a,.016f,16,.5f);
    if(p.list[1].pose!=Fall || p.list[1].progress!=.05f) return false;
    // A one-frame disappearance must discard even a same-ID, same-style track.
    p.advance({a[0]},.016f,17,0);
    b.x=49.5f;b.pose=Rest;
    p.advance(a,.016f,18,.25f);
    if(p.list[1].x!=49.5f || p.list[1].gait!=0) return false;
    b.x=50;b.style=42;
    p.advance(a,.016f,19,0);
    if(p.list[1].x!=50) return false;
    b.x=50.5f;
    p.advance(a,.25f,24,.1f);
    return p.list[1].x==50.5f;
}
// Run through the actual depth, model and marker passes with no camera
// changes. A raw one-cell update should not move the hitbox to the end.
bool checkMotionPicking() {
    if(!zone("Data/Map/eslania_NW.map",0)) return false;
    auto& s=Current();
    s.actors[0].x=101;s.actors[0].z=164;
    Actor beast;
    beast.id=803;beast.kind=Beast;beast.sprite=6;beast.pose=Run;
    beast.x=99;beast.z=162;beast.moveRatio=2;
    s.actors.push_back(beast);
    SetTarget(beast.id);
    int pixels[5]{};
    for(int i=0;i<=4;++i) {
        if(i==1) s.actors[1].x=100;
        SetTick(i==0?10:11+i/2,i%2?.5f:0.f);
        if(!Draw(frame.data(),stride*2,width,height) || s.markers.size()!=1) return false;
        const auto& m=s.markers.front();
        auto picked=Pick(m.x,(m.top+m.bottom)/2);
        if(!picked || picked->id!=beast.id || LockedTarget()!=beast.id ||
           s.actors[1].x!=(i?100.f:99.f)) return false;
        pixels[i]=m.x;
        if(i && pixels[i]<=pixels[i-1]) return false;
    }
    std::printf("projected motion=%d,%d,%d,%d,%d picking=pass\n",pixels[0],pixels[1],pixels[2],pixels[3],pixels[4]);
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
    for(unsigned sprite:{5u,6u,7u,8u,9u,40u,57u,60u,62u,71u,103u,106u,107u,132u,133u}) {
        auto& m=s.actors[1];
        m.sprite=sprite; m.flying=sprite==57 || sprite==132;
        SetTarget(m.id);
        for(Pose pose:{Run,Slash,Cast,Stagger}) {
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
    const unsigned corpses[]={5,6,7,8,9,59,19,41,40,60,71,103,107,132,133};
    for(auto sprite:corpses) for(int d=0;d<8;++d) {
        Actor& body=s.actors.back();
        body.direction=d;
        body.sprite=sprite;
        body.wolf=body.sprite==59;
        body.bat=body.sprite==19;
        if(!Draw(frame.data(),stride*2,width,height) || s.markers.size()!=1) return false;
        const auto& m=s.markers.front();
        auto hit=Pick(m.x,(m.top+m.bottom)/2);
        if(!hit || hit->id!=body.id || hit->kind!=Remains || !NearestInteraction()) return false;
    }
    std::printf("remains sprites=%d directions=8 picking=pass\n",int(std::size(corpses)));
    s.actors.back()=drop;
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
    if(argc==2 && std::strcmp(argv[1],"--wardrobe-check")==0) return studio::check()?0:17;
    bool showroom=argc>=2 && std::strcmp(argv[1],"--studio")==0;
    bool review=showroom && argc==3;
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | (showroom && !review?0:FLAG_WINDOW_HIDDEN));
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(showroom?studio::W:width,showroom?studio::H:height,
               showroom?"DarkEden | Wardrobe":"3D regression");
    if(!IsWindowReady() || !pack.Open("Data/Image/tile.spk")) return 1;
    if(!images.Open("Data/Image/ImageObject.spk")) return 1;
    if(showroom) {
        bool ok=studio::open(review?argv[2]:nullptr);
        Shutdown();CloseWindow();
        return ok?0:16;
    }
    if(argc>=2 && std::strcmp(argv[1],"--fitting")==0) {
        bool ok=fitting::check(argc==3?argv[2]:"");
        Shutdown();CloseWindow();
        return ok?0:15;
    }
    if(argc>=2 && std::strcmp(argv[1],"--corridor")==0) {
        bool ok=corridor(argc==3?argv[2]:"");
        Shutdown();CloseWindow();
        return ok?0:12;
    }
    if(argc==2 && std::strcmp(argv[1],"--motion")==0) {
        bool ok=checkMotion() && checkMotionPicking();
        Shutdown();CloseWindow();
        return ok?0:10;
    }
    if(argc>=3 && std::strcmp(argv[1],"--patrol")==0) {
        bool ok=patrol(argv[2],argc==4 && std::strcmp(argv[3],"--film")==0);
        Shutdown();CloseWindow();
        return ok?0:11;
    }
    if(argc==2 && std::strcmp(argv[1],"--realms")==0) {
        bool ok=realmCheck();Shutdown();CloseWindow();
        return ok?0:9;
    }
    if(argc>=2 && std::strcmp(argv[1],"--occlusion")==0) {
        bool ok=occlusionCheck(argc==3?argv[2]:"");Shutdown();CloseWindow();
        return ok?0:8;
    }
    if((argc==3 && !std::strcmp(argv[1],"--districts")) || (argc>=2 && !std::strcmp(argv[1],"--court"))) {
        bool ok=districts(argc==3?argv[2]:"",!std::strcmp(argv[1],"--court"));Shutdown();CloseWindow();
        return ok?0:7;
    }
    if(argc>=2 && !std::strcmp(argv[1],"--bestiary")) {
        bool ok=bestiary(argc==3?argv[2]:"");
        Shutdown();CloseWindow();
        return ok?0:13;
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
