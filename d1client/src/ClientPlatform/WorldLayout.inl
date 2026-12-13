// A single per-zone atlas. Each MAP instance keeps its own origin, drawing
// order and wall direction. Geometry and textures are shared by sprite ID.
enum class Shape { Floor, Wall, Body, Oak, Autumn, Bare, FrostTree, Shrub,
    Reed, Boulder, Column, Fence, LampPost, FirePlug, Barrel, Box, Bench, Cactus, Ice, Sandbags, Abbey, EastWing, Statue, Stump, SandPile, BrickPier, Well, Lab, Cask, Outcrop, Vessel, Kiosk, Kerb, Cellar, Gallery, Sconce, Furniture,
    Tyres, Salvage, Wreck, Notices, Cart, Pens, Rack, Pipes, GalleryPier, Stair, Tent, Joined };
struct Swatch {
    unsigned id=0;
    int width=0,height=0,sx=0,sy=0,sw=0,sh=0;
    bool valid=false,solid=false;
    std::vector<Color> data;
    struct Row {float left,right;};
    static constexpr int slices=12;
    std::array<Row,slices+1> profile{};
    U uv(float u,float v,bool raised) const;
};
struct Placement {
    Shape shape;
    int swatch;
    unsigned key;
    float x,z,w,h,slope,depth;
};
std::vector<Swatch> swatches;
std::vector<Placement> layout;
std::vector<U> mapLights;
Texture2D mapAtlas{},portalMask{};
Vector4 climate{};
Vector4 environment(int z) {
    // Lighting only. Coordinates, materials and spawn points come from MAP.
    bool indoor=z==1002 || z==1004 || z==1008 || (z>=1010 && z<=1013) ||
        (z>=1100 && z<=1115) || (z>=1125 && z<=1131) || (z>=1211 && z<=1262) ||
        (z>=1321 && z<=1324) || (z>=1401 && z<=1402) || (z>=1601 && z<=1612) ||
        (z>=1713 && z<=1718) || (z>=2000 && z<=2024) || z==3001;
    indoor=indoor || region==Region::Crypt || region==Region::Mine || region==Region::Dais;
    if(region==Region::Roof) indoor=false;
    return {indoor?1.f:0.f,region==Region::Tundra || region==Region::Glacier?1.f:0.f,
            (z>=71 && z<=75)?1.f:0.f,z==1311?1.f:0.f};
}
U Swatch::uv(float u,float v,bool raised) const {
    return {(raised?6.f:4.f)+(sx+.5f+u*(sw-1))/mapAtlas.width,
            (sy+.5f+v*(sh-1))/mapAtlas.height};
}
#include "WorldRifts.inl"
#include "WorldCraft.inl"
#include "WorldFurnishings.inl"
#include "WorldMasonry.inl"

void clearBluffs();
void releaseLayout() {
    clearBluffs();
    clearRifts();
    if(contact.id) UnloadTexture(contact);
    contact={};
    if(portalMask.id) UnloadTexture(portalMask);
    portalMask={};
    if(mapAtlas.id) UnloadTexture(mapAtlas);
    mapAtlas={}; swatches.clear(); layout.clear(); mapLights.clear();
}
void readSwatch(Swatch& img) {
    std::vector<unsigned short> raw;
    int& w=img.width;
    int& h=img.height;
    if(!scene.objectPixels || !scene.objectPixels(img.id,w,h,raw)) return;
    img.valid=true;
    if(w<=0 || h<=0) return;
    if(w>4096 || h>4096 || raw.size()!=size_t(w*h)) { img.valid=false; return; }
    // Build an outline for horizontal loft rings from the opaque runs. Never
    // interpret the transparent margins as the width of a tree trunk or pillar.
    for(int i=0;i<=Swatch::slices;i++) {
        int mid=i*(h-1)/Swatch::slices, span=std::max(1,h/32);
        int left=w,right=-1;
        for(int y=std::max(0,mid-span); y<=std::min(h-1,mid+span); ++y)
            for(int x=0;x<w;x++) if(raw[y*w+x]) {
                left=std::min(x,left);right=std::max(x,right);
            }
        img.profile[i]=right>=left ? Swatch::Row{left/float(w),(right+1)/float(w)}
                                   : Swatch::Row{.485f,.515f};
    }
    img.solid=std::count_if(raw.begin(),raw.end(),[](unsigned short v){return v!=0;})>w*h*.69f;
    int step=std::max(1,(std::max(w,h)+383)/384);
    img.sw=(w+step-1)/step; img.sh=(h+step-1)/step;
    img.data.resize(img.sw*img.sh);
    for(int y=0;y<h;y+=step) for(int x=0;x<w;x+=step) {
        int r=0,g=0,b=0,count=0;
        for(int j=y;j<std::min(h,y+step);++j) for(int i=x;i<std::min(w,x+step);++i) {
            unsigned c=raw[j*w+i];
            if(!c) continue;
            r+=c>>11; g+=(c>>5)&63; b+=c&31; ++count;
        }
        if(!count) continue;
        img.data[y/step*img.sw+x/step]={(unsigned char)(r*255/(count*31)),
            (unsigned char)(g*255/(count*63)),(unsigned char)(b*255/(count*31)),255};
    }
}
void packAtlas() {
    std::vector<int> order;
    for(int i=0;i<int(swatches.size());i++) if(!swatches[i].data.empty()) order.push_back(i);
    if(order.empty()) return;
    std::stable_sort(order.begin(),order.end(),[](int a,int b){return swatches[a].sh>swatches[b].sh;});
    int width=512,height=0;
    for(;;width*=2) {
        int x=1,y=1,row=0;
        for(int i:order) {
            auto& s=swatches[i];
            if(x+s.sw+1>width) { x=1; y+=row+2; row=0; }
            s.sx=x;s.sy=y;x+=s.sw+2;row=std::max(row,s.sh);
        }
        height=y+row+1;
        if(height<=width*2 || width>=4096) break;
    }
    std::vector<Color> pixels(size_t(width)*height);
    for(int i:order) {
        auto& s=swatches[i];
        for(int j=0;j<s.sh;++j)
            std::copy_n(s.data.data()+j*s.sw,s.sw,pixels.data()+(s.sy+j)*width+s.sx);
        std::vector<Color>().swap(s.data);
    }
    Image atlasImage{pixels.data(),width,height,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
    mapAtlas=LoadTextureFromImage(atlasImage);
    if(mapAtlas.id) {
        GenTextureMipmaps(&mapAtlas);
        SetTextureFilter(mapAtlas,TEXTURE_FILTER_TRILINEAR);
    }
    else ++scene.layout.missing;
}
Shape shapeOf(const MapObject& o,const Swatch& img) {
    // Viewpoint 0 is explicitly drawn before creatures by the original client.
    using S=Shape;
    unsigned i=o.sprite;
    // These images contain the full drop below the walkable floor.
    // Joined strips are represented by the common rim / bank mesh.
    if(region==Region::Glacier && ((i>=3572 && i<=3600) || (i>=3660 && i<=3662) || i==3720))
        return S::Joined;
    if(region==Region::Mine && ((i>=1266 && i<=1271) || (i>=1279 && i<=1304) ||
        (i>=1310 && i<=1320) || i==1327)) return S::Joined;
    if(region==Region::Grotto && ((i>=3141 && i<=3180) || (i>=3232 && i<=3235))) return S::Joined;
    if(region==Region::Crypt && ((i>=3601 && i<=3612) || (i>=3619 && i<=3630))) return S::Floor;
    if(!o.view || o.top>=int((o.view+1)*tileH)) return S::Floor;
    if(roomProp(i)) return S::Furniture;
    if(i==381 || i==382 || i==399 || (i>=406 && i<=410) || i==418 ||
       (i>=420 && i<=422) || i==429) return S::Box;
    if(i==3258 || i==3259) return S::Barrel;
    if(i>=92 && i<=100) return S::Tyres;
    if(i==52 || i==53 || (i>=66 && i<=74) || (i>=879 && i<=882) ||
       (i>=1458 && i<=1461)) return S::Salvage;
    if(region==Region::Mine && ((i>=1272 && i<=1278) || (i>=1305 && i<=1309) || i==1322 || i==1323)) return S::Outcrop;
    if(region==Region::Crypt && (i==3648 || i==3649)) return S::Column;
    if(cryptPier(i)) return S::Column;
    if(cryptWall(i) && (o.wall==1 || o.wall==2)) return S::Cellar;
    switch(i) {
    case 0: case 1: case 2: case 3: case 1538: case 3006:return S::LampPost;
    case 3007:case 3008:return S::Notices;
    case 183:case 184:case 185:case 186:return S::Wreck;
    case 39: case 42: return S::FirePlug;
    case 225:return S::Bare;
    case 694:case 349:return S::Well;
    case 345:case 347:return S::Cask;
    case 350:return S::Cart;
    case 516:case 517:return S::Pens;
    case 529:return S::Rack;
    case 465:case 687:return S::Barrel;
    case 788:case 790:return S::Abbey;
    case 789:case 791:return S::EastWing;
    case 3512:case 3513:return S::Statue;
    case 327:case 329:return S::Stump;
    case 1018:case 1019:case 380:case 423:return S::SandPile;
    case 328:return S::Bare;
    case 81:case 84:return S::Kiosk;
    case 1201:case 1202:return S::Tent;
    case 3138:case 3139:case 3140:return S::Vessel;
    case 3060:case 3061:return S::Boulder;
    case 234: case 6401: case 6402: case 4980: return S::Bare;
    case 235: case 237: case 259: case 4950:return S::Autumn;
    case 236: case 238: case 257: case 258: case 695: case 696:return S::Oak;
    case 1746: case 1747: case 1748: case 1749:return S::FrostTree;
    case 226: case 318: case 319: case 320: case 321: case 322: case 323:
    case 324: case 325: case 330: case 2530: case 2998:return S::Shrub;
    case 220:case 221:case 222:case 223:case 2531:case 2529:
    case 6407:case 6408:case 6409:return S::Reed;
    case 260:case 261:case 262:case 263:case 1165:case 1166:case 1167:case 1168:
    case 1275:case 1276:case 3293:return S::Boulder;
    case 2527:case 2528:return S::Cactus;
    case 849:case 850:case 1442:case 2182:case 2183:case 2212:case 2263:case 2264:
    case 599:case 600:case 1605:case 1828:return S::Column;
    case 342:case 400:case 1529:case 54:return S::Barrel;
    case 374:case 419:case 409:return S::Box;
    case 106:case 107:case 108:return S::Bench;
    }
    if((i>=700 && i<=703) || i==346 || i==348 || (i>=5782 && i<=5788) ||
       (i>=5841 && i<=5843) || (i>=5848 && i<=5853) || (i>=4041 && i<=4043)) return S::Floor;
    if(i>=4306 && i<=4346) return S::Lab;
    if((i>=5984 && i<=5989) || (i>=5995 && i<=6001) || (i>=6026 && i<=6029)) return S::Sandbags;
    if((i>=3062 && i<=3067) || (i>=3096 && i<=3103)) return S::Outcrop;
    if(i>=1272 && i<=1274) return S::Boulder;
    if((i>=753 && i<=759) || (i>=2990 && i<=2995)) return S::Reed;
    if((i>=214 && i<=218) || (i>=308 && i<=313)) return S::Fence;
    if((i>=3667 && i<=3675) || (i>=3573 && i<=3583)) return S::Ice;
    if(i>=1324 && i<=1326) return S::Floor;
    if((o.wall==1 || o.wall==2) && img.height>img.width*.56f) return S::Wall;
    return S::Body;
}
#include "WorldRelief.inl"
#include "WorldScatter.inl"
#include "WorldCrags.inl"
#include "WorldCitadel.inl"
void buildLayout() {
    // Older tower files use standing-figure images for ground borders and
    // narrow wall strips that are stored separately in the later set.
    bool alternateTower=std::any_of(scene.objects.begin(),scene.objects.end(),[](const MapObject& o){
        return !o.view && (o.sprite==3512 || o.sprite==3513);
    });
    groupPortals();
    region=winter.id && lodge.id && heath.id && canopy.id && reliquary.id?terrainRegion(scene.zone):Region::Ordinary;
    if(region==Region::Roof && (scene.width!=17 || scene.height!=25 || cell(0,0).image!=6447))
        region=Region::Ordinary;
    climate=environment(scene.zone);
    boundary.assign(scene.cells.size(),0);
    std::vector<unsigned char> mask(scene.cells.size());
    for(size_t i=0;i<mask.size();i++) mask[i]=scene.cells[i].portal?255:0;
    Image triggers{mask.data(),scene.width,scene.height,1,PIXELFORMAT_UNCOMPRESSED_GRAYSCALE};
    portalMask=LoadTextureFromImage(triggers);
    scene.layout={};
    std::unordered_map<unsigned,int> indices;
    std::unordered_map<unsigned,std::vector<size_t>> groups;
    for(const auto& o:scene.objects) {
        auto it=indices.emplace(o.sprite,int(swatches.size()));
        if(it.second) {
            swatches.emplace_back();
            swatches.back().id=o.sprite;
            readSwatch(swatches.back());
        }
        int n=it.first->second;
        const auto& img=swatches[n];
        if(!img.valid) { ++scene.layout.missing;continue; }
        if(img.width<=0 || img.height<=0) { ++scene.layout.empty;continue; }
        if(o.left+img.width<=0 || o.top+img.height<=0 || o.left>=scene.width*tileW ||
           (o.top>=scene.height*tileH && o.view>=scene.height)) {
            ++scene.layout.outside;continue;
        }
        Shape shape=shapeOf(o,img);
        float w=img.width/float(tileW),h=img.height/float(tileH);
        float x=o.left/float(tileW)-.5f+w*.5f,top=o.top/float(tileH)-.5f;
        float z=float(o.view),slope=0,depth=std::min(w*.68f,2.6f);
        unsigned id=o.sprite;
        bool towerSlab=false;
        if(region!=Region::Glacier && o.view && id>=3496 && id<=3583) {
            bool statue=alternateTower?(id==3524 || id==3525):(id==3512 || id==3513);
            bool sconce=alternateTower?(id==3540 || id==3541):(id==3528 || id==3529);
            bool panel=alternateTower?(id>=3548 && id<=3583):(id>=3536 && id<=3571);
            if(statue) {
                shape=Shape::Statue;
                w=1.56f;
                x=o.left/float(tileW)-.5f+w*.5f;
                depth=1.05f;
            } else if(id<=3503 && (z-top)>8.f) {
                // Full-height corner stones and broad wall panels have an
                // X coordinate in the wall field, not a direction flag.
                towerSlab=id>=3498 && id<=3501;
                shape=towerSlab?Shape::Gallery:Shape::GalleryPier;
                if(!towerSlab) {
                    w=std::min(1.45f,w);
                    depth=w;
                }
            } else if(sconce) shape=Shape::Sconce;
            else if(panel && (o.wall==1 || o.wall==2)) {
                shape=Shape::Gallery;
                // Strips are cut at their authored x positions. A border
                // slice is at most one sector wide, even for a wider image.
                if(w>1) {x-=.5f*(w-1);w=1;}
            }
        }
        if(shape==Shape::Floor || (shape==Shape::Joined && !o.view)) {
            z=top+h*.5f;
            depth=h;
            ++scene.layout.surfaces;
        } else {
            if(shape==Shape::Wall || shape==Shape::Gallery || shape==Shape::Cellar || shape==Shape::Fence || shape==Shape::Sandbags) {
                // The 2D wall test uses x-y or x+y through the original
                // left sector and viewpoint. Split pieces share that line.
                slope=o.wall==1 ? 1.f : o.wall==2 ? -1.f : 0.f;
                if(towerSlab) slope=id%2?1.f:-1.f;
                z+=slope*(x-int(o.left/tileW));
                depth=shape==Shape::Fence || (img.id>=5884 && img.id<=5887) ||
                    (img.id>=895 && img.id<=906) ? .12f:std::min(.94f,.42f+w*.15f);
                if(shape==Shape::Sandbags) { z=float(o.view); depth=.5f; }
                ++scene.layout.walls;
            } else ++scene.layout.models;
            if(shape==Shape::LampPost || shape==Shape::Well || shape==Shape::Sconce || shape==Shape::Rack) mapLights.push_back({x,z});
            // One upright unit occupies 48 source pixels. Avoid scaling
            // successive sections of a facade by a random height.
            h=std::max(.12f,(z-top)*tileH/tileW);
            if(shape==Shape::GalleryPier) h=3.96f;
        }
        if(o.group!=0xffffffffu && shape!=Shape::Floor && shape!=Shape::Joined) groups[o.group].push_back(layout.size());
        layout.push_back({shape,n,o.key,x,z,w,h,slope,depth});
    }
    // An image group can be a wall split into painter-order strips, or
    // several slices of one freestanding object. Keep unrelated groups
    // separate, even when the resource uses the same art more than once.
    for(auto& entry:groups) {
        auto& members=entry.second;
        if(members.size()<2 || members.size()>32) continue;
        std::sort(members.begin(),members.end(),[](size_t a,size_t b){return layout[a].x<layout[b].x;});
        Placement& start=layout[members.front()];
        auto& end=layout[members.back()];
        float left=start.x-start.w*.5f,right=end.x+end.w*.5f,z=0,maxH=0;
        unsigned id=swatches[start.swatch].id;
        bool ok=true;
        for(size_t i=0;i<members.size();i++) {
            const auto& cur=layout[members[i]];
            const auto& prev=layout[members[i?i-1:0]];
            if(cur.shape!=start.shape || cur.slope!=start.slope ||
               (i && fabsf(cur.x-prev.x-(cur.w+prev.w)*.5f)>.05f) || fabsf(cur.z-prev.z)>2.1f) ok=false;
            z+=cur.z;
            maxH=std::max(maxH,cur.h);
        }
        if(start.shape==Shape::Furniture && id==3271 && members.size()==2 &&
           end.shape==Shape::Furniture && swatches[end.swatch].id==3272 && fabsf(end.x-start.x)<3.f) {
            start.x=(left+right)*.5f;
            start.w=right-left;
            start.z=z*.5f;
            start.depth=1.25f;
            end.shape=Shape::Joined;
            continue;
        }
        // The large ridge tents have two painter-order strips. Leave a
        // partial group intact if the matching half is missing.
        if((id==1203 || id==1205) && members.size()==2 &&
           swatches[end.swatch].id==id+1 && fabsf(end.z-start.z)<7.f &&
           fabsf(start.x+start.w*.5f-(end.x-end.w*.5f))<.08f) {
            start.shape=Shape::Tent;
            start.x=(left+right)*.5f;start.z=z*.5f;
            start.w=right-left;start.depth=start.w*.67f;
            start.h=std::min(maxH,start.w*.32f);
            start.slope=0;
            end.shape=Shape::Joined;
            continue;
        }
        // The sort direction and height vary across the eight/five/six
        // slices of one pipe pile. Require the entire authored sequence.
        size_t pipes=(id==6047 || id==6055)?8:id==6063?5:id==6068?6:0;
        if(pipes==members.size()) {
            bool complete=true;
            for(size_t i=0;i<pipes;i++) {
                const auto& cur=layout[members[i]];
                if(swatches[cur.swatch].id!=id+i || fabsf(cur.z-start.z)>6.f ||
                   (i && cur.x-layout[members[i-1]].x>1.1f)) complete=false;
            }
            if(complete) {
                start.shape=Shape::Pipes;
                start.x=(left+right)*.5f;start.w=right-left;
                start.h=maxH;start.z=z/pipes;start.depth=start.w*.78f;start.slope=0;
                for(size_t i=1;i<pipes;i++) layout[members[i]].shape=Shape::Joined;
                continue;
            }
        }
        if(!ok) continue;
        z/=members.size();
        bool pier=(id==5838 || id==5857 || id==5854) && members.size()==3;
        if(pier || start.shape==Shape::Outcrop || start.shape==Shape::Boulder || start.shape==Shape::Lab || id==2524) {
            start.x=(left+right)*.5f;start.w=right-left;
            start.h=maxH;start.z=z;start.slope=0;
            start.depth=start.w*.7f;
            if(pier) start.shape=Shape::BrickPier;
            if(id==2524) start.shape=Shape::Bare;
            for(size_t i=1;i<members.size();i++) layout[members[i]].shape=Shape::Joined;
        } else if(start.slope && fabsf(end.z-start.z-start.slope*(end.x-start.x))<1.1f) {
            // The depth-sort field is rounded to a sector. Use a common
            // intercept for contiguous strips, preserving their pixel UVs.
            for(auto index:members) {
                auto& q=layout[index];
                float depth=z+q.slope*(q.x-(left+right)*.5f);
                q.h=std::max(.12f,q.h+(depth-q.z)*.5f);
                q.z=depth;
            }
        }
    }
    joinPanels();
    // Matching left/right chapel pieces touch at the same pixel column.
    // Fuse only real pairs. A missing half retains its own projected mesh.
    for(auto& left:layout) if(left.shape==Shape::Abbey) {
        float seam=left.x+left.w*.5f;
        auto right=std::find_if(layout.begin(),layout.end(),[&](const Placement& b){
            return b.shape==Shape::EastWing && swatches[b.swatch].id==swatches[left.swatch].id+1 &&
                fabsf(b.x-b.w*.5f-seam)<.03f && fabsf(b.z-left.z)<3;
        });
        if(right==layout.end()) { left.shape=Shape::Body;continue; }
        left.x=seam;
        left.z=(left.z+right->z)*.5f;
        left.w+=right->w;left.depth=left.w*.58f;
        left.h=std::max(left.h,right->h);
        right->shape=Shape::Joined;
        for(float sign:{-1.f,1.f})
            mapLights.push_back({left.x+sign*left.w*.18f,left.z+sign*left.w*.18f});
    }
    for(auto& p:layout) if(p.shape==Shape::EastWing && p.w>0) p.shape=Shape::Body;
    if(region==Region::Catacomb) {
        for(const auto& p:layout) if(p.shape==Shape::Column && p.h>2.8f) {
            float offset=(.37f*p.w+.386f)*.707107f;
            for(float sign:{-1.f,1.f}) mapLights.push_back({p.x+sign*offset,p.z+sign*offset});
        }
    }
    for(const auto& p:layout) if(p.shape==Shape::Furniture) {
        unsigned id=swatches[p.swatch].id;
        if(id==379 || id==386 || id==3271 || id==3278 || (id>=467 && id<=469))
            mapLights.push_back({p.x+.23f*p.w,p.z-.23f*p.w});
    }
    bakeContact();
    buildRelief();
    buildRifts();
    buildBluffs();
    packAtlas();
    for(auto& p:layout) {
        unsigned id=swatches[p.swatch].id;
        if(p.shape==Shape::Floor && (id==621 || id==622)) {
            p.shape=Shape::Stair;
            p.h=.095f;
        }
        if(p.shape==Shape::Floor && (id==5729 || id==5730)) {
            p.shape=Shape::Kerb; p.h=.072f;
        }
    }
    if(region==Region::Roof || !scene.objects.empty()) return;
    for(int z=0;z<scene.height;z++) for(int x=0;x<scene.width;x++) {
        if(!(cell(x,z).block&2) || cell(x,z).portal) continue;
        bool edge=false;
        for(int i:{-1,1}) {
            if(inside(x+i,z) && !(cell(x+i,z).block&2)) edge=true;
            if(inside(x,z+i) && !(cell(x,z+i).block&2)) edge=true;
        }
        if(edge) boundary[z*scene.width+x]=1;
    }
}
// The sprite is projected onto both sides of a solid, using the authored
// pixel origin for UVs. Thickness is perpendicular to the MAP wall direction.
void wallMesh(const Placement& p,const Swatch& s) {
    const float dz=p.depth*.5f/sqrtf(1+p.slope*p.slope);
    const float half=p.w*.5f+.009f;
    Color stone={255,255,0,255},cap={0,255,0,255};
    auto vertex=[&](float side,float end,bool top,bool edge=false) {
        float dx=end*half;
        float y=top?p.h+dx*p.slope*.5f:-.04f;
        float v=top?0.f:unit((p.h+dx*p.slope*.5f)*48.f/s.height);
        V pos={p.x+dx-side*dz*p.slope,y,p.z+dx*p.slope+side*dz};
        vert(pos,s.uv(.5f+end*(edge?.41f:.5f),v,true),edge?cap:stone);
    };
    for(float k:{1.f,-1.f}) {
        vertex(k,-1,false);vertex(k,1,false);vertex(k,1,true);vertex(k,-1,true);
        vertex(-1,k,false,true);vertex(1,k,false,true);vertex(1,k,true,true);vertex(-1,k,true,true);
    }
    vertex(-1,-1,true);vertex(-1,1,true);vertex(1,1,true);vertex(1,-1,true);
}
// Loft the source silhouette into closed octagonal rings. In particular,
// do not rotate authored objects to face the camera when orbiting.
void loft(const Placement& p,const Swatch& s,bool near) {
    constexpr int sides=8;
    struct Point {V at;U tex;};
    Point prev[sides],next[sides];
    int step=near?1:3;
    for(int j=0;j<=Swatch::slices;j+=step) {
        auto row=s.profile[j];
        float v=float(j)/Swatch::slices;
        float mid=.5f*(row.left+row.right),r=(row.right-row.left)*.5f;
        float extent=std::min(p.depth*.5f,r*p.w);
        for(int k=0;k<sides;++k) {
            float a=tau*k/sides;
            float u=mid+cosf(a)*r*.97f;
            next[k]={{p.x+(u-.5f)*p.w,p.h*(1-v),p.z+sinf(a)*extent},s.uv(u,v,true)};
        }
        auto put=[](const Point& x) {vert(x.at,x.tex,WHITE);};
        for(int k=0;k<sides;k++) {
            int i=(k+1)%sides;
            if(j) { put(prev[k]);put(prev[i]);put(next[i]);put(next[k]); }
            if(j==0 || j==Swatch::slices) {
                Point center{{p.x+(mid-.5f)*p.w,p.h*(1-v),p.z},s.uv(mid,v,true)};
                put(center);put(next[k]);put(next[i]);put(center);
            }
        }
        std::copy_n(next,sides,prev);
    }
}
void floorInlay(const Placement& p,const Swatch& s) {
    float y=.004f+.000018f*(p.key%241);
    Color tint=WHITE;
    if(region==Region::Crypt && ((s.id>=3601 && s.id<=3612) || (s.id>=3619 && s.id<=3630))) tint.r=0;
    if(region==Region::Grotto && s.id>=3181 && s.id<=3225) tint.r=64;
    if(region==Region::Cinder && s.id>=6387 && s.id<=6396) tint.r=128;
    if(region==Region::Dais) {
        if(s.id>=6572 && s.id<=6605) tint.r=s.id<6580?0:s.id<6590?64:s.id<6599?128:172;
        if(s.id==6612) y=.036f;
    }
    if(region==Region::Catacomb && s.id>=1130 && s.id<=1133) tint.r=0;
    if(region==Region::Crypt && s.id==3645) y=.033f;
    if(s.id>=5704 && s.id<=5709) tint.b=128;
    if(s.id>=5710 && s.id<=5722) { tint.b=0; y+=.022f; }
    for(int corner:{0,1,3,2}) {
        float u=float(corner&1),v=float(corner>>1);
        vert({p.x+(u-.5f)*p.w,y,p.z+(v-.5f)*p.depth},s.uv(u,v,false),tint);
    }
}
#include "WorldLandmarks.inl"
#include "WorldCourtyard.inl"
#include "WorldCanvas.inl"
void modelAt(const Placement& p,bool near) {
    unsigned seed=hash(p.key);
    float w=p.w,h=p.h;
    V root{p.x,region==Region::Grotto?0.f:decorHeight(p.x,p.z),p.z};
    place(root);
    using S=Shape;
    switch(p.shape) {
    case S::Cart:
        place(root,-PI*.25f,std::max(.78f,std::min(w/3.38f,1.17f)));
        wagon(near && !depthPass);
        break;
    case S::Pens:
        place(root,PI*.25f);
        animalPens(swatches[p.swatch].id==516,near && !depthPass);
        break;
    case S::Rack:
        place(root,PI*.25f,std::max(.82f,std::min(w/3.37f,1.21f)));
        hangingPots(near && !depthPass);
        break;
    case S::Pipes: {
        unsigned id=swatches[p.swatch].id;
        bool large=id==6047 || id==6055;
        place(root,id==6047 || id==6063?-PI*.25f:PI*.25f,w/(large?7.1f:5.f));
        pipeStack(large,near && !depthPass);
        break;
    }
    case S::Salvage:salvage(root,swatches[p.swatch].id,w,h,seed,near && !depthPass);break;
    case S::Tyres:roadTyres(w,h,swatches[p.swatch].id,near);break;
    case S::Wreck: {
        unsigned id=swatches[p.swatch].id;
        float turn=id==183?-.75f:id==184?.75f:id==185?.25f:-.25f;
        place(root,turn*PI,w/3.46f);
        oldCar(id,near && !depthPass);
        break;
    }
    case S::Notices:
        place(root,swatches[p.swatch].id==3007?PI*.25f:-PI*.25f);
        posterColumn(w,h);
        break;
    case S::Furniture:roomFurniture(p,root,swatches[p.swatch].id,seed,near);break;
    case S::Gallery:galleryWall(p,swatches[p.swatch].id,near);break;
    case S::GalleryPier:galleryPier(w,h,near);break;
    case S::Stair:stairwell(root,w,swatches[p.swatch].id);break;
    case S::Sconce:place(root,PI*.25f);sconce(h);break;
    case S::Kerb:kerb(p,swatches[p.swatch].id==5729?1:-1);break;
    case S::Cellar:dungeonPanel(p,swatches[p.swatch].id,near);break;
    case S::Vessel:jar(w,h,swatches[p.swatch].id);break;
    case S::Tent: {
        unsigned id=swatches[p.swatch].id;
        place(root,id==1201 || id==1203?PI*.25f:-PI*.25f);
        fieldTent(id,w,h,near && !depthPass);
        break;
    }
    case S::Kiosk:place(root,PI*.25f);callBox(w,h,swatches[p.swatch].id==81);break;
    case S::Outcrop: {
        unsigned id=swatches[p.swatch].id;
        bool lip=region==Region::Mine && id>=1272 && id<=1274;
        outcrop(seed,w*(lip?.68f:1.f),h*(lip?.51f:1.f),id>=3096,near && !depthPass && region!=Region::Mine);
        break;
    }
    case S::Well:well(w,h,swatches[p.swatch].id==349);break;
    case S::Lab:laboratory(p,swatches[p.swatch].id);break;
    case S::Cask: {
        unsigned id=swatches[p.swatch].id;
        place(root,id==345?PI/4:-PI/4);
        cooperage(id,seed,w*.31f,w,near);
        break;
    }
    case S::BrickPier: {
        float r=w*.65f;
        place(root,PI*.25f);
        box({0,h*.47f,0},{r,h*.94f,r},rgb(0xbb6945),Stone);
        for(float y:{.15f,h-.28f,h-.12f})
            box({0,y,0},{r+.18f,.17f,r+.18f},rgb(0x856355),Stone);
        box({0,h,0},{r+.24f,.12f,r+.24f},rgb(0xe6ad76),Stone);
        break;
    }
    case S::Abbey:abbey(root,w*.30f,h);break;
    case S::Sandbags:sandbags(p);break;
    case S::Statue: {
        bool reverse=swatches[p.swatch].id%2;
        place(root,reverse?-PI/4:PI/4);
        sentinel(h,w,reverse);break;
    }
    case S::Stump:
        fallenTrunk(seed,w,h,swatches[p.swatch].id==327,near);break;
    case S::SandPile:
        clump({0,h*.26f,0},w*.49f,h*.86f,w*.31f,rgb(0xb1875d),seed,true);break;
    case S::Oak:case S::Autumn:
        place(root,rand01(seed)*tau,std::min(1.f+rand01(seed+3)*.088f,std::min(w/3.51f,h/4.14f)));
        groveTree(seed,p.shape==S::Autumn,near);break;
    case S::Bare:case S::FrostTree:
        place(root,rand01(seed)*tau);
        winterTree(seed,h,w,p.shape==S::FrostTree,near && !depthPass);
        break;
    case S::Shrub:
        if(h>w*1.3f) {
            float width=std::min(h*.8f,1.45f*w);
            for(int i=0;i<5;i++) {
                float a=i*2.4f;
                V tip={.28f*width*cosf(a),h*(.38f+.102f*i),.24f*width*sinf(a)};
                shaft({0,-.05f,0},tip,.055f,.014f,rgb(0x654532),5,Wood);
                clump(tip,width*.35f,h*.218f,width*.33f,shade(rgb(0x658c41),.71f+i*.11f),seed+i*3);
            }
            break;
        }
        clump({0,h*.29f,0},w*.45f,h*.75f,w*.32f,rgb(seed%2?0x558239:0x709439),seed);
        if(near) clump({w*.23f,h*.43f,w*.08f},w*.29f,h*.52f,w*.24f,rgb(0x97ad46),seed+9);
        break;
    case S::Reed:
        place(root,rand01(seed)*tau);
        if(near && !depthPass) rushes(seed,std::min(.85f,std::max(w*.3f,h*.83f)),swatches[p.swatch].id);
        else grassTuft(seed,std::min(1.75f,std::max(w*.52f,h*1.6f)),false);
        break;
    case S::Ice:
        if(region==Region::Glacier) {
            shardCluster(seed,w,std::min(3.1f,h*1.32f+.21f),near);
            break;
        }
        [[fallthrough]];
    case S::Boulder:
        clump({0,h*.35f,0},w*.5f,h*.83f,w*.4f,
            rgb(p.shape==S::Ice?0x9de8ee:seed%2?0x978676:0x837974),seed,true);
        if(near && !depthPass && p.shape==S::Boulder) {
            for(int i=0;i<5;i++) {
                float a=i*2.4f,b=w*(.37f+.14f*rand01(seed+i));
                place({root.x+cosf(a)*b,root.y,root.z+sinf(a)*b},a);
                stoneChip(seed+i,w*.18f,w*.14f,h*.29f);
            }
        }
        if(p.shape==S::Ice) for(int j=-1;j<=1;j++)
            shaft({j*w*.21f,0,0},{j*w*.28f,h*(j?1:1.5f),.07f},.24f*w,0,
                rgb(j?0xa9dbea:0xe2faf7),5);
        break;
    case S::Column: {
        bool shrine=cryptPier(swatches[p.swatch].id) || swatches[p.swatch].id==599 || swatches[p.swatch].id==600;
        place(root,PI*.25f);
        pillar(w,h,near,shrine);
        if(region==Region::Catacomb && h>2.8f && !depthPass) votiveLamp(p,near);
        break;
    }
    case S::Fence: {
        float length=w*sqrtf(1+p.slope*p.slope);
        place(root,-atanf(p.slope));
        for(float t:{.28f,.71f}) box({0,h*t,0},{length,.095f,.1f},rgb(0x553626),Wood);
        for(int i=-1;i<=1;++i) {
            float x=i*length/3;
            box({x,.44f*h,.07f},{length*.23f,h*.9f,.085f},rgb(0x9e6238),Wood);
            shaft({x,h*.87f,.07f},{x,h+.08f,.07f},length*.14f,.01f,rgb(0xc78c54),4,Wood,.5f);
        }
        break;
    }
    case S::LampPost:
        if(swatches[p.swatch].id==3006) {
            place(root,PI/4,h/3.23f);
            if(model(Lamp)) break;
        }
        place(root,PI/4,h/1.96f);waysideLight(near && !depthPass);break;
    case S::FirePlug:model(Hydrant);break;
    case S::Barrel: {
        unsigned id=swatches[p.swatch].id;
        if(id==400) {
            float r=std::min(w*.238f,h*.431f);
            for(int i:{-1,0,1}) {
                place(Vector3Add(root,{i*1.05f*r,0,(i?.72f:-1.12f)*r}),i*1.24f);
                cooperage(id,seed+i,r,h*.92f,near);
            }
        } else {
            place(root,rand01(seed)*tau);
            cooperage(id,seed,std::min(w*.47f,h*.54f),h,near);
        }
        break;
    }
    case S::Box: {
        unsigned id=swatches[p.swatch].id;
        place(root,id==408 || id==410?-PI/4:PI/4,std::min(1.82f,w/1.12f));
        crate();
        break;
    }
    case S::Bench: {
        unsigned id=swatches[p.swatch].id;
        place(root,id==107?PI/4:-PI/4);
        Color iron=rgb(0x41343b),plank=rgb(id==106?0x5c4435:0xb57139);
        for(float a:{-.2f,0.f,.2f}) box({0,.49f,a},{w,.075f,.18f},plank,Wood);
        for(int i:{-1,1}) {
            float x=w*.41f*i;
            for(int j:{-1,1}) shaft({x,0,.27f*j},{x*.96f,.49f,.18f*j},.041f,.062f,iron,6);
            box({x,.417f,0},{.086f,.086f,.64f},iron);
            if(id==106) continue;
            shaft({x,.39f,-.214f},{x,.98f,-.369f},.04f,.039f,iron,6);
            shaft({x,.51f,.211f},{x,.695f,.172f},.031f,.03f,iron,6);
            shaft({x,.695f,.172f},{x,.695f,-.298f},.03f,.03f,iron,6);
            if(i==1) for(int j=0;j<3;++j)
                box({0,.634f+j*.141f,-.23f-.038f*j},{w,.122f,.062f},shade(plank,.92f+.094f*j),Wood);
        }
        break;
    }
    case S::Cactus:
        shaft({0,0,0},{0,h,0},w*.16f,w*.13f,rgb(0x408456),7);
        for(float i:{-1.f,1.f}) {
            shaft({0,h*.38f,0},{i*w*.32f,h*.47f,0},w*.1f,w*.1f,rgb(0x579758),7);
            shaft({i*w*.32f,h*.47f,0},{i*w*.32f,h*(.76f+.1f*i),0},w*.11f,w*.09f,rgb(0x679f55),7);
        }
        break;
    default: break;
    }
}
#include "WorldRoof.inl"
void drawLayout() {
    if(region==Region::Roof) landingPad();
    drawBluffs();
    drawRimDetails();
    // Immediate batches must use the same texture for every quad.
    if(mapAtlas.id) {
        rlSetTexture(mapAtlas.id);
        for(const auto& p:layout) {
            if(p.shape!=Shape::Wall && p.shape!=Shape::Floor && p.shape!=Shape::Body) continue;
            float margin=std::max(p.w,p.depth)*.8f+1;
            float d=distance2(p.x,p.z);
            if(d>sq((depthPass?20.f:27.f)+margin) || !visible(p.x,p.z,margin)) continue;
            const auto& s=swatches[p.swatch];
            if(p.shape==Shape::Floor) {
                if(!depthPass && !scattered(s.id) && !bankArt(s.id) && !towerTrim(s.id) && !towerFloor(p,s.id)) floorInlay(p,s);
            } else if(p.shape==Shape::Wall) wallMesh(p,s);
            else loft(p,s,d<sq(12));
        }
        rlSetTexture(materials.id);
    }
    for(const auto& p:layout) {
        if(p.shape==Shape::Floor) {
            unsigned id=swatches[p.swatch].id;
            if(!depthPass && towerTrim(id) && visible(p.x,p.z,2) && distance2(p.x,p.z)<sq(24)) towerFloor(p,id);
            if(!depthPass && scattered(id) && visible(p.x,p.z,2)) patchDetails(p,id,distance2(p.x,p.z));
            continue;
        }
        if(p.shape==Shape::Body || p.shape==Shape::Joined) continue;
        float d=distance2(p.x,p.z);
        if(d>sq(depthPass?21:26) || !visible(p.x,p.z,p.w+1.f)) continue;
        if(p.shape==Shape::Wall) {
            const auto& s=swatches[p.swatch];
            if(p.h>1 && p.w<2.5f && (s.solid || p.depth<.2f) && d<sq(19))
                wallTrim(p,p.depth<.2f);
        } else modelAt(p,d<sq(12));
    }
    if(depthPass) return;
    understory();
    for(const auto& fx:scene.effects) {
        float x=fx.left/float(tileW)-.5f,z=fx.top/float(tileH)-.5f;
        if(distance2(x,z)>sq(17) || !visible(x,z,1)) continue;
        float y=fx.view>z && fx.view-z<14?(fx.view-z)*.5f:0;
        if(y>0) z=float(fx.view);
        place({x,heightAt(x,z)+y+.04f,z});
        for(int i=0;i<4;i++) {
            float t=fmodf(clockTime*.76f+i*.25f+rand01(fx.frame),1.f);
            float a=t*6.28f+i*1.4f;
            V v{.12f*cosf(a),t*.47f,.12f*sinf(a)};
            shaft(v,{v.x,v.y+.07f,v.z},.028f*(1-t),0,rgb(fx.blend==3?0x80dded:0xffc06d),4,Lit);
        }
    }
}
