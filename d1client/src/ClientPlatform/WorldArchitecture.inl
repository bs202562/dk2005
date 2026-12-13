std::vector<float> gateRadius;
void groupPortals() {
    // MIP stores adjacent portal strips as separate records. Join only
    // touching cells, keeping the actual walkable trigger unchanged.
    gateRadius.assign(scene.cells.size(),0);
    std::vector<unsigned char> seen(scene.cells.size());
    std::vector<int> region;
    for(int i=0;i<int(scene.cells.size());++i) {
        if(seen[i] || !scene.cells[i].portal) continue;
        seen[i]=1;
        region.assign(1,i);
        float cx=0,cz=0;
        for(size_t j=0;j<region.size();++j) {
            int x=region[j]%scene.width,z=region[j]/scene.width;
            cx+=x; cz+=z;
            for(int n=0;n<4;n++) {
                int xx=x+(n==0)-(n==1),zz=z+(n==2)-(n==3);
                int k=zz*scene.width+xx;
                if(!inside(xx,zz) || seen[k] || !scene.cells[k].portal) continue;
                seen[k]=1;
                region.push_back(k);
            }
        }
        cx/=region.size(); cz/=region.size();
        float nearest=1e9f;
        int anchor=i;
        for(int k:region) {
            float d=sq(k%scene.width-cx)+sq(k/scene.width-cz);
            if(d<nearest) { nearest=d; anchor=k; }
        }
        gateRadius[anchor]=std::min(1.26f,.43f*sqrtf(float(region.size())));
    }
}
void scenery(int x,int z) {
    auto& tile=cell(x,z);
    if(!tile.portal) {
        if(!scene.objects.empty() || !(tile.block&2) || !boundary[z*scene.width+x]) return;
        // Keep bare collision edges legible, even on MAPs with no art layer.
        float h=tile.block==7 ? 1.35f : .11f;
        place({float(x),heightAt(x,z),float(z)});
        box({0,h*.5f-.02f,0},{1,h+.025f,1},rgb(0x847568),Stone);
        if(h>.3f) box({0,h,0},{1,.09f,1},rgb(0xb69973),Stone);
        return;
    }
    float y=heightAt(float(x),float(z));
    if(tile.portal) {
        if(depthPass) return;
        Color edge=rgb(0x58dcc6);
        float r=gateRadius[z*scene.width+x];
        if(r==0) return;
        place({float(x),y+.046f,float(z)});
        // Split brass rim, inward-pointing runes and orbiting lights at
        // the MIP group's centre. Trigger sectors remain unchanged.
        shaft({0,-.054f,0},{0,.011f,0},r*1.07f,r*1.06f,rgb(0x343645),16);
        for(int j=0;j<12;++j) {
            float a=j*tau/12;
            auto point=[&](float t,float radius,float h) -> V {
                return {sinf(a+t)*radius*r,h,cosf(a+t)*radius*r};
            };
            face(point(-.226f,.91f,.026f),point(.226f,.91f,.026f),
                 point(.226f,1.05f,.026f),point(-.226f,1.05f,.026f),rgb(0xe0a557));
            face(point(-.097f,.86f,.034f),point(0,.59f,.034f),
                 point(.097f,.86f,.034f),point(0,.74f,.034f),edge,Lit);
            if(j%3==0) {
                V v=point(0,.97f,.028f);
                shaft(v,{v.x,.23f,v.z},.098f,.021f,edge,5,Lit);
            }
        }
        band(0,0,.032f,.895f*r,edge,.021f);
        for(int i=0;i<3;i++)
            band(0,0,.055f+i*.052f,r*(.54f-.105f*i),i==1?rgb(0xf3d699):edge,.037f,4.7f,clockTime*1.2f+i*2.f);
        for(int i=0;i<18;i++) {
            float a=i*2.4f+clockTime*.56f;
            float h=fmodf(clockTime+i*.239f,2.05f);
            V v{sinf(a)*r*.91f,h,cosf(a)*r*.91f};
            shaft(v,{v.x,h+.11f,v.z},.028f,0,i%3?edge:rgb(0xffe3af),4,Lit);
        }
        return;
    }
}
