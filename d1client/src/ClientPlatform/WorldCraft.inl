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
    Color clay=rgb(0x968061),gold=rgb(0xc89445),bronze=rgb(0x52402b);
    auto turn=[&](float a,float b,float u,float v,Color c) {
        shaft({0,a*h,0},{0,b*h,0},u*r,v*r,c,10);
    };
    turn(-.05f,.09f,.66f,.8f,bronze);
    turn(.09f,.61f,.8f,1,clay);
    turn(.61f,.69f,1,.97f,gold);
    turn(.69f,.79f,.97f,.65f,bronze);
    turn(.79f,.87f,.67f,.78f,gold);
    turn(.87f,1,.74f,id==3138?.4f:.09f,clay);
    turn(.28f,.39f,.91f,.955f,rgb(0x3d6751));
    turn(.257f,.286f,.913f,.92f,gold);
    turn(.39f,.418f,.957f,.964f,gold);
    if(id==3138) {
        turn(1,1.04f,.383f,.389f,bronze);
        turn(1.04f,1.134f,.19f,.12f,gold);
    }
    for(int k=0;k<10;k++) {
        auto at=[&](float a,float y,float d) {
            return V{r*d*sinf((k+a)*tau/10),y*h,r*d*cosf((k+a)*tau/10)};
        };
        face(at(-.16f,.59f,1.02f),at(0,.44f,.977f),at(.16f,.59f,1.02f),at(0,.54f,1.014f),bronze);
        face(at(-.19f,.83f,.762f),at(0,.956f,.559f),at(.19f,.83f,.762f),at(0,.892f,.754f),gold);
    }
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
    V fork{.042f*w,.42f*h,.02f};
    shaft({0,-.1f,0},fork,.056f*w,.031f*w,bark,7,Wood);
    shaft(fork,{-.018f*w,h,0},.034f*w,.004f,bark,6,Wood);
    for(int i=0;i<10;i++) {
        float a=i*2.4f+rand01(seed)*tau;
        float bend=.51f+.26f*rand01(seed+3*i);
        float span=side*(1-.057f*i);
        auto at=[&](float r,float y,float angle=0.f) {
            return V{cosf(a+angle)*span*r,h*(.3f+i*.045f+y),sinf(a+angle)*span*r};
        };
        V base=mix(fork,{-.018f*w,h,0},(i-2)*.075f);
        V mid=at(bend,.145f),tip=at(1,.31f);
        shaft(base,mid,.028f*w,.014f*w,bark,5,Wood);
        shaft(mid,tip,.015f*w,.002f,bark,4,Wood);
        if(near) for(int k:{-1,1}) {
            V split=at(.84f,.23f+.052f*k,k*.41f);
            shaft(mid,split,.011f*w,.005f*w,bark,4,Wood);
            shaft(split,at(.97f,.33f+.048f*k,k*.54f),.005f*w,0,bark,3,Wood);
            shaft(mix(mid,tip,.6f),at(.85f,.355f,.23f*k),.006f*w,0,bark,3,Wood);
        }
        if(snow) clump(mid,span*.55f,h*.138f,span*.56f,rgb(0xc2dbe6),seed+7*i);
        if(i<5) shaft(at(.37f,-.31f-i*.045f),mix(V{},fork,.51f),.01f*w,.042f*w,bark,5,Wood);
    }
}
