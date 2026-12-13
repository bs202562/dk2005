// A single per-zone atlas. Each MAP instance keeps its own origin, drawing
// order and wall direction. Geometry and textures are shared by sprite ID.
enum class Shape { Floor, Wall, Body, Oak, Autumn, Bare, FrostTree, Shrub,
    Reed, Boulder, Column, Fence, LampPost, FirePlug, Barrel, Box, Bench, Cactus, Ice, Sandbags, Abbey, EastWing, Statue, Stump, SandPile, BrickPier, Well, Lab, Cask, Joined };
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
    return {indoor?1.f:0.f,(z>=1410 && z<=1413)?1.f:0.f,
            (z>=71 && z<=75)?1.f:0.f,z==1311?1.f:0.f};
}
U Swatch::uv(float u,float v,bool raised) const {
    return {(raised?6.f:4.f)+(sx+.5f+u*(sw-1))/mapAtlas.width,
            (sy+.5f+v*(sh-1))/mapAtlas.height};
}
void releaseLayout() {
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
    if(mapAtlas.id) SetTextureFilter(mapAtlas,TEXTURE_FILTER_BILINEAR);
    else ++scene.layout.missing;
}
Shape shapeOf(const MapObject& o,const Swatch& img) {
    // Viewpoint 0 is explicitly drawn before creatures by the original client.
    using S=Shape;
    unsigned i=o.sprite;
    if(!o.view || o.top>=int((o.view+1)*tileH)) return S::Floor;
    switch(i) {
    case 0: case 1: case 2: case 3: case 1538: return S::LampPost;
    case 39: case 42: return S::FirePlug;
    case 225:return S::Bare;
    case 694:case 349:return S::Well;
    case 345:case 347:return S::Cask;
    case 687:return S::Barrel;
    case 788:case 790:return S::Abbey;
    case 789:case 791:return S::EastWing;
    case 3512:case 3513:return S::Statue;
    case 327:case 329:return S::Stump;
    case 1018:case 1019:case 380:case 423:return S::SandPile;
    case 328:return S::Bare;
    case 3138:case 3139:case 3140:case 3060:case 3061:return S::Boulder;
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
    if((i>=5984 && i<=5989) || (i>=5995 && i<=6001) || i==6026 || i==6027) return S::Sandbags;
    if((i>=3062 && i<=3067) || (i>=3099 && i<=3104) || (i>=1272 && i<=1274)) return S::Boulder;
    if((i>=753 && i<=759) || (i>=2990 && i<=2995)) return S::Reed;
    if((i>=214 && i<=218) || (i>=308 && i<=313)) return S::Fence;
    if((i>=3667 && i<=3675) || (i>=3573 && i<=3583)) return S::Ice;
    if(i>=1324 && i<=1326) return S::Floor;
    if((o.wall==1 || o.wall==2) && img.height>img.width*.56f) return S::Wall;
    return S::Body;
}
void buildLayout() {
    groupPortals();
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
        if(shape==Shape::Floor) {
            z=top+h*.5f;
            depth=h;
            ++scene.layout.surfaces;
        } else {
            if(shape==Shape::Wall || shape==Shape::Fence || shape==Shape::Sandbags) {
                // The 2D wall test uses x-y or x+y through the original
                // left sector and viewpoint. Split pieces share that line.
                slope=o.wall==1 ? 1.f : o.wall==2 ? -1.f : 0.f;
                z+=slope*(x-int(o.left/tileW));
                depth=shape==Shape::Fence || (img.id>=5884 && img.id<=5887) ||
                    (img.id>=895 && img.id<=906) ? .12f:std::min(.94f,.42f+w*.15f);
                if(shape==Shape::Sandbags) { z=float(o.view); depth=.5f; }
                ++scene.layout.walls;
            } else ++scene.layout.models;
            if(shape==Shape::LampPost || shape==Shape::Well) mapLights.push_back({x,z});
            // One upright unit occupies 48 source pixels. Avoid scaling
            // successive sections of a facade by a random height.
            h=std::max(.12f,(z-top)*tileH/tileW);
        }
        if(o.group!=0xffffffffu && shape!=Shape::Floor) groups[o.group].push_back(layout.size());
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
        if(!ok) continue;
        z/=members.size();
        bool pier=(id==5838 || id==5857 || id==5854) && members.size()==3;
        if(pier || start.shape==Shape::Boulder || start.shape==Shape::Lab || id==2524) {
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
    packAtlas();
    if(!scene.objects.empty()) return;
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
    for(int corner:{0,1,3,2}) {
        float u=float(corner&1),v=float(corner>>1);
        vert({p.x+(u-.5f)*p.w,y,p.z+(v-.5f)*p.depth},s.uv(u,v,false),WHITE);
    }
}
#include "WorldLandmarks.inl"
void modelAt(const Placement& p,bool near) {
    unsigned seed=hash(p.key);
    float w=p.w,h=p.h;
    V root{p.x,0,p.z};
    place(root);
    using S=Shape;
    switch(p.shape) {
    case S::Well:well(w,h,swatches[p.swatch].id==349);break;
    case S::Lab:laboratory(p,swatches[p.swatch].id);break;
    case S::Cask: {
        place(root,swatches[p.swatch].id==345?PI/4:-PI/4);
        float r=w*.31f;
        shaft({-w*.5f,r,0},{w*.5f,r,0},r,r,rgb(0xad6937),10,Wood);
        for(float sign:{-1.f,1.f}) {
            shaft({w*.36f*sign,r,0},{w*.42f*sign,r,0},r+.016f,r+.016f,rgb(0x3c4352),10);
            shaft({w*.5f*sign,r,0},{w*.506f*sign,r,0},r*.93f,r*.93f,rgb(0xc28a51),10);
        }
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
    case S::Statue:place(root,swatches[p.swatch].id==3512?PI/4:-PI/4);sentinel(h,w,swatches[p.swatch].id==3513);break;
    case S::Stump:
        shaft({0,-.04f,0},{0,h,0},w*.43f,w*.25f,rgb(0x714c36),7,Wood);
        shaft({0,h,0},{0,h+.02f,0},w*.25f,w*.25f,rgb(0xd5ad70),7);break;
    case S::SandPile:
        clump({0,h*.26f,0},w*.49f,h*.86f,w*.31f,rgb(0xb1875d),seed,true);break;
    case S::Oak:case S::Autumn:
        place(root,rand01(seed)*tau,std::min(w/3.15f,h/3.6f));
        groveTree(seed,p.shape==S::Autumn,near);break;
    case S::Bare:case S::FrostTree:
        place(root,rand01(seed)*tau,h/4.1f);
        model(Ash);
        if(p.shape==S::FrostTree) {
            for(int j=0;j<3;j++) clump({0,2.4f+j*.65f,0},1.33f-j*.31f,.81f,
                1.25f-j*.27f,rgb(j==2?0xe2f7f8:0xa6ced9),seed+7*j);
        }
        break;
    case S::Shrub:
        clump({0,h*.29f,0},w*.45f,h*.75f,w*.32f,rgb(seed%2?0x558239:0x709439),seed);
        if(near) clump({w*.23f,h*.43f,w*.08f},w*.29f,h*.52f,w*.24f,rgb(0x97ad46),seed+9);
        break;
    case S::Reed:
        place(root,rand01(seed)*tau);
        grassTuft(seed,std::max(w*.6f,h*2.f),seed%5==0);break;
    case S::Ice:case S::Boulder:
        clump({0,h*.35f,0},w*.5f,h*.83f,w*.4f,
            rgb(p.shape==S::Ice?0x9de8ee:seed%2?0x978676:0x837974),seed,true);
        if(p.shape==S::Ice) for(int j=-1;j<=1;j++)
            shaft({j*w*.21f,0,0},{j*w*.28f,h*(j?1:1.5f),.07f},.24f*w,0,
                rgb(j?0xa9dbea:0xe2faf7),5);
        break;
    case S::Column: {
        float r=w*.35f;
        Color stone=rgb(0xb09b82);
        shaft({0,.09f,0},{0,h,0},r,r*.85f,stone,8,Stone);
        for(float t:{.13f,h-.13f}) {
            box({0,t,0},{w,.26f,w},rgb(0x77695f),Stone);
            box({0,t+(t>.2f?-.16f:.16f),0},{w*.83f,.086f,w*.83f},rgb(0xd5b175));
        }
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
    case S::LampPost:place(root,PI/4,h/1.96f);waysideLight();break;
    case S::FirePlug:model(Hydrant);break;
    case S::Barrel: {
        float r=std::min(w*.47f,h*.49f);
        shaft({0,0,0},{0,h*.55f,0},r*.88f,r,rgb(0x99562e),10,Wood);
        shaft({0,h*.55f,0},{0,h,0},r,r*.88f,rgb(0xb2743c),10,Wood);
        for(float t:{.14f,.84f}) shaft({0,h*t-.033f,0},{0,h*t+.033f,0},r*.97f,r*.97f,rgb(0x393e42),10);
        break;
    }
    case S::Box:place(root,PI/4,w/1.1f);crate();break;
    case S::Bench: {
        place(root,swatches[p.swatch].id==107?PI/4:-PI/4);
        for(float a:{-.2f,0.f,.2f}) box({0,.49f,a},{w,.075f,.18f},rgb(0xb57139),Wood);
        for(int i:{-1,1}) for(int j:{-1,1})
            shaft({w*.41f*i,0,.22f*j},{w*.4f*i,.49f,.18f*j},.05f,.05f,rgb(0x443536),5);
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
void drawLayout() {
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
                if(!depthPass) floorInlay(p,s);
            } else if(p.shape==Shape::Wall) wallMesh(p,s);
            else loft(p,s,d<sq(12));
        }
        rlSetTexture(materials.id);
    }
    for(const auto& p:layout) {
        if(p.shape==Shape::Floor || p.shape==Shape::Body || p.shape==Shape::Joined) continue;
        float d=distance2(p.x,p.z);
        if(d>sq(depthPass?21:26) || !visible(p.x,p.z,p.w+1.f)) continue;
        if(p.h>1.3f && obscures(p.x,p.z,p.w*.42f,p.depth*.55f)) continue;
        if(p.shape==Shape::Wall) {
            const auto& s=swatches[p.swatch];
            if(p.h>1 && p.w<2.5f && (s.solid || p.depth<.2f) && d<sq(19))
                wallTrim(p,p.depth<.2f);
        } else modelAt(p,d<sq(12));
    }
    if(depthPass) return;
    for(const auto& fx:scene.effects) {
        float x=fx.left/float(tileW)-.5f,z=fx.top/float(tileH)-.5f;
        if(distance2(x,z)>sq(17) || !visible(x,z,1)) continue;
        float y=fx.view>z && fx.view-z<14?(fx.view-z)*.5f:0;
        if(y>0) z=float(fx.view);
        place({x,y+.04f,z});
        for(int i=0;i<4;i++) {
            float t=fmodf(clockTime*.76f+i*.25f+rand01(fx.frame),1.f);
            float a=t*6.28f+i*1.4f;
            V v{.12f*cosf(a),t*.47f,.12f*sinf(a)};
            shaft(v,{v.x,v.y+.07f,v.z},.028f*(1-t),0,rgb(fx.blend==3?0x80dded:0xffc06d),4,Lit);
        }
    }
}
