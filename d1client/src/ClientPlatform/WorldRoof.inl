// The three headquarters share a single 17 x 25 image cut into tiles
// 6447..6871. There are no object records on this floor. The deck,
// landing mark and parked utility helicopter are measured in sector units.
const V parapet[]={
    {-.72f,0,8.61f},{8.25f,0,-.72f},{11.19f,0,-.72f},{16.7f,0,4.85f},
    {16.7f,0,17.96f},{11.17f,0,23.36f},{8.22f,0,23.36f},{-.72f,0,14.55f}
};
void roofDeck() {
    rlSetTexture(materials.id);
    rlBegin(RL_QUADS);
    auto slab=[](V p){vert(p,{2.2f,.15f},WHITE);};
    for(int i=0;i<8;i++) {
        slab(parapet[(i+1)%8]);slab(parapet[i]);
        slab({9,0,11});slab({9,0,11});
    }
    for(V p:{V{-28,-7,-28},V{-28,-7,52},V{46,-7,52},V{46,-7,-28}})
        vert(p,{-2.f,0},rgb(0x384153));
    rlEnd();
    rlSetTexture(0);
}
void parkedRotorcraft() {
    Color shell=rgb(0x3a5457),edge=rgb(0x859794),dark=rgb(0x1c2632),glass=rgb(0x1b354d);
    Color trim=rgb(0xb67f38);
    place({13.63f,0,4.34f},-.79f);
    // Faceted cabin built around transverse ribs. Wrap the screen onto
    // the forward three ribs, keeping a centre post and window frames.
    struct Section { float z,y,w,h; };
    const Section ribs[]={{-1.57f,1.19f,.225f,.29f},{-.81f,1.11f,.71f,.722f},
        {.23f,1.075f,.802f,.739f},{.87f,1.041f,.719f,.616f},
        {1.398f,.917f,.43f,.351f},{1.531f,.87f,.186f,.201f}};
    auto pt=[&](int k,int j) {
        const auto& r=ribs[k];
        float a=(j+.5f)*tau/10;
        return V{r.w*sinf(a),r.y+r.h*cosf(a),r.z};
    };
    for(int k=1;k<6;k++) for(int j=0;j<10;j++) {
        V a=pt(k-1,j),b=pt(k-1,j+1),c=pt(k,j+1),d=pt(k,j);
        bool window=k>=2 && k<=4 && (j==0 || j==1 || j==7 || j==8 || (j==9 && k==4));
        face(a,b,c,d,window?glass:j>=3 && j<=5?dark:shell);
        if(window) {
            shaft(a,b,.034f,.034f,dark,5);
            shaft(b,c,.026f,.026f,edge,5);
            shaft(c,d,.035f,.035f,dark,5);
            face(mix(a,b,.14f),mix(a,b,.27f),mix(c,d,.91f),mix(c,d,.98f),rgb(0x799bad));
        }
    }
    for(int k:{0,5}) for(int j=0;j<10;j++) {
        V center{0,ribs[k].y,ribs[k].z};
        face(pt(k,j),pt(k,j+1),center,center,dark);
    }
    for(float s:{-1.f,1.f}) {
        shaft({s*.79f,.116f,-1.247f},{s*.79f,.116f,1.23f},.074f,.074f,dark,7);
        shaft({s*.79f,.116f,1.23f},{s*.79f,.262f,1.524f},.075f,.053f,edge,7);
        for(float z:{-.76f,.74f})
            shaft({s*.79f,.116f,z},{s*.42f,.66f,z*.79f},.053f,.057f,edge,6);
        shaft({s*.51f,.779f,-1.097f},{s*.77f,.813f,.439f},.046f,.043f,trim,6);
        box({s*.33f,1.687f,-.483f},{.46f,.455f,1.38f},shell);
        for(int j=0;j<5;j++) box({s*.559f,1.72f,-.907f+.138f*j},{.036f,.245f,.065f},dark);
    }
    shaft({0,1.14f,-1.27f},{0,1.59f,-4.38f},.324f,.127f,shell,8);
    shaft({0,1.41f,-4.25f},{0,2.39f,-4.59f},.194f,.111f,shell,6,Plain,.63f);
    box({0,1.59f,-3.88f},{1.56f,.082f,.336f},edge);
    shaft({0,1.99f,-4.46f},{.23f,1.99f,-4.46f},.092f,.092f,dark,7);
    for(int i=0;i<3;i++) {
        float a=i*tau/3;
        shaft({.222f,1.99f,-4.46f},{.222f,1.99f+cosf(a)*.51f,-4.46f+sinf(a)*.51f},.046f,.062f,dark,4);
    }
    shaft({0,1.72f,0},{0,2.27f,0},.156f,.088f,edge,7);
    shaft({0,2.217f,0},{0,2.36f,0},.249f,.163f,dark,9);
    for(int j=0;j<4;j++) {
        place({13.63f,2.26f,4.34f},.31f+j*PI*.5f);
        box({1.823f,0,0},{3.44f,.045f,.129f},dark);
        box({3.41f,0,0},{.208f,.052f,.14f},trim);
    }
}
void landingPad() {
    Color chalk=rgb(0xd5c38e),edging=rgb(0x857c71),metal=rgb(0x425260);
    if(!depthPass) {
        place({9.56f,.013f,10.11f},PI*.25f);
        for(int i=0;i<64;i++) {
            auto pt=[](int k,float radius){return V{radius*sinf(tau*k/64),0,radius*cosf(tau*k/64)};};
            face(pt(i,2.65f),pt(i+1,2.65f),pt(i+1,2.47f),pt(i,2.47f),shade(chalk,.78f+.22f*rand01(i)));
        }
        for(int i:{-1,1}) box({i*.614f,0,0},{.235f,.018f,2.05f},chalk);
        box({0,0,0},{1.1f,.016f,.24f},chalk);
    }
    for(int i=0;i<8;i++) {
        V p=parapet[i],q=parapet[(i+1)%8],dir=Vector3Subtract(q,p);
        float length=Vector3Length(dir);
        place(mix(p,q,.5f),-atan2f(dir.z,dir.x));
        box({0,-3.58f,0},{length+.02f,7.16f,.206f},rgb(0x61717b),Stone);
        box({0,.045f,0},{length+.15f,.21f,.3f},edging);
        box({0,-.274f,0},{length+.14f,.116f,.36f},metal);
        if(depthPass) continue;
        for(float u=.98f;u<length-.87f;u+=1.63f) {
            float x=u-length*.5f;
            box({x,-2,0},{1.14f,2.17f,.295f},metal);
            for(float s:{-.253f,.253f}) box({x+s,-1.91f,0},{.41f,1.77f,.31f},rgb(0x263344));
        }
        place(p);
        shaft({0,.136f,0},{0,.26f,0},.181f,.137f,metal,7);
        shaft({0,.26f,0},{0,.416f,0},.124f,.081f,rgb(0xff4728),7,Lit);
    }
    // Keep the MIP access at the stairwell unobstructed.
    place({1.8f,0,8.12f},PI*.25f);
    for(float s:{-1.f,1.f}) {
        shaft({s*.857f,.77f,-.79f},{s*.857f,.77f,.83f},.034f,.034f,metal,5);
        for(float z:{-.79f,0.f,.83f}) shaft({s*.857f,0,z},{s*.857f,.77f,z},.032f,.032f,metal,5);
    }
    if(!depthPass) {
        // Distant rooftops below the pad give the edge a readable drop.
        // None of them extends to the playable surface.
        for(int j=0;j<21;j++) {
            float a=tau*j/21;
            float r=14.9f+rand01(34+j)*2.54f;
            V at{8.5f+r*sinf(a),-7,11.4f+r*cosf(a)};
            if(!visible(at.x,at.z,3.f) || distance2(at.x,at.z)>sq(21)) continue;
            place(at,PI*.25f);
            float h=1.92f+2.73f*rand01(j+143);
            float w=1.27f+rand01(j+131);
            box({0,h*.5f,0},{w,h,2.64f},rgb(0x4b494c),Stone);
            for(float side:{-1.f,1.f}) {
                face({side*w*.58f,h,1.42f},{side*w*.58f,h,-1.42f},
                     {0,h+.75f,-1.42f},{0,h+.75f,1.42f},rgb(j%2?0x573936:0x364659),Slate);
                face({-w*.5f,h,side*1.32f},{w*.5f,h,side*1.32f},
                     {0,h+.75f,side*1.32f},{0,h+.75f,side*1.32f},metal,Stone);
            }
            if(j%3) box({.27f,h+.76f,.62f},{.284f,.98f,.36f},metal,Stone);
        }
    }
    shadow(13.63f,4.34f,1.46f,1.72f,-.61f);
    parkedRotorcraft();
    place();
}
