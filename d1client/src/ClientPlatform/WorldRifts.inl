// A section of the original abyss is painted over several 2D sectors.
// Build the lip only on the blocked side. Adjacent sectors share positions
// on an integer thirds grid. Neither map coordinates nor navigation change.
struct RiftPanel { V grid[4][4]; };
std::vector<RiftPanel> rifts;
std::vector<int> rimIndex;
void clearRifts() {
    rimIndex.clear();
    rifts.clear();
}
bool abyss(int x,int z) {
    if(!inside(x,z)) return true;
    const Tile& t=cell(x,z);
    return t.image==65535 && (t.block&2) && !t.portal;
}
bool safeLedge(int x,int z) {
    return inside(x,z) && (!(cell(x,z).block&2) || cell(x,z).portal);
}
void buildRifts() {
    clearRifts();
    // Both versions of the vampire village use the same sloping edge of
    // blocked, unpainted cells. Leave blank interior floor tiles alone.
    if(region!=Region::Glacier && region!=Region::Mine && scene.zone!=1003) return;
    rimIndex.assign(scene.cells.size(),0);
    // Shares a boundary with a walkable sector, so keep the entire
    // contacting edge pinned, including its two endpoints.
    auto vertex=[](int a,int b)->V {
        float u=a/3.f-.5f,v=b/3.f-.5f;
        float holes=0,total=0;
        for(int j=b/3-2;j<=b/3+1;j++) for(int i=a/3-2;i<=a/3+1;i++) {
            float d2=sq(u-i)+sq(v-j);
            if(d2<.501f && safeLedge(i,j)) return {u,heightAt(u,v),v};
            float wt=sq(unit(1-d2*.67f));
            if(abyss(i,j)) holes+=wt;
            total+=wt;
        }
        float fracture=fieldNoise(u*2.05f,v*2.05f,567);
        float shoulder=holes/total+.16f*(fracture-.5f);
        float t=unit((shoulder-.13f)*1.47f);
        float drop=t*t*(3-2*t);
        float scatter=drop*(1-drop);
        return {u+.56f*scatter*(fieldNoise(u*2,v*2,74)-.5f),
            heightAt(u,v)*(1-drop)-4.45f*drop+scatter*(fracture-.5f),
            v+.56f*scatter*(fieldNoise(u*2,v*2,87)-.5f)};
    };
    for(int z=0;z<scene.height;z++) for(int x=0;x<scene.width;x++) {
        if(safeLedge(x,z)) continue;
        int count=0;
        for(int j=z-1;j<=z+1;j++) for(int i=x-1;i<=x+1;i++) count+=abyss(i,j);
        if(!count) continue;
        int& index=rimIndex[z*scene.width+x];
        if(count==9) {index=-1;continue;}
        RiftPanel cliff{};
        for(int j=0;j<4;j++) for(int i=0;i<4;i++) cliff.grid[j][i]=vertex(3*x+i,3*z+j);
        rifts.push_back(cliff);
        index=int(rifts.size());
    }
}
// Each prism has a dark core, six side facets and an asymmetric tip.
// Attach icicles to the generated lip and use the opposite orientation
// for clusters anchored at the ice objects in the original level.
void prism(V base,float width,float height,unsigned seed,float lean) {
    V a{},b{};
    auto put=[](V v,float high,Color c) {vert(space(v),{-.10f,high},c);};
    float twist=rand01(seed)*tau;
    V tip{base.x+lean,base.y+height,base.z+.22f*width};
    for(int i=0;i<=6;i++) {
        float r=twist+i*(tau/6);
        V low{base.x+cosf(r)*width,base.y,base.z+sinf(r)*width};
        float t=.56f+.26f*rand01(seed+i%6);
        V high{base.x+lean*t+cosf(r)*width*.73f,base.y+height*t,base.z+sinf(r)*width*.73f};
        if(i) {
            Color blue=rgb(i%2?0x3186b8:0x286897),cyan=rgb(i%3?0x72cbde:0x458cbe);
            if(height<0) {
                Color cap=rgb(0x9cdce8);
                put(base,.84f,cap);put(a,.84f,cap);put(low,.84f,cap);put(base,.84f,cap);
            }
            put(a,0,blue);put(low,0,blue);put(high,.72f,cyan);put(b,.72f,cyan);
            put(b,.72f,cyan);put(high,.72f,cyan);put(tip,1,rgb(0xbbf8ff));put(tip,1,rgb(0xbbf8ff));
        }
        a=low;b=high;
    }
}
void shardCluster(unsigned seed,float w,float h,bool close) {
    float r=std::min(w*.28f,h*.26f);
    prism({0,-.18f,0},r,h+.18f,seed,r*.47f);
    for(int i=0;i<(close?7:4);i++) {
        float a=i*2.4f;
        prism({cosf(a)*r,-.14f,sinf(a)*r},r*(.51f+.21f*rand01(seed+i)),
              h*(.24f+.56f*rand01(seed+13+i))+.14f,seed+i,cosf(a)*r*.81f);
    }
}
void drawRimDetails() {
    if(rimIndex.empty() || depthPass) return;
    const bool ice=region==Region::Glacier;
    for(int j=oz-15;j<=oz+15;j++) for(int i=ox-15;i<=ox+15;i++) {
        if(!inside(i,j) || !visible(float(i),float(j),2.f)) continue;
        int k=j*scene.width+i,index=rimIndex[k];
        if(index<1) continue;
        const auto& g=rifts[index-1].grid;
        for(int b=0;b<3;b++) for(int a=0;a<3;a++) {
            const V& v=g[b][a];
            if(v.y<-.98f || v.y>-.013f) continue;
            unsigned seed=hash(9*k+3*b+a);
            place(v);
            if(ice && seed%4) {
                prism({0,.035f,0},.095f+.09f*rand01(seed),-.48f-1.48f*rand01(seed+2),
                      seed,.16f*(rand01(seed+3)-.5f));
            } else if(!ice && seed%3==0) {
                float r=.16f+.19f*rand01(seed);
                clump({0,-.18f,0},r,.53f+r,r,rgb(0x867161),seed,true);
                if(scene.zone==1003 && seed%2==0)
                    spray(Plant::Ivy,{0,-1.16f,0},.96f,1.24f,seed%7,0,rgb(0xb4a572),seed%11);
            }
        }
    }
    place();
}
bool drawRift(int x,int z) {
    if(rimIndex.empty()) return false;
    int index=rimIndex[z*scene.width+x];
    if(index==0) return false;
    bool ice=region==Region::Glacier;
    if(index<0) {
        for(int c:{0,2,3,1}) vert({x+(c&1)-.5f,-4.45f,z+(c>>1)-.5f},{-2.f,0},rgb(ice?0x0e2942:0x11121f));
        return true;
    }
    const auto& g=rifts[index-1].grid;
    for(int j=0;j<3;j++) for(int i=0;i<3;i++) {
        for(int c:{0,2,3,1}) {
            V p=g[j+(c>>1)][i+(c&1)];
            vert(p,{-10.f,0},rgb(ice?0xcaffff:0xcaa269));
        }
    }
    return true;
}
