// Grounding for static objects, computed once per zone. Leave grouped
// portal markers untouched so entrance lights can spill onto their floors.
Texture2D contact{};
constexpr int density=4;
void bakeContact() {
    int w=scene.width*density,h=scene.height*density;
    std::vector<unsigned char> pixels(size_t(w)*h,255);
    using S=Shape;
    for(auto& p:layout) {
        if(p.shape==S::Floor || p.shape==S::Joined) continue;
        bool wall=p.shape==S::Wall || p.shape==S::Gallery || p.shape==S::Cellar || p.shape==S::Sandbags || p.shape==S::Fence;
        bool tree=p.shape==S::Bare || p.shape==S::Oak || p.shape==S::FrostTree || p.shape==S::Autumn;
        float width=tree?.19f:p.shape==S::Reed?.21f:.49f;
        float x=(p.x+.5f)*density,z=(p.z+.5f)*density;
        float a=std::min(p.w*width,9.f)*density,b=std::min(p.depth*width,8.f)*density;
        float falloff=density*(.33f+std::min(1.f,.16f*p.h));
        float extent=a+falloff,reach=b+falloff+fabsf(p.slope)*extent;
        float power=std::min(.69f,.25f+.15f*p.h);
        for(int j=std::max(0,int(z-reach)); j<h && j<z+reach; ++j) {
            for(int i=std::max(0,int(x-extent)); i<w && i<x+extent; ++i) {
                float u=i+.5f-x,v=j+.5f-z-p.slope*u;
                float dist=wall?std::max(fabsf(u)-a,fabsf(v)-b):
                    sqrtf(sq(u/(a+falloff))+sq(v/(b+falloff)))*falloff;
                float weight=unit(1-dist/falloff);
                float cover=1-power*weight*weight*(3-2*weight);
                pixels[j*w+i]=std::min(pixels[j*w+i],(unsigned char)(255*cover));
            }
        }
    }
    Image img{pixels.data(),w,h,1,PIXELFORMAT_UNCOMPRESSED_GRAYSCALE};
    contact=LoadTextureFromImage(img);
    if(contact.id) SetTextureFilter(contact,TEXTURE_FILTER_BILINEAR);
}
// The limestone flutes taper together towards a single weathered summit.
void outcrop(unsigned seed,float w,float h,bool hollow,bool near) {
    Color chalk=rgb(hollow?0x8d875c:0xb49468);
    auto flute=[&](int index,float x,float z,float r,float top){
        V edge[9];
        const float heights[]={-.09f,.12f,.42f,.8f,1.f};
        const float radii[]={1.12f,.83f,.54f,.43f,.21f};
        float twist=rand01(seed+index)*.8f;
        for(int j=0;j<5;j++) {
            V next[9];
            for(int k=0;k<9;k++) {
                float a=tau*k/9+twist;
                float q=r*radii[j]*(.82f+.34f*rand01(seed+k+index+j*3));
                next[k]={x+q*cosf(a)+j*.024f*w,top*(heights[j]+.051f*rand01(seed+index+k)),z+q*sinf(a)};
            }
            for(int k=0;k<9;k++) {
                int t=(k+1)%9;
                if(j) face(edge[k],edge[t],next[t],next[k],shade(chalk,.72f+.112f*j+rand01(seed+k)*.24f),Rock);
                if(j==4) face(next[k],next[t],next[0],next[0],chalk,Rock);
            }
            std::copy_n(next,9,edge);
        }
    };
    flute(0,0,0,.34f*w,h);
    for(int k=0;k<6;k++) {
        float a=k*tau/6;
        flute(k+1,cosf(a)*w*.21f,sinf(a)*w*.21f,w*.21f,h*(.19f+.52f*rand01(seed+k)));
        if(!near) continue;
        V toe{cosf(a)*w*.46f,.024f,sinf(a)*w*.46f};
        shaft(toe,{toe.x*.46f,h*.32f,toe.z*.46f},.034f*w,.079f*w,rgb(0x5b4831),5,Wood);
        clump({toe.x*.88f,.16f,toe.z*.85f},.51f,.43f,.56f,rgb(0x63813c),seed+17*k);
    }
}
void jar(float w,float h,unsigned id) {
    float r=w*.41f;
    Color clay=rgb(0xb48553),gold=rgb(0xe5ad58),bronze=rgb(0x513624);
    bool tall=id==3140;
    Color glaze=rgb(tall?0x27665e:0x427569);
    auto turn=[&](float a,float b,float u,float v,Color c) {
        shaft({0,a*h,0},{0,b*h,0},u*r,v*r,c,10);
    };
    turn(-.04f,.09f,.69f,.82f,bronze);
    turn(.09f,.31f,.82f,1,clay);
    turn(.31f,.52f,1,.91f,glaze);
    turn(.29f,.33f,1.027f,1.027f,gold);
    turn(.51f,.54f,.964f,.953f,gold);
    turn(.54f,.64f,.92f,.75f,shade(clay,1.16f));
    turn(.64f,.68f,.78f,.739f,bronze);
    turn(.68f,.72f,.754f,.746f,gold);
    turn(.72f,.834f,.72f,tall?.43f:.64f,clay);
    turn(.834f,1,tall?.43f:.64f,id==3138?.31f:tall?.08f:.24f,shade(clay,1.17f));
    if(depthPass) return;
    for(int k=0;k<10;++k) {
        auto at=[&](float a,float y,float d) {
            return V{r*d*sinf((k+a)*tau/10),y*h,r*d*cosf((k+a)*tau/10)};
        };
        face(at(-.35f,.422f,.968f),at(0,.34f,1.014f),at(.35f,.422f,.968f),at(0,.5f,.947f),gold);
        face(at(-.18f,.422f,.997f),at(0,.386f,.997f),at(.18f,.422f,.997f),at(0,.46f,.97f),bronze);
    }
}
// ImageObject 183..186 are complete derelict cars. The adjacent trucks are
// split over multiple MAP objects and must not use this single-piece model.
void oldCar(unsigned id,bool close) {
    Color lacquer=rgb(id==184?0x596675:id==186?0x576555:0x464d4d);
    Color rust=rgb(0x7c432b),steel=rgb(0x938676),tyre=rgb(0x28242a),glass=rgb(0x18222d);
    box({0,.405f,0},{1.38f,.29f,3.16f},shade(lacquer,.71f));
    box({0,.697f,-.34f},{1.41f,.43f,2.35f},lacquer);
    box({0,.673f,1.19f},{1.36f,.256f,.969f},shade(lacquer,1.12f));
    box({0,1.394f,-.304f},{1.226f,.114f,1.29f},lacquer);
    for(float side:{-1.f,1.f}) {
        V front={side*.695f,.882f,.823f},rear={side*.695f,.882f,-1.34f};
        V top={side*.595f,1.369f,.30f},back={side*.595f,1.369f,-.92f};
        face(front,top,back,rear,glass);
        shaft(front,top,.059f,.048f,steel,5);
        shaft(rear,back,.076f,.074f,lacquer,5);
        shaft(mix(rear,front,.45f),mix(back,top,.45f),.047f,.051f,lacquer,5);
        box({side*.71f,.825f,-.336f},{.042f,.039f,2.12f},steel);
        box({side*.757f,.54f,1.193f},{.17f,.281f,.981f},lacquer);
        box({0,.339f,side*1.61f+.045f},{1.63f,.126f,.15f},steel);
        for(int j:{-1,1}) {
            float z=j*1.084f;
            bool flat=id!=184 && (side>0)==(j==1);
            V start={side*.61f,.31f,z},end={side*(flat?.973f:.89f),flat?.249f:.31f,z};
            shaft(start,end,.329f,.326f,tyre,10);
            shaft(end,Vector3Add(end,{.053f*side,0,0}),.197f,.159f,flat?rust:steel,8);
            if(!close) continue;
            shaft(Vector3Add(end,{.052f*side,0,0}),Vector3Add(end,{.071f*side,0,0}),.104f,.09f,tyre,8);
            box({side*.718f,.68f,z*.346f},{.048f,.04f,.145f},steel);
        }
        V head={side*.588f,.683f,1.68f};
        shaft(head,Vector3Add(head,{0,0,.069f}),.117f,.093f,side<0?glass:rgb(0xc7a775),8);
        box({side*.618f,.681f,-1.53f},{.133f,.129f,.06f},rgb(0x812624));
        if(close) {
            V corner=mix(top,back,.13f);
            face(corner,mix(front,top,.17f),mix(front,top,.64f),corner,rgb(0x557281));
            for(int i=0;i<4;++i) {
                float x=side*.145f*(i+1);
                box({x,.806f,1.1f+i*.09f},{.021f,.023f,.38f},i%2?steel:rust);
            }
        }
    }
    face({-.691f,.884f,.832f},{.691f,.884f,.832f},{.598f,1.37f,.31f},{-.598f,1.37f,.31f},glass);
    face({.691f,.884f,-1.34f},{-.691f,.884f,-1.34f},{-.598f,1.37f,-.92f},{.598f,1.37f,-.92f},glass);
    if(!close) return;
    face({-.59f,1.363f,.327f},{-.133f,1.363f,.327f},{-.456f,.895f,.834f},{-.678f,.895f,.834f},rgb(0x41535d));
    box({0,.644f,1.69f},{.779f,.304f,.05f},tyre);
    for(int i=-4;i<=4;++i) box({i*.083f,.644f,1.724f},{.034f,.291f,.033f},i%2?rust:steel);
}

void posterColumn(float w,float h) {
    Color metal=rgb(0x354b46),gold=rgb(0xc69149),paper=rgb(0xdfcda3);
    float r=std::min(w*.427f,h*.253f);
    shaft({0,-.05f,0},{0,h*.827f,0},r,r,rgb(0x716755),10);
    for(float t:{0.f,.143f,.765f,.837f}) {
        shaft({0,h*t,0},{0,h*(t+.021f),0},r*1.13f,r*1.13f,metal,10);
        shaft({0,h*(t+.021f),0},{0,h*(t+.035f),0},r*1.09f,r*1.064f,gold,10);
    }
    shaft({0,h*.856f,0},{0,h,0},r*1.224f,r*.256f,metal,10);
    for(int i=0;i<10;++i) {
        float a=tau*i/10,b=tau*(i+1)/10;
        auto at=[&](float u,float y,float s)->V{
            float angle=a+(b-a)*u;
            return {s*r*cosf(angle),h*y,s*r*sinf(angle)};
        };
        shaft(at(0,.857f,1.226f),at(0,1,.259f),.022f,.012f,gold,4);
        if(!depthPass && avenue.id) {
            float u=(i%2)*.5f;
            streetPanel(StreetPanel::Notices,at(0,.764f,1.017f),at(1,.764f,1.017f),
                at(1,.176f,1.017f),at(0,.176f,1.017f),WHITE,u,u+.5f);
            if(i%3==0) shaft(at(0,.76f,1.026f),at(0,.18f,1.026f),.014f,.013f,metal,4);
            continue;
        }
        if(depthPass || i%2) continue;
        float y=.241f+.073f*(i%3);
        face(at(.09f,y,1.04f),at(.1f,y+.348f,1.04f),at(.92f,y+.339f,1.04f),at(.91f,y,1.04f),paper);
        face(at(.2f,y+.09f,1.066f),at(.2f,y+.3f,1.066f),at(.8f,y+.3f,1.066f),at(.8f,y+.09f,1.066f),
             rgb(i%4?0x39415c:0x953627));
    }
    shaft({0,h,0},{0,h*1.04f,0},r*.23f,0,gold,7);
}
void callBox(float w,float h,bool scarlet) {
    float r=std::min(w*.36f,h*.21f);
    Color paint=rgb(scarlet?0x973325:0x516475),edge=shade(paint,1.36f);
    box({0,.054f,0},{r*2.32f,.12f,r*2.32f},rgb(0x393444));
    box({0,h*.46f,0},{r*1.88f,h*.91f,r*1.88f},rgb(0x23364a));
    for(int i:{-1,1}) {
        for(int j:{-1,1}) box({i*r,h*.46f,j*r},{.087f,h*.91f,.087f},paint);
        for(int j=-1;j<=1;j++) {
            box({r*i,h*.46f,j*.48f*r},{.067f,h*.9f,.025f},paint);
            box({j*.48f*r,h*.46f,r*i},{.025f,h*.9f,.067f},paint);
        }
        for(float t:{.22f,.42f,.62f,.82f}) {
            box({r*i,h*t,0},{.056f,.041f,2*r},edge);
            box({0,h*t,r*i},{2*r,.041f,.056f},edge);
        }
        box({0,h*.87f,r*i},{1.69f*r,.078f,.038f},rgb(0xffd181),Lit);
    }
    if(!depthPass && avenue.id) for(int j=0;j<4;j++) {
        auto side=[&](float x,float y,float d) {
            switch(j) {
                case 0: return V{x*r,y*h,d*r};
                case 1: return V{d*r,y*h,-x*r};
                case 2: return V{-x*r,y*h,-d*r};
                default:return V{-d*r,y*h,x*r};
            }
        };
        streetPanel(StreetPanel::Glass,side(-1,.82f,.983f),side(1,.82f,.983f),
                    side(1,.22f,.983f),side(-1,.22f,.983f));
        streetPanel(StreetPanel::Notices,side(-.89f,.208f,1.045f),side(.89f,.208f,1.045f),
                    side(.89f,.049f,1.045f),side(-.89f,.049f,1.045f),WHITE,0,1,.13f*j,.55f+.13f*j);
        for(float u:{-.91f,.91f})
            shaft(side(u,.045f,1.05f),side(u,.868f,1.05f),.017f,.016f,rgb(0xc18b4a),5);
        if(j==0) {
            for(float t:{.368f,.501f}) shaft(side(.79f,t,1),side(.79f,t,1.22f),.032f,.027f,edge,6);
            shaft(side(.79f,.368f,1.22f),side(.79f,.501f,1.22f),.022f,.022f,rgb(0xf1bf72),7);
        }
    }
    box({0,h*.94f,0},{r*2.37f,h*.072f,r*2.37f},paint);
    Color brass=rgb(0xb8874d);
    box({0,h*.972f,0},{r*2.4f,h*.017f,r*2.4f},brass);
    // Raised, pitched roof with rolled corner seams and a brass ventilator.
    for(int j=0;j<4;++j) {
        auto corner=[&](int k,float t) {
            float scale=r*(1.16f-.85f*t);
            return V{(k%4<2?-1:1)*scale,h*(.98f+.078f*t),(k%4==1 || k%4==2?1:-1)*scale};
        };
        face(corner(j,0),corner(j+1,0),corner(j+1,1),corner(j,1),shade(paint,.92f),Slate);
        shaft(corner(j,0),corner(j,1),.022f,.016f,brass,5);
    }
    box({0,h*1.055f,0},{r*.68f,h*.028f,r*.68f},paint);
    shaft({0,h*1.064f,0},{0,h*1.097f,0},r*.297f,r*.207f,brass,8);
    shaft({0,h*1.097f,0},{0,h*1.131f,0},r*.22f,0,edge,8);
}
void winterTree(unsigned seed,float h,float w,bool snow,bool near) {
    const Color bark=rgb(snow?0xb1bdc4:0x684533);
    float side=w*.46f;
    V fork{.042f*w,.42f*h,.02f},crook{-.037f*w,.21f*h,.038f*w};
    V neck{-.05f*w,.69f*h,-.021f*w},crown{.017f*w,h,.032f*w};
    shaft({0,-.1f,0},crook,.077f*w,.042f*w,bark,8,Wood);
    shaft(crook,fork,.045f*w,.032f*w,bark,7,Wood);
    shaft(fork,neck,.035f*w,.023f*w,bark,7,Wood);
    shaft(neck,crown,.024f*w,.004f,bark,6,Wood);
    for(int i=0;i<10;i++) {
        float a=i*2.4f+rand01(seed)*tau;
        float bend=.51f+.26f*rand01(seed+3*i);
        float span=side*(1-.057f*i);
        auto at=[&](float r,float y,float angle=0.f) {
            return V{cosf(a+angle)*span*r,h*(.3f+i*.045f+y),sinf(a+angle)*span*r};
        };
        V base=i<2?mix(crook,fork,.61f+i*.19f):i<8?mix(fork,neck,(i-2)*.173f):mix(neck,crown,(i-8)*.14f);
        V mid=at(bend,.145f),tip=at(1,.31f);
        shaft(base,mid,.028f*w,.014f*w,bark,5,Wood);
        V elbow=at(.84f,.206f,.144f);
        shaft(mid,elbow,.015f*w,.01f*w,bark,5,Wood);
        shaft(elbow,tip,.011f*w,.002f,bark,4,Wood);
        if(near) for(int k:{-1,1}) {
            V split=at(.84f,.23f+.052f*k,k*.41f);
            shaft(mid,split,.011f*w,.005f*w,bark,4,Wood);
            shaft(split,at(.97f,.33f+.048f*k,k*.54f),.005f*w,0,bark,3,Wood);
            shaft(elbow,at(.85f,.355f,.23f*k),.006f*w,0,bark,3,Wood);
        }
        if(snow) clump(mid,span*.55f,h*.138f,span*.56f,rgb(0xc2dbe6),seed+7*i);
        if(i<5) {
            V heel{.094f*w*cosf(a),.033f*h,.094f*w*sinf(a)};
            shaft(at(.46f,-.31f-i*.045f),heel,.006f*w,.033f*w,bark,5,Wood);
            shaft(heel,crook,.034f*w,.043f*w,bark,5,Wood);
            if(near && !snow) {
                heel.y=-.032f;
                spray(Plant::Fern,heel,.23f*w,.147f*w,a-PI*.5f,.098f*w,rgb(0xd1bb71),a);
                if(i%2) spray(Plant::Ivy,{mid.x,mid.y-.21f*h,mid.z},w*.19f,.22f*h,a,0,rgb(0xb79c5a),a);
            }
        }
    }
}
