// Layer the silhouette and value of a crown or a boulder. Shared edges keep
// the irregular facets watertight without any per-frame mesh allocations.
void clump(V p,float w,float h,float depth,Color c,unsigned seed,bool rock=false) {
    constexpr int n=7;
    V lower[n],upper[n];
    for(int i=0;i<n;i++) {
        float angle=tau*i/n;
        float variation=rand01(seed+i);
        V offset={w*cosf(angle),0,depth*sinf(angle)};
        lower[i]=Vector3Add(p,Vector3Scale(offset,.80f+variation*.24f));
        lower[i].y-=h*(rock?.85f:.22f+variation*.20f);
        upper[i]=Vector3Add(p,Vector3Scale(offset,.56f+rand01(seed+11+i)*.36f));
        upper[i].x+=.1f*w;
        upper[i].y+=h*(.23f+variation*.39f);
    }
    V tip{p.x+w*.1f,p.y+h*(rock?.71f:.94f),p.z-depth*.13f};
    V bottom{p.x,p.y-h*.84f,p.z};
    for(int i=0,j=n-1;i<n;j=i++) {
        float light=.88f+.2f*rand01(seed+i);
        face(lower[j],lower[i],upper[i],upper[j],shade(c,light));
        face(upper[j],upper[i],tip,tip,shade(c,light*(rock?1.12f:1.27f)));
        if(!rock) face(lower[i],lower[j],bottom,bottom,shade(c,.64f));
    }
}
void groveTree(unsigned seed,bool autumn,bool near) {
    Color bark=rgb(0x734634),leaf=rgb(autumn?0xd57129:0x55883e);
    float bend=rand01(seed+11)*.46f-.23f;
    V base{0,-.15f,0},joint{bend,1.26f,.04f},fork{-.06f,2.55f,-.1f};
    shaft(base,joint,.235f,.146f,bark,6,Wood);
    shaft(joint,fork,.15f,.094f,shade(bark,1.23f),6,Wood);
    for(int i=0;i<3;i++) {
        float a=i*2.0944f;
        V tip{.85f*sinf(a),2.07f+.62f*rand01(seed+i),.83f*cosf(a)};
        shaft(mix(joint,fork,.14f*i),tip,.117f,.063f,bark,5,Wood);
        if(near) shaft({.49f*sinf(a),-.06f,.48f*cosf(a)},mix(base,joint,.45f),.086f,.13f,bark,4,Wood);
        clump(tip,.85f,.69f,.8f,shade(leaf,.76f+i*.09f),seed+34*i);
        if(near) {
            V b{tip.x*1.42f,tip.y+.22f,tip.z*1.42f};
            clump(b,.58f,.39f,.55f,shade(leaf,1.17f),seed+120+i);
        }
    }
    clump({-.04f,3.08f,-.06f},1.12f,.91f,1.09f,shade(leaf,1.24f),seed+62);
}
void grassTuft(unsigned seed,float scale,bool flower) {
    Color green=rgb(seed%3?0x88a848:0xd4ae4e);
    for(int i=0;i<7;i++) {
        float a=2.4f*i;
        float dx=cosf(a)*scale,dz=sinf(a)*scale;
        V p{dx*.09f,-.047f,dz*.09f},edge{.045f*dz,0,-.045f*dx};
        V top{dx*.26f,scale*(.12f+.24f*rand01(seed+i)),dz*.26f};
        face(Vector3Add(p,edge),Vector3Subtract(p,edge),top,top,shade(green,.74f+.07f*i));
    }
    if(flower) {
        V bud{.06f,.34f*scale,.02f};
        shaft({0,-.01f,0},bud,.014f,.01f,green,3);
        shaft(bud,Vector3Add(bud,{0,.054f,0}),.026f,.071f,rgb(seed%2?0xffc44d:0xf4ead6),5);
    }
}
void waysideLight() {
    Color iron=rgb(0x483437);
    shaft({0,-.16f,0},{0,1.88f,0},.105f,.073f,rgb(0x885235),6,Wood);
    shaft({0,.02f,0},{0,.36f,0},.19f,.13f,iron,6);
    box({0,1.83f,0},{.91f,.094f,.106f},iron);
    shaft({0,1.39f,0},{.325f,1.8f,0},.048f,.047f,iron,4);
    for(int i:{-1,1}) {
        float x=i*.39f;
        shaft({x,1.51f,0},{x,1.78f,0},.092f,.127f,rgb(0xffce70),6,Lit);
        shaft({x,1.46f,0},{x,1.51f,0},.07f,.12f,iron,6);
        shaft({x,1.78f,0},{x,1.94f,0},.18f,.019f,iron,6);
    }
}

void crate() {
    Color oak=rgb(0x9f6033),trim=rgb(0xd1904e);
    box({0,.28f,0},{.74f,.63f,.74f},oak,Wood);
    for(int i:{-1,1}) {
        box({0,.28f+i*.30f,0},{.795f,.065f,.795f},trim,Wood);
        for(int j:{-1,1}) box({.35f*i,.28f,.35f*j},{.084f,.59f,.084f},trim,Wood);
        shaft({-.29f,0,i*.375f},{.29f,.56f,i*.375f},.06f,.06f,trim,4,Wood);
        shaft({i*.375f,0,-.29f},{i*.375f,.56f,.29f},.06f,.06f,trim,4,Wood);
    }
}
