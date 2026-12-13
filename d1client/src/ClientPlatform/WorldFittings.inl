// Local joints in the same space as the feet and fists. A tapered crest
// bridges the knee and shin so that every stride retains the silhouette.
void greave(Kind kind,int side,V knee,V foot,Color plate,Color trim,Color leather) {
    bool slayer=kind==Slayer,vamp=kind==Vampire;
    Color outer=rgb(slayer?0x284f81:vamp?0x372540:0x176761);
    Color edge=rgb(slayer?0xffca73:vamp?0xcfb7a8:0xffdb81);
    Color inset=rgb(slayer?0x5bccec:vamp?0xe33754:0x7bf6d3);
    auto at=[&](float t,float x,float z) {
        V p=mix(knee,foot,t);
        p.x+=x*side;p.z+=z;
        return p;
    };
    float w=slayer?.12f:vamp?.102f:.095f;
    shaft(at(.09f,0,0),at(.85f,0,0),w,.075f,outer,8);
    for(int j=0;j<(slayer?3:2);++j) {
        float t=.18f+j*(slayer?.195f:.263f),r=w-.012f*j;
        shaft(at(t,0,0),at(t+.16f,0,0),r+.008f,r-.006f,plate,8);
        shaft(at(t+.151f,0,0),at(t+.19f,0,0),r,r-.004f,trim,8);
    }
    V crown=at(slayer?-.14f:vamp?-.28f:-.18f,vamp?.075f:.008f,.109f);
    V wing=at(.16f,w*.93f,.08f),inside=at(.14f,-w*.82f,.082f);
    V center=at(.16f,0,.169f),end=at(slayer?.51f:.61f,0,.116f);
    face(crown,wing,center,center,shade(outer,1.25f));
    face(crown,center,inside,inside,plate);
    face(inside,center,end,end,outer);
    face(wing,end,center,center,plate);
    for(auto p:{wing,inside}) {
        shaft(crown,p,.018f,.015f,edge,5);
        shaft(p,end,.016f,.008f,trim,4);
    }
    shaft(center,at(.148f,0,.192f),.042f,.023f,inset,5);
    if(!slayer) for(int j=0;j<2;++j) {
        V p=at(.29f+j*.19f,.077f,.043f);
        V tip=at(-.11f+j*.274f,vamp?.166f:.188f,-.097f);
        V fold=at(.18f+j*.212f,.143f,.049f);
        face(p,fold,tip,tip,vamp?rgb(0xa41239):inset);
        shaft(p,tip,.032f,0,outer,5);
        shaft(fold,tip,.017f,0,edge,4);
    }
    // The sole stays at the same height under all three styles.
    auto boot=[&](float h,float z){return V{foot.x+side*z*.16f,foot.y+h,foot.z+z};};
    shaft(boot(-.105f,.051f),boot(-.067f,.051f),.104f,.106f,leather,9,Plain,1.52f);
    shaft(boot(-.07f,.049f),boot(.038f,.017f),.104f,.083f,shade(plate,.54f),9,Plain,1.43f);
    shaft(boot(-.032f,.089f),boot(-.057f,slayer?.212f:.236f),.093f,slayer?.053f:.017f,outer,7,Plain,.53f);
    shaft(boot(-.019f,.092f),boot(-.029f,.128f),.095f,.082f,edge,7,Plain,.66f);
}
void vambrace(Kind kind,int side,V elbow,V fist,Color plate,Color gold,Color skin,Color leather) {
    bool slayer=kind==Slayer,vamp=kind==Vampire;
    Color inlay=rgb(slayer?0x2e5eae:vamp?0x94203d:0x078e81);
    Color trim=vamp?rgb(0xe6c9b4):gold;
    V axis=Vector3Normalize(Vector3Subtract(fist,elbow));
    V sideAxis=Vector3Normalize(Vector3CrossProduct(axis,fabsf(axis.z)<.94f?V{0,0,1}:V{0,1,0}));
    if(sideAxis.x*side<0) sideAxis=Vector3Negate(sideAxis);
    V across=Vector3CrossProduct(axis,sideAxis);
    auto at=[&](float t,float x,float y) {
        return Vector3Add(mix(elbow,fist,t),Vector3Add(Vector3Scale(sideAxis,x),Vector3Scale(across,y)));
    };
    for(float t:{.14f,.73f}) {
        float r=.119f-t*.038f;
        shaft(at(t,0,0),at(t+.069f,0,0),r,r-.005f,trim,8);
    }
    for(int i:{-1,1}) {
        V edge=at(.22f,.051f,i*.092f);
        V ridge=at(.34f,.138f,0),end=at(.83f,.081f,0);
        V tip=at(slayer?.055f:vamp?-.29f:-.11f,slayer?.134f:.174f,.019f*i);
        face(tip,edge,end,ridge,inlay);
        shaft(tip,edge,.006f,.019f,trim,5);
        shaft(edge,end,.016f,.008f,trim,5);
        if(!slayer) {
            V wing=at(.113f,.169f,i*.094f);
            face(wing,ridge,edge,edge,vamp?plate:rgb(0x70dfbc));
            shaft(edge,wing,.021f,0,trim,5);
        }
    }
    // Curl fingers toward the palm. Point the knuckles forward rather
    // than hanging a straight row of fingers from a horizontal wrist.
    shaft(at(.92f,0,0),at(1.16f,0,0),.075f,.069f,leather,7);
    for(int j=0;j<4;j++) {
        float y=(j-1.5f)*.032f;
        V root=at(1.08f,.036f,y),joint=at(1.236f-.013f*j,.019f,y);
        V end=at(1.219f-.01f*j,-.044f,y);
        shaft(root,joint,.024f,.021f,vamp?skin:plate,5);
        shaft(joint,end,.022f,.016f,leather,5);
        if(vamp) shaft(end,at(1.34f-.014f*j,-.069f,y),.017f,0,trim,4);
    }
    shaft(at(1.002f,-.033f,.039f),at(1.144f,-.071f,.014f),.035f,.023f,leather,5);
}
