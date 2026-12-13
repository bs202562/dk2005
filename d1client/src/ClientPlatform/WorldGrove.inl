// Layer the silhouette and value of a crown or a boulder. Shared edges keep
// the irregular facets watertight without any per-frame mesh allocations.
void clump(V p,float w,float h,float depth,Color c,unsigned seed,bool rock=false) {
    constexpr int n=7;
    V lower[n],upper[n];
    Finish finish=rock?Rock:c.b<c.g*.8f?Leaves:Plain;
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
    bool fringe=finish==Leaves && !depthPass && distance2(space.at.x,space.at.z)<sq(11);
    float flutter=.086f*sinf(2.12f*clockTime+rand01(seed)*tau);
    for(int i=0,j=n-1;i<n;j=i++) {
        float light=.88f+.2f*rand01(seed+i);
        face(lower[j],lower[i],upper[i],upper[j],shade(c,light),finish);
        face(upper[j],upper[i],tip,tip,shade(c,light*(rock?1.12f:1.27f)),finish);
        if(!rock) face(lower[i],lower[j],bottom,bottom,shade(c,.64f),finish);
        if(fringe && bower.id && w>.19f) {
            V root=mix(lower[j],lower[i],.5f);
            float a=(i-.5f)*tau/n;
            float size=.92f+.35f*rand01(seed+11+i);
            root.y-=h*(.31f+.1f*size);
            Color leaf=c.r>c.g?rgb(0xff8937):rgb(0xd4efbc);
            spray(Plant::Oak,root,w*size,1.17f*h*size,a-PI*.5f,-.17f*w,
                shade(leaf,.91f+rand01(seed+i)*.19f),a+seed%13);
        } else if(fringe) {
            // Folded groups of outer leaves break the flat hull silhouette.
            for(int k=0;k<3;k++) {
                V root=mix(lower[i],lower[j],(k+.5f)/3);
                V stem=mix(root,p,.33f);
                V mid=mix(root,upper[i],.21f);
                V far=mix(p,root,1.15f+rand01(seed+3*i+k)*.23f);
                far.y+=h*(flutter-.09f*k);
                V side=Vector3Scale(Vector3Subtract(lower[i],lower[j]),.22f);
                V ridge=mix(mid,far,.45f);ridge.y+=.063f*h;
                face(stem,Vector3Add(mid,side),far,ridge,shade(c,1.12f),Leaves);
                face(stem,ridge,far,Vector3Subtract(mid,side),shade(c,.79f),Leaves);
            }
        }
    }
}
void groveTree(unsigned seed,bool autumn,bool near) {
    Color bark=rgb(0x734634),leaf=rgb(autumn?(seed%2?0xad4e20:0xb46525):(seed%2?0x4d793e:0x4c813a));
    float bend=rand01(seed+11)*.46f-.23f;
    V base{0,-.15f,0},joint{bend,1.26f,.04f},fork{-.06f,2.55f,-.1f};
    shaft(base,joint,.235f,.146f,bark,6,Wood);
    shaft(joint,fork,.15f,.094f,shade(bark,1.23f),6,Wood);
    for(int i=0;i<3;i++) {
        float a=i*2.0944f;
        V tip{.85f*sinf(a),2.07f+.62f*rand01(seed+i),.83f*cosf(a)};
        shaft(mix(joint,fork,.14f*i),tip,.117f,.063f,bark,5,Wood);
        if(near) {
            shaft({.56f*sinf(a),-.11f,.51f*cosf(a)},mix(base,joint,.46f),.079f,.135f,bark,5,Wood);
            if(!depthPass) clump({.31f*sinf(a),.067f,.36f*cosf(a)},.28f,.17f,.24f,rgb(0x658246),seed+i*9);
        }
        clump(tip,.85f,.69f,.8f,shade(leaf,.76f+i*.09f),seed+34*i);
        if(near) {
            V b{tip.x*1.42f,tip.y+.22f,tip.z*1.42f};
            clump(b,.58f,.39f,.55f,shade(leaf,1.17f),seed+120+i);
        }
    }
    clump({-.04f,3.08f,-.06f},1.12f,.91f,1.09f,shade(leaf,1.24f),seed+62);
    if(near && !depthPass) {
        for(int k=0;k<3;k++) {
            float a=k*2.0944f;
            spray(Plant::Fern,{.37f*sinf(a),-.03f,.37f*cosf(a)},.99f,.61f,-a,.32f,WHITE,a);
        }
        if(!autumn && seed%3!=0)
            spray(Plant::Ivy,{bend,1.07f,.12f},.98f,1.19f,0,.04f,rgb(0xced797),seed%9);
    }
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
void waysideLight(bool detail) {
    Color iron=rgb(0x263245),brass=rgb(0xca8a4c),rim=rgb(0x8e6744);
    shaft({0,-.16f,0},{0,1.88f,0},.093f,.051f,iron,8,Iron);
    shaft({0,.015f,0},{0,.359f,0},.181f,.105f,iron,8);
    for(float t:{.021f,.107f,.354f,.467f,1.367f,1.679f,1.85f}) {
        float r=t<.25f?.187f:t<.48f?.113f:.091f;
        shaft({0,t,0},{0,t+.039f,0},r,r-.006f,brass,8);
    }
    shaft({0,1.889f,0},{0,2.036f,0},.066f,0,brass,7);
    for(int i:{-1,1}) {
        float x=i*.39f;
        V peak{.197f*i,1.858f,0};
        shaft({0,1.78f,0},peak,.041f,.032f,iron,6);
        shaft(peak,{x,1.892f,0},.033f,.025f,iron,6);
        shaft({0,1.382f,0},{.29f*i,1.867f,0},.026f,.018f,brass,5);
        if(detail) {
            V p{.21f*i,1.72f,0};
            for(int j=1;j<=8;j++) {
                float t=j*.125f,a=5.48f*t,r=.09f-.06f*t;
                V q{i*(.12f+r*cosf(a)),1.72f+r*sinf(a),0};
                shaft(p,q,.015f,.014f,brass,4);p=q;
            }
        }
        shaft({x,1.403f,0},{x,1.518f,0},.014f,.114f,iron,6);
        shaft({x,1.482f,0},{x,1.519f,0},.111f,.118f,rim,6);
        shaft({x,1.774f,0},{x,1.906f,0},.164f,.034f,iron,6);
        shaft({x,1.764f,0},{x,1.783f,0},.154f,.162f,brass,6);
        shaft({x,1.898f,0},{x,1.974f,0},.046f,.004f,brass,6);
        for(int j=0;j<6;j++) {
            auto corner=[&](int index,float radius,float h) {
                float a=tau*index/6;
                return V{x+radius*cosf(a),h,radius*sinf(a)};
            };
            V a=corner(j,.138f,1.769f),b=corner(j+1,.138f,1.769f);
            V d=corner(j,.107f,1.514f),c=corner(j+1,.107f,1.514f);
            if(avenue.id) streetPanel(StreetPanel::Lantern,a,b,c,d);
            else face(a,b,c,d,rgb(0xffce70),Lit);
            if(detail) {
                shaft(d,a,.012f,.011f,iron,4);
                shaft(corner(j,.164f,1.779f),{x,1.921f,0},.011f,.008f,rim,4);
            }
        }
    }
}

// The casks share a cooper's profile. Their axes and openings come from
// the MAP image, including the two end views and the three-cask stack.
void cooperage(unsigned id,unsigned seed,float r,float h,bool close) {
    const bool side=id==345 || id==347;
    const bool metal=id==54 || id==465 || id==687;
    const bool open=id==54 || id==3258 || id==3259;
    const bool detail=close && !depthPass;
    Color oak=rgb(id==1529?0x874923:id==342?0xb88049:0xa16034);
    Color iron=rgb(id==687?0x776348:0x424457),edge=rgb(0x988a69);
    const int n=detail?12:8;
    auto point=[&](float x,float y,float z)->V {
        return side ? V{h*(y-.5f),r*(1-x),r*z} : V{r*x,h*y,r*z};
    };
    auto size=[&](float y){return metal?1.f:open?.89f+.10f*y:1-.148f*fabsf(2*y-1);};
    float offset=rand01(seed)*tau;
    for(int i=0;i<n;++i) {
        float a=offset+tau*i/n,b=offset+tau*(i+1)/n;
        float x=cosf(a),z=sinf(a),u=cosf(b),v=sinf(b);
        auto panel=[&](float lo,float hi,float f,float g,Color c,Finish finish=Plain) {
            face(point(x*f,lo,z*f),point(x*g,hi,z*g),point(u*g,hi,v*g),point(u*f,lo,v*f),c,finish);
        };
        float wear=rand01(seed+11*i);
        Color paint=shade(metal?(wear<.32f?rgb(0x8b4928):iron):oak,.81f+.37f*wear);
        float top=open && !metal?.93f+wear*.07f:1.f;
        panel(0,.5f,size(0),size(.5f),shade(paint,.84f),metal?Plain:Wood);
        panel(.5f,top,size(.5f),size(top),paint,metal?Plain:Wood);
        if(!detail) {
            face(point(0,1,0),point(u*size(1),top,v*size(1)),point(x*size(1),top,z*size(1)),
                 point(0,1,0),open?rgb(0x302025):paint);
            if(side) face(point(0,0,0),point(x*size(0),0,z*size(0)),point(u*size(0),0,v*size(0)),point(0,0,0),oak);
            continue;
        }
        if(!metal) {
            // Dark joint on the leading edge of each stave.
            float endX=u,endZ=v;
            u=.94f*x+.06f*u;v=.94f*z+.06f*v;
            panel(0,.5f,size(0)+.006f,size(.5f)+.006f,rgb(0x603722));
            panel(.5f,top,size(.5f)+.006f,size(top)+.006f,rgb(0x6d402d));
            u=endX;v=endZ;
        }
        for(float y:{.155f,.805f}) {
            float f=size(y)+.046f,g=size(y+.074f)+.046f;
            panel(y,y+.064f,f,g,iron);
            panel(y+.064f,y+.078f,g,g,edge);
            panel(y+.078f,y+.078f,g,g-.057f,shade(edge,1.23f));
            if(i%3==0) {
                float d=(f+g)*.25f;
                shaft(point((x+u)*d,y+.032f,(z+v)*d),point((x+u)*(d+.017f),y+.032f,(z+v)*(d+.017f)),
                      r*.056f,r*.044f,rgb(0xce9c57),5);
            }
        }
        float rim=size(top);
        panel(top,top,rim,rim-.083f,metal?edge:shade(oak,1.43f));
        panel(top,open?.25f:.947f,rim-.083f,rim-.083f,shade(paint,.43f));
        if(side) panel(0,0,size(0)-.083f,size(0),shade(oak,1.31f));
    }
    for(int sign:{1,-1}) {
        if(sign<0 && !side) break;
        float y=open?.25f:sign==1?.947f:.012f;
        float lid=size(sign==1?1.f:0.f)-.028f;
        shaft(point(0,y-.012f,0),point(0,y,0),r*lid,r*lid,open?rgb(0x23171a):metal?iron:shade(oak,1.14f),12,metal?Plain:Wood);
        if(open) break;
        y+=sign==1?.009f:-.021f;
        if(!metal) for(float x:{-.45f,-.15f,.15f,.45f}) {
            float z=sqrtf(lid*lid-x*x)*.95f;
            face(point(x,y,-z),point(x,y,z),point(x+.022f,y,z),point(x+.022f,y,-z),rgb(0x57331e));
        }
        shaft(point(.29f,y,-.24f),point(.29f,y+sign*.024f,-.24f),r*.115f,r*.103f,metal?edge:rgb(0x693b23),7);
    }
}

void fallenTrunk(unsigned seed,float w,float h,bool fork,bool close) {
    Color bark=rgb(0x603d2d),pith=rgb(0xd59754);
    float r=w*(fork?.182f:.286f);
    V top={-.05f*w,h*(fork?.6f:.97f),0};
    shaft({0,-.08f,0},top,r*1.32f,r,bark,9,Wood);
    int limbs=fork?3:0;
    for(int j=0;j<limbs;++j) {
        float a=2.1f*j+rand01(seed)*tau;
        V cut={.33f*w*sinf(a),h*(.97f-.107f*j),.33f*w*cosf(a)};
        shaft(mix({0,0,0},top,.52f),cut,r*.72f,r*.36f,bark,6,Wood);
        shaft(cut,Vector3Add(cut,{0,.014f,0}),r*.31f,r*.31f,pith,6);
    }
    if(!close || depthPass) return;
    for(int j=0;j<7;++j) {
        float a=tau*j/7;
        V at={.47f*w*cosf(a),-.05f,.47f*w*sinf(a)};
        V knee=mix(at,top,.49f);
        shaft(at,knee,r*.24f,r*.45f,shade(bark,.9f+.38f*rand01(seed+j)),5,Wood);
        if(j%2) clump(mix(at,top,.19f),r*.49f,r*.39f,r*.44f,rgb(0x758645),seed+j);
    }
    for(int j=0;j<5;++j) {
        V p=Vector3Add(top,{0,.006f*j,0});
        float radius=(.88f-.175f*j)*r;
        shaft(p,Vector3Add(p,{0,.008f,0}),radius,radius,shade(pith,j%2?.81f:1.f),9);
    }
}

void crate() {
    Color oak=rgb(0x79452b),trim=rgb(0xb17a44);
    box({0,.28f,0},{.74f,.63f,.74f},oak,Wood);
    for(int i:{-1,1}) {
        box({i*.36f,.579f,0},{.072f,.087f,.795f},trim,Wood);
        box({0,.579f,i*.36f},{.646f,.087f,.072f},trim,Wood);
        box({0,0,i*.36f},{.795f,.085f,.072f},trim,Wood);
        for(int j:{-1,1}) box({.35f*i,.28f,.35f*j},{.084f,.59f,.084f},trim,Wood);
        shaft({-.29f,0,i*.375f},{.29f,.56f,i*.375f},.06f,.06f,trim,4,Wood);
        shaft({i*.375f,0,-.29f},{i*.375f,.56f,.29f},.06f,.06f,trim,4,Wood);
    }
    if(!depthPass) for(int j=-2;j<=2;++j)
        box({j*.13f,.598f,0},{.119f,.016f,.653f},shade(oak,1.18f+.061f*j),Wood);
}

void roadTyres(float w,float h,unsigned id,bool near) {
    int count=id==92?1:id<95 || id>=97?3:2;
    bool leaning=id>=93 && id<=96;
    float r=std::min(w*(leaning?.255f:.46f),h/(.51f*(count-leaning)));
    float thick=r*.51f;
    const int n=near && !depthPass?12:8;
    Color rubber=rgb(id<94?0x3f5144:0x34313a);
    for(int i=0;i<count;i++) {
        const bool tipped=leaning && i==count-1;
        float dx=(id==93 || id==96?1.f:-1.f)*r;
        float roll=tipped?(count==3?1.03f:.49f):0;
        float bottom=tipped?r*sinf(roll)-.03f:thick*i-.03f;
        auto point=[&](float a,float d,float t) {
            float x=cosf(a)*d*r;
            float x0=leaning?(tipped?.92f:-.62f)*dx:0;
            return V{x0+x*cosf(roll)-t*thick*sinf(roll),bottom+x*sinf(roll)+t*thick*cosf(roll),sinf(a)*d*r};
        };
        for(int j=0;j<n;++j) {
            float a=tau*j/n,b=tau*(j+1)/n;
            auto strip=[&](float r0,float t0,float r1,float t1,Color col) {
                face(point(a,r0,t0),point(a,r1,t1),point(b,r1,t1),point(b,r0,t0),col);
            };
            strip(.86f,0,1,.19f,shade(rubber,.61f));
            strip(1,.19f,1,.81f,shade(rubber,j%2?.93f:1.11f));
            strip(1,.81f,.86f,1,shade(rubber,1.43f));
            strip(.86f,1,.57f,1,rubber);
            strip(.57f,1,.49f,.89f,shade(rubber,1.37f));
            strip(.49f,.89f,.49f,0,shade(rubber,.46f));
            if(tipped) strip(.49f,0,.86f,0,rubber);
        }
    }
}

void salvage(V root,unsigned id,float w,float h,unsigned seed,bool detailed) {
    if(id==52 || id==53) {
        float dir=id==52?-1.f:1.f;
        place(Vector3Add(root,{dir*w*.11f,0,0}));
        cooperage(54,seed,w*.19f,h*.91f,detailed);
        for(int i=0;i<4;++i) {
            float r=w*(.097f+.047f*rand01(seed+i));
            V p{w*dir*(.22f*i-.36f),.69f*r,w*(i%2?.28f:-.16f)};
            clump(p,r,r*.88f,r,shade(rgb(0x867f67),.62f+.55f*rand01(seed+i+7)),seed+i);
            if(detailed) shaft(Vector3Add(p,{0,r*.61f,0}),Vector3Add(p,{.066f,r*1.12f,0}),
                               r*.09f,r*.29f,rgb(0x53463d),5);
        }
        return;
    }
    if(id>=879 && id<=882) {
        int count=id==879?2:4;
        float yaw=id==881?1.23f:id==880?.68f:-.44f;
        float step=w*(id==879?.32f:.225f);
        for(int j=0;j<count;++j) {
            float a=step*(j-(count-1)*.5f);
            place(Vector3Add(root,{a*cosf(yaw),0,-a*sinf(yaw)}),yaw+.37f*rand01(seed+j));
            float top=h*(.46f+.27f*rand01(seed+j));
            box({0,top*.44f,0},{step*1.22f,top,step*.89f},rgb(0x897869),Stone);
            box({0,top*.94f,0},{step*1.09f,.067f,step*.76f},rgb(0xb39c81),Stone);
        }
        return;
    }
    bool burnt=id>=1458;
    if(burnt) for(int i=0;i<6;++i) {
        float a=i*2.4f,r=w*(.11f+.041f*rand01(seed+i));
        clump({.21f*w*cosf(a),r*.48f,.19f*w*sinf(a)},r,r,r,rgb(0x5d5148),seed+i,true);
    }
    int layers=burnt?2:id<=69?3:2;
    float thick=std::min(h/(layers+.6f),.047f*w);
    for(int j=0;j<layers;++j) {
        float angle=(id%2?-.49f:.53f)+(j%2?1.29f:0);
        for(int i=0;i<(burnt?2:3);++i) {
            float d=(i-1)*.158f*w;
            float y=thick*(.4f+j)+(burnt?.074f*w:0);
            place(Vector3Add(root,{d*sinf(angle),y,d*cosf(angle)}),angle+.26f*rand01(seed+i*6+j));
            float length=w*(.65f+.245f*rand01(seed+i*8+j));
            Color paint=shade(rgb(burnt?0x523329:0x745038),.75f+.39f*rand01(seed+i+6*j));
            box({0,0,0},{length,thick,w*.132f},paint,Wood);
            if(detailed && j==layers-1) for(float sign:{-1.f,1.f})
                box({length*sign*.395f,.5f*thick,0},{.035f,.013f,.034f},rgb(0x453437));
        }
    }
}
