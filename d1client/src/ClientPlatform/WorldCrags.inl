// The original banks are painted on the ground in several overlapping
// strips. Rasterize their opaque runs once onto the collision grid. Only
// the blocked parts can rise; navigation and the walkable mesh stay intact.
bool bankArt(unsigned id) {
    return (id>=3070 && id<=3089) || (id>=3104 && id<=3122);
}
struct Ledge {
    V corner[4];
    float moss[4];
};
// Indexed by sector for O(1) decoration placement even in large zones.
std::vector<int> bluffIndex;
struct Bluff {
    int x,z;
    float crown;
    unsigned seed;
    std::vector<Ledge> faces;
};
std::vector<Bluff> bluffs;
void clearBluffs() {bluffs.clear();bluffIndex.clear();}
float decorHeight(float x,float z) {
    float base=heightAt(x,z);
    if(bluffIndex.empty()) return base;
    int i=int(floorf(x+.5f)),j=int(floorf(z+.5f));
    if(!inside(i,j)) return base;
    int k=bluffIndex[j*scene.width+i];
    if(k<0) return base;
    float u=(x+.5f-i)*3,v=(z+.5f-j)*3;
    int a=std::min(2,int(u)),b=std::min(2,int(v));
    u-=a;v-=b;
    const auto& p=bluffs[k].faces[b*3+a].corner;
    // Each quad is split from corner 0 to 2.
    float y=u>v?p[0].y*(1-u)+p[2].y*v+p[3].y*(u-v):
                p[0].y*(1-v)+p[2].y*u+p[1].y*(v-u);
    return std::max(base,y);
}
void buildBluffs() {
    bluffIndex.clear();
    bluffs.clear();
    int w=scene.width,h=scene.height;
    std::vector<unsigned char> mask;
    for(const auto& p:layout) {
        const auto& s=swatches[p.swatch];
        if(p.shape!=Shape::Floor || !bankArt(s.id) || s.data.empty()) continue;
        if(mask.empty()) mask.resize(w*h);
        float left=p.x-p.w*.5f,top=p.z-p.depth*.5f;
        for(int j=0;j<s.sh;j+=3) for(int i=0;i<s.sw;i+=3) {
            if(!s.data[j*s.sw+i].a) continue;
            int x=int(floorf(left+.5f+p.w*(i+.5f)/s.sw));
            int z=int(floorf(top+.5f+p.depth*(j+.5f)/s.sh));
            if(inside(x,z)) mask[z*w+x]=1;
        }
    }
    bool grotto=region==Region::Grotto;
    if(grotto || region==Region::Mine) {
        // Cave faces are multi-piece vertical strips. Restrict reconstruction
        // to the blocked sectors around each strip's baseline. A mine lip
        // already has a downward face where it borders the void.
        mask.resize(w*h);
        for(const auto& p:layout) if(p.shape==Shape::Joined && swatches[p.swatch].id<=3235) {
            int x=int(roundf(p.x)),z=int(roundf(p.z));
            for(int j=z-2;j<=z+1;j++) for(int i=x-1;i<=x+1;i++)
                if(inside(i,j)) mask[j*w+i]=1;
        }
    }
    if(mask.empty()) return;
    bluffIndex.assign(w*h,-1);
    auto marked=[&](int x,int z) {return inside(x,z) && (mask[z*w+x]&1);};
    for(int z=0;z<h;z++) for(int x=0;x<w;x++) {
        if(!(cell(x,z).block&2) || cell(x,z).portal || ((grotto || region==Region::Mine) && abyss(x,z))) continue;
        if(region==Region::Mine) {
            bool lip=false;
            for(int j=z-2;j<=z+2;j++) for(int i=x-2;i<=x+2;i++) lip|=abyss(i,j);
            if(lip) continue;
        }
        // Cover joins in the artwork but do not bridge gaps in the path.
        if(marked(x,z)||marked(x-1,z)||marked(x+1,z)||marked(x,z-1)||marked(x,z+1))
            mask[z*w+x]|=2;
    }
    if(grotto) {
        for(const auto& p:layout) {
            if(p.shape!=Shape::Furniture && p.shape!=Shape::Barrel) continue;
            // Leave a flat socket for furniture attached to the cave wall.
            int x=int(roundf(p.x)),z=int(roundf(p.z));
            for(int j=z-1;j<=z+1;j++) for(int i=x-1;i<=x+1;i++)
                if(inside(i,j) && sq(i-p.x)+sq(j-p.z)<1.21f) mask[j*w+i]=0;
        }
    }
    auto rock=[&](int x,int z) {return inside(x,z) && (mask[z*w+x]&2);};
    constexpr int steps=3;
    for(int z=0;z<h;z++) for(int x=0;x<w;x++) {
        if(!rock(x,z)) continue;
        unsigned seed=hash(x+z*w+9001);
        Bluff b{x,z,0,seed};
        V grid[steps+1][steps+1];
        float green[steps+1][steps+1];
        for(int j=0;j<=steps;j++) for(int i=0;i<=steps;i++) {
            // Integer lattice coordinates keep boundaries bit-identical.
            float u=(x*steps+i)/float(steps)-.5f,v=(z*steps+j)/float(steps)-.5f;
            float dist=2,coverage=0;
            // Average a disc of collision samples for the shoulder of each
            // bank. Start at the same pixel along every shared grid edge.
            for(int m=z-2;m<=z+2;m++) for(int k=x-2;k<=x+2;k++) {
                float len2=sq(k-u)+sq(m-v);
                if(rock(k,m)) coverage+=sq(unit(1-len2*.204f));
                else dist=std::min(dist,sqrtf(len2));
            }
            float crinkle=fieldNoise(u*1.66f,v*1.66f,977);
            float strata=fieldNoise(u*.43f,v*.43f,121);
            float bulk=.72f+1.12f*fieldNoise(u*.19f,v*.19f,779)+.46f*strata;
            if(grotto) bulk*=1.56f;
            float f=unit((coverage-3.51f)*.623f+.093f*(crinkle-.5f));
            f=f*f*(3-2*f);
            float lift=bulk*(1-(1-f)*(1-f))+.21f*(crinkle-.5f);
            lift=lift*.86f+floorf(lift*3.45f+.45f)*.14f/3.45f;
            if(dist<.714f) lift=-.09f;
            grid[j][i]={u,heightAt(u,v)+lift,v};
            green[j][i]=unit((dist-.88f)*.57f+strata*.53f+crinkle*.34f-.48f);
            if(i==1 && j==1) b.crown=grid[j][i].y;
        }
        b.faces.reserve(steps*steps);
        for(int j=0;j<steps;j++) for(int i=0;i<steps;i++) {
            b.faces.push_back({{grid[j][i],grid[j+1][i],grid[j+1][i+1],grid[j][i+1]},
                               {green[j][i],green[j+1][i],green[j+1][i+1],green[j][i+1]}});
        }
        bluffIndex[z*w+x]=int(bluffs.size());
        bluffs.push_back(std::move(b));
    }
}
void drawBluffs() {
    for(const auto& b:bluffs) {
        float d=distance2(float(b.x),float(b.z));
        if(d>sq(depthPass?19:24) || !visible(float(b.x),float(b.z),1.4f)) continue;
        for(const auto& panel:b.faces)
            for(int i=0;i<4;i++) vert(panel.corner[i],{-9.f,panel.moss[i]},rgb(0xab8f6c));
        if(b.crown<.19f || d>sq(15)) continue;
        float x=b.x-.16667f,z=b.z-.16667f;
        place({x,b.crown,z},tau*rand01(b.seed));
        float span=.18f+.24f*rand01(b.seed+9);
        if(region==Region::Grotto || region==Region::Mine) {
            if(b.seed%4==0) outcrop(b.seed,span*2.46f,.42f+span*2.2f,false,false);
            continue;
        }
        if(b.crown<.86f && b.seed%3!=0) {
            clump({0,-.074f,0},.357f+span*.21f,.42f+span,.369f,rgb(0x937858),b.seed,true);
        } else if(b.seed%7==0) {
            clump({0,-.116f,0},span,span*.96f,span*.92f,rgb(0x937858),b.seed,true);
            if(!depthPass) clump({.056f,.011f,.016f},span*.77f,span*.35f,span*.82f,rgb(0x638635),b.seed+5);
        } else if(!depthPass && b.seed%7==1) {
            if(d<sq(9)) rushes(b.seed,span*1.34f,2990);
            else grassTuft(b.seed,.75f,false);
        }
        if(!depthPass && b.seed%5==0)
            groundPlant(b.seed%2?Plant::Fern:Plant::Flowers,span*1.35f,b.seed%11);
    }
    place();
}
