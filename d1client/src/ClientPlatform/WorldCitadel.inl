// Two editions of the tower have different artwork in their MAP records.
// The layer, pixel anchor and groups determine placement; the gameplay
// sprite IDs and original sector data are never rewritten.
bool towerTrim(unsigned id) {
    return id==3504 || id==3505 || id==3512 || id==3513;
}
bool towerSeal(unsigned id) {
    return id==3534 || id==3535 || id==3546 || id==3547;
}
void inlaidPanel(V a,V b,V c,V d,bool ornament,Color tint) {
    float x=ornament?.506f:.006f;
    vert(space(a),{x-15,.506f},tint);
    vert(space(b),{x-14.512f,.506f},tint);
    vert(space(c),{x-14.512f,.994f},tint);
    vert(space(d),{x-15,.994f},tint);
}
bool towerFloor(const Placement& p,unsigned id) {
    bool seal=towerSeal(id);
    if(towerTrim(id)) {
        int sign=id%2 ? 1:-1;
        place({p.x-p.w*.5f+.594f,.023f,p.z-p.depth*.5f+.604f},-sign*PI/4);
        box({0,0,0},{1.57f,.052f,.38f},rgb(0x294958),Stone);
        if(distance2(p.x,p.z)<sq(15)) {
            for(int j:{-1,1})
                box({0,.032f,.151f*j},{1.57f,.022f,.026f},rgb(0xd0a456));
            box({0,.033f,0},{.055f,.018f,.312f},rgb(0x948775));
        }
        return true;
    }
    if(!seal && (id<3493 || id>3495)) return false;
    // Diamond extrema are authored in top-left pixel coordinates.
    float w=seal?.5f:id==3493?2.f:1.f;
    float left=p.x-p.w*.5f,top=p.z-p.depth*.5f;
    float y=seal?.042f:id==3493?.009f:.017f;
    place({left+w,y,top+w});
    inlaidPanel({0,0,-w},{w,0,0},{0,0,w},{-w,0,0},seal,
        rgb(seal?0xffefd8:id==3493?0xcaddec:id==3494?0x99c4d1:0xb5b6bd));
    return true;
}
void galleryPier(float width,float h,bool near) {
    const float r=width*.469f;
    Color foot=rgb(0x303855),body=rgb(0x708498),edge=rgb(0xe1a84e);
    shaft({0,-.067f,0},{0,.37f,0},r*1.24f,r,foot,8,Stone);
    shaft({0,.35f,0},{0,h-.46f,0},r*.89f,r*.85f,body,8,Stone);
    shaft({0,h-.46f,0},{0,h,0},r*.98f,r*1.25f,foot,8,Slate);
    if(!near || depthPass) return;
    for(float y:{.35f,.58f,h-.51f,h-.23f})
        shaft({0,y,0},{0,y+.083f,0},r*1.13f,r*1.13f,edge,8);
    for(int k=0;k<8;k++) {
        float x=r*.917f*cosf(k*tau/8),z=r*.917f*sinf(k*tau/8);
        shaft({x,.62f,z},{x,h-.48f,z},.087f,.072f,foot,5);
        shaft({x,2.23f,z},{x,2.45f,z},.131f,.078f,edge,5);
    }
}
void galleryWall(const Placement& p,unsigned id,bool near) {
    float span=p.w*sqrtf(1+p.slope*p.slope),d=.298f;
    float h=std::min(3.65f,std::max(2.85f,p.h*.78f));
    place({p.x,0,p.z},-atanf(p.slope));
    Color trim=rgb(0xaf844d),steel=rgb(0x537386),body=rgb(0x304258);
    box({0,h*.5f,0},{span+.018f,h,d*2},body,Stone);
    box({0,h+.024f,0},{span+.048f,.162f,d*2+.22f},steel,Slate);
    if(depthPass || !near) return;
    box({0,.191f,0},{span+.035f,.428f,d*2+.14f},steel,Stone);
    for(float y:{.42f,h-.205f,h+.039f})
        box({0,y,0},{span+.029f,.052f,d*2+.237f},trim);
    for(int k:{-1,1}) {
        float z=k*(d+.023f),r=std::min(.544f,span*.4f);
        for(int j:{-1,1}) {
            float x=j*(span*.5f-.081f);
            shaft({x,.394f,z},{x,h-.152f,z},.099f,.088f,steel,6);
            for(float y:{.47f,h-.31f}) shaft({x,y,z},{x,y+.093f,z},.139f,.13f,trim,6);
            shaft({0,h-.29f,z},{x,h-.68f,z},.041f,.039f,trim,5);
        }
        if(id%3==0) {
            inlaidPanel({-r,h-.73f,z},{r,h-.73f,z},{r,.68f,z},{-r,.68f,z},true,WHITE);
        } else {
            for(int j=-1;j<2;j++) {
                float x=j*r*.6f;
                box({x,h*.5f,z},{.061f,h-.955f,.066f},steel);
                shaft({x,h-.572f,z},{x,h-.41f,z},.055f,0,trim,4);
            }
        }
    }
}
void sconce(float h) {
    float y=std::min(2.37f,h*.76f);
    Color gold=rgb(0xc49245);
    shaft({0,.21f,0},{0,y,0},.057f,.029f,gold,7);
    for(int i:{-1,1}) {
        V hub={i*.231f,y-.057f,0};
        shaft({0,y-.29f,0},hub,.052f,.03f,gold,5);
        shaft(hub,{hub.x,y+.068f,0},.03f,.103f,gold,6);
        shaft({hub.x,y+.066f,0},{hub.x+.019f,y+.271f+.018f*sinf(clockTime*7),0},
              .061f,0,rgb(0xffdf83),6,Lit);
    }
}
