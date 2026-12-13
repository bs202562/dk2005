// Clustered detail anchored to MAP vegetation patches. The world seed and
// positions are stable across camera motion, zoom and scene reloads.
void leaf(V base,V l,V tip,V r,Color c) {
    Color dark=shade(c,.49f),bright=shade(c,1.26f);
    vert(space(base),{.62f,.65f},dark);
    vert(space(l),{.65f,.7f},c);
    vert(space(tip),{.67f,.74f},bright);
    vert(space(r),{.72f,.7f},shade(c,.83f));
}
void rosette(unsigned seed,float height,bool bloom,bool broad) {
    const Color palette[]={rgb(0x639336),rgb(0x95b746),rgb(0x418452),rgb(0x81aa46)};
    Color green=palette[seed%4];
    if(climate.w<.5f && seed%3==0) green=rgb(0xc89b49);
    int n=broad?11:7;
    for(int j=0;j<n;j++) {
        float a=2.4f*j+rand01(seed)*tau, f=rand01(seed+j);
        float r=height*(.43f+.6f*f),h=height*(1.12f-.48f*f);
        float dx=cosf(a),dz=sinf(a);
        V root={dx*r*.09f,-.027f,dz*r*.09f};
        V mid={dx*r*.42f,h*.77f,dz*r*.42f};
        V tip={dx*r,h*(1.21f-.61f*f),dz*r};
        float w=height*(broad?.157f:.091f);
        V edge={dz*w,0,-dx*w};
        V ridge=mid;ridge.y+=w*.73f;
        Color c=shade(green,.79f+.33f*rand01(seed+11+j));
        leaf(root,Vector3Add(mid,edge),tip,ridge,c);
        leaf(root,ridge,tip,Vector3Subtract(mid,edge),shade(c,1.17f));
    }
    if(bloom) {
        V c{.01f,height*1.38f,0};
        shaft({0,-.01f,0},c,.009f,.006f,green,3);
        float r=.055f+height*.071f;
        Color petal=rgb(seed%3==0?0xffb526:seed%3==1?0xffebe4:0xc790ff);
        for(int j=0;j<5;j++) {
            float a=j*tau/5;
            auto p=[&](float off,float len,float y) {
                return Vector3Add(c,{cosf(a+off)*len*r,r*y,sinf(a+off)*len*r});
            };
            face(c,p(-.48f,.62f,.26f),p(0,1,.53f),p(.48f,.62f,.26f),petal);
        }
        shaft(c,Vector3Add(c,{0,.028f,0}),r*.36f,r*.21f,rgb(0xffca42),5,Lit);
    }
}
// Tapered blades bend out from a tight centre. The secondary vein
// and the light edge turn with the blade instead of facing the camera.
void rushes(unsigned seed,float height,unsigned id) {
    Color green=rgb(id==2531?0xac8049:id>=2990?0x72ac52:0x97924b);
    for(int j=0;j<13;j++) {
        float angle=j*2.4f+rand01(seed)*tau;
        float span=.21f+.71f*rand01(seed+j+9);
        float h=height*(.6f+.58f*rand01(seed+j));
        float sinA=sinf(angle),cosA=cosf(angle);
        Color c=shade(green,.65f+.6f*rand01(seed+j+5));
        auto v=[&](float t,float side) {
            float r=(.054f+span*t*(.35f+.65f*t))*height;
            float y=h*t*(1.68f-(.46f+span*.87f)*t);
            float w=height*(.068f+.065f*sinf(t*PI))*(1-t*t);
            return V{r*cosA-sinA*w*side,y-.032f+(side?0:.38f*w),r*sinA+cosA*w*side};
        };
        for(int k=0;k<4;++k) {
            float t=k*.25f,u=t+.25f;
            face(v(t,-1),v(t,0),v(u,0),v(u,-1),shade(c,.49f+1.1f*t));
            face(v(t,0),v(t,1),v(u,1),v(u,0),shade(c,.34f+.75f*t));
        }
    }
}
void stoneChip(unsigned seed,float rx,float rz,float h) {
    V bottom[7],rim[7],cap[7];
    Color c=rgb(seed%2?0x8d8978:0x89857b);
    float tilt=.16f*rand01(seed);
    for(int i=0;i<7;i++) {
        float a=i*tau/7,r=.85f+.27f*rand01(seed+i);
        bottom[i]={rx*r*cosf(a),-.086f,rz*r*sinf(a)};
        rim[i]={bottom[i].x*.92f,h*(.41f+.17f*rand01(seed+i)),bottom[i].z*.92f};
        cap[i]={bottom[i].x*.77f,h*(.9f+tilt*cosf(a)),bottom[i].z*.77f};
    }
    for(int i=0;i<7;i++) {
        int j=(i+1)%7;
        face(bottom[i],bottom[j],rim[j],rim[i],shade(c,.61f),Rock);
        face(rim[i],rim[j],cap[j],cap[i],shade(c,1.05f),Rock);
        V center={0,h*.9f,0};
        face(cap[i],cap[j],center,center,shade(c,1.08f+.055f*rand01(seed+i)),Rock);
    }
}
void patchDetails(const Placement& p,unsigned id,float d) {
    unsigned seed=hash(p.key+317*id);
    float fade=unit((sq(14)-d)/66.f);
    if(fade<=0) return;
    if(id==346 || id==348) {
        place({p.x,heightAt(p.x,p.z)+.01f,p.z},id==346?.78f:-.71f);
        for(int i=-2;i<=2;i++) {
            float x=i*.127f;
            V a{x,.018f,-.47f*rand01(seed+i)},b{x+.136f*rand01(seed+i+13),.031f,.26f+.32f*rand01(seed-i)};
            shaft(a,b,.094f,.067f,rgb(i%2?0x995b34:0xc88b58),4,Wood,.24f);
        }
        band(.29f,-.09f,.049f,.242f,rgb(0x4b4041),.037f,4.8f,1.1f);
        return;
    }
    if(id==698) {
        for(int j=0;j<26;++j) {
            unsigned k=hash(seed+j);
            float x=p.x+(rand01(k)-.5f)*p.w,z=p.z+(rand01(k+1)-.5f)*p.depth;
            place({x,heightAt(x,z)+.015f,z},rand01(k+2)*tau,.54f+.65f*rand01(k+3));
            leaf({0,0,-.095f},{-.043f,.025f,0},{0,.036f,.113f},{.053f,.015f,0},rgb(k%2?0xd37b38:0xcaaa52));
        }
        return;
    }
    if(fallenBranch(id)) {
        place({p.x,heightAt(p.x,p.z)+.032f,p.z},id%2?.73f:-.86f);
        float r=std::min(p.w*.48f,1.36f);
        Color bark=rgb(0x70513a);
        for(int j=0;j<4;j++) {
            V q{r*(j*.5f-1),0,sinf(j*1.8f)*.13f};
            V tip{q.x+r*.5f,0,sinf((j+1)*1.8f)*.13f};
            shaft(q,tip,.041f-.008f*j,.033f-.008f*j,bark,5,Wood);
            shaft(tip,{tip.x+.28f,.044f,tip.z+(j%2?.35f:-.38f)},.022f,0,bark,4);
        }
        return;
    }
    int count=steppingStones(id)?6:id==2998?5:10;
    for(int i=0;i<count;i++) {
        unsigned k=hash(seed+i);
        float x=p.x+(rand01(k)-.5f)*p.w*.91f,z=p.z+(rand01(k+1)-.5f)*p.depth*.92f;
        int ix=int(floorf(x+.5f)),iz=int(floorf(z+.5f));
        if(!inside(ix,iz) || cell(ix,iz).portal) continue;
        float y=heightAt(x,z);
        float r=.135f+.163f*rand01(k+3);
        if(d<sq(8)) {
            place();
            shadow(x,z,r*.78f,r*.56f);
        }
        place({x,y,z},rand01(k+4)*tau);
        if(steppingStones(id)) stoneChip(k,r*1.29f,r*.83f,(.047f+.047f*rand01(k+2))*fade);
        else rosette(k,r*fade*(id==2998?.68f:1.03f),k%7==1 && d<sq(8),id!=2998);
    }
}
void understory() {
    if(depthPass || climate.x>.5f || climate.y>.5f) return;
    for(int z=oz-11;z<=oz+11;z++) for(int x=ox-11;x<=ox+11;x++) {
        if(!inside(x,z) || !visible(x,z,1) || cell(x,z).portal || (cell(x,z).block&2)) continue;
        auto& s=samples[z*scene.width+x];
        if(s.water>.2f) continue;
        float fade=unit((120-distance2(x,z))*.038f);
        unsigned key=hash(x+z*1733+scene.zone);
        if(fade<=0 || rand01(key+3)>.52f) continue;
        if(s.grass<.48f) {
            if(region!=Region::Ordinary || s.earth<.59f || climate.z>.5f) continue;
            float u=x+.76f*rand01(key+6)-.38f,v=z+.76f*rand01(key+7)-.38f;
            place({u,heightAt(u,v),v},rand01(key+9)*tau,fade);
            if(key%5==0) {
                spray(Plant::Fern,{0,-.026f,0},.58f,.38f,0,.12f,rgb(0xd7b368),key%7);
                spray(Plant::Fern,{.1f,-.026f,0},.45f,.28f,1.62f,.17f,rgb(0xbfaa71),key%9);
            } else if(key%3==0) {
                stoneChip(key,.15f,.097f,.082f);
            }
            for(int k=0;k<5;k++) {
                float a=tau*rand01(key+k),r=.1f+.32f*rand01(key+15+k);
                float dx=r*cosf(a),dz=r*sinf(a);
                leaf({dx,.016f,dz-.099f},{dx-.059f,.031f,dz},{dx,.042f,dz+.081f},
                    {dx+.048f,.011f,dz},rgb(k%2?0xc98637:0x936132));
            }
            continue;
        }
        for(int i=0;i<3;++i) {
            unsigned k=hash(key+i);
            float u=x+.84f*rand01(k)-.42f,v=z+.84f*rand01(k+7)-.42f;
            place({u,heightAt(u,v),v},rand01(k+8)*tau);
            if(!i && key%4!=0 && bower.id) {
                bool flowers=key%3==0;
                groundPlant(flowers?Plant::Flowers:Plant::Fern,
                    (flowers?.4f:.31f)*(.74f+.69f*rand01(k+17))*fade,k%29);
                continue;
            }
            rosette(k,(.094f+.106f*rand01(k+2))*fade,k%19==0,false);
        }
    }
}
