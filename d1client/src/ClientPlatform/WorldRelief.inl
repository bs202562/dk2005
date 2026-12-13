// Flat foundations are pinned before smoothing, so adjoining road,
// gate and wall pieces cannot develop seams or cover a transfer cell.
bool meadowPatch(unsigned id) { return id>=2996 && id<=2998; }
bool steppingStones(unsigned id) { return id>=3123 && id<=3126; }
bool fallenBranch(unsigned id) { return id>=700 && id<=703; }
bool scattered(unsigned id) { return meadowPatch(id)||steppingStones(id)||fallenBranch(id)||id==698||id==346||id==348; }

void buildRelief() {
    sampleGround();
    int w=scene.width,h=scene.height;
    elevation.assign((w+1)*(h+1),0);
    if(climate.x>.5f || region==Region::Glacier || region==Region::Roof) return;
    std::vector<unsigned char> fixed(elevation.size(),0);
    auto pin=[&](float x,float z,float rx,float rz) {
        int l=std::max(0,int(floorf(x+.5f-rx))),r=std::min(w,int(ceilf(x+.5f+rx)));
        int t=std::max(0,int(floorf(z+.5f-rz))),b=std::min(h,int(ceilf(z+.5f+rz)));
        for(int j=t;j<=b;j++) for(int i=l;i<=r;i++) fixed[j*(w+1)+i]=1;
    };
    for(auto& p:layout) {
        using S=Shape;
        switch(p.shape) {
            case S::Joined:case S::Shrub:case S::Oak:case S::Autumn:case S::Bare:case S::FrostTree:
            case S::Outcrop:case S::Reed:case S::Cactus:case S::Boulder:case S::Stump:case S::Ice:continue;
            case S::Floor:if(scattered(swatches[p.swatch].id)) continue;break;
            default:break;
        }
        pin(p.x,p.z,p.w*.55f+.1f,p.depth*.55f+fabsf(p.slope)*p.w*.51f+.1f);
    }
    for(int j=0;j<h;++j) for(int i=0;i<w;++i) {
        const auto& s=samples[j*w+i];
        if(cell(i,j).portal) pin(i,j,.9f,.9f);
        else if(s.water>.32f || cell(i,j).image==65535) pin(i,j,.5f,.5f);
    }
    const unsigned seed=hash(scene.zone);
    for(int j=0;j<=h;++j) for(int i=0;i<=w;++i) {
        int k=j*(w+1)+i;
        if(fixed[k]) continue;
        float wild=0,blocked=0;
        for(int x=i-1;x<=i;++x) for(int z=j-1;z<=j;++z) if(inside(x,z)) {
            const auto& s=samples[z*w+x];
            wild+=std::max(s.grass,s.earth*.45f)*.25f;
            if(cell(x,z).block&2) blocked+=.25f;
        }
        float roll=fieldNoise(i*.098f,j*.098f,seed)-.44f;
        float fold=fieldNoise(i*.24f,j*.24f,seed+1)-.5f;
        float natural=std::max(wild,climate.w*.84f);
        float bank=blocked*blocked*(.34f+1.05f*natural)*(.74f+fold*.54f);
        elevation[k]=(roll*1.68f+fold*.32f)*natural+bank;
    }
    std::vector<float> temp=elevation;
    for(int pass=0;pass<4;++pass) {
        for(int j=1;j<h;j++) for(int i=1;i<w;i++) {
            int k=j*(w+1)+i;
            if(!fixed[k]) temp[k]=.4f*elevation[k]+.15f*(elevation[k-1]+elevation[k+1]+elevation[k-w-1]+elevation[k+w+1]);
        }
        elevation.swap(temp);
    }
    // Two distance-transform sweeps bound both uphill and downhill
    // steps, propagating the zero level of pinned foundations as well.
    for(int sign:{1,-1}) for(int j=0;j<=h;j++) for(int i=0;i<=w;i++) {
        int k=sign==1?j*(w+1)+i:(h-j)*(w+1)+w-i;
        auto limit=[&](float other){
            elevation[k]=std::min(elevation[k],other+.17f);
        };
        if(fixed[k]) continue;
        if(i) limit(elevation[k-sign]);
        if(j) limit(elevation[k-sign*(w+1)]);
    }
    for(int sign:{1,-1}) for(int j=0;j<=h;j++) for(int i=0;i<=w;i++) {
        int k=sign==1?j*(w+1)+i:(h-j)*(w+1)+w-i;
        auto limit=[&](float other){
            elevation[k]=std::max(elevation[k],other-.17f);
        };
        if(fixed[k]) continue;
        if(i) limit(elevation[k-sign]);
        if(j) limit(elevation[k-sign*(w+1)]);
    }
}
