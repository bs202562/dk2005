// A recessed, ribbed lantern above the ridge, with a flared copper skirt.
void bellTower(float x,float base,float r) {
    const Color lead=rgb(0x26333f),copper=rgb(0xd5924b),roof=rgb(0x396675);
    auto course=[&](float y,float t,float w,float v,Color c,Finish f=Plain) {
        shaft({x,base+y*r,0},{x,base+t*r,0},r*w,r*v,c,8,f);
    };
    course(-1.63f,.15f,.81f,.81f,rgb(0xac8570),Stone);
    course(-.14f,.03f,.91f,1.11f,lead);
    course(.03f,.12f,1.11f,1.09f,copper);
    course(.12f,.25f,1.09f,.84f,roof,Slate);
    course(.23f,1.17f,.66f,.66f,rgb(0x452b22),Wood);
    course(.37f,1.02f,.682f,.682f,rgb(0xffac49),Lit);
    for(int k=0;k<8;k++) {
        float a=k*tau/8;
        auto pt=[&](float w,float y)->V {return {x+w*r*cosf(a),base+y*r,w*r*sinf(a)};};
        shaft(pt(.746f,.21f),pt(.746f,1.23f),r*.125f,r*.088f,lead,5);
        shaft(pt(.746f,.84f),pt(.746f,1.16f),r*.078f,r*.22f,copper,5);
        shaft(pt(1.21f,1.33f),pt(.59f,1.83f),r*.047f,r*.041f,copper,4);
        shaft(pt(.59f,1.83f),pt(.07f,3.24f),r*.043f,r*.024f,copper,4);
    }
    course(1.1f,1.24f,.85f,1.23f,lead);
    course(1.24f,1.33f,1.23f,1.23f,copper);
    course(1.33f,1.83f,1.22f,.58f,roof,Slate);
    course(1.83f,3.24f,.58f,.07f,roof,Slate);
    course(3.1f,3.28f,.08f,.2f,copper);
    course(3.28f,3.71f,.2f,0,rgb(0xffd979));
}

// Two halves meet at the original cut between the facade and gable sprites.
// The roof ridge, timber frame and arcade are local to this single building.
void abbey(V root,float halfWidth,float height) {
    const float a=halfWidth,d=a*.82f,h=height*.63f;
    const Color trim=rgb(0x482c29),ochre=rgb(0xc1854d),stone=rgb(0xc29b77);
    const Color slate=rgb(0x356c7b),ridge=rgb(0x244659),gold=rgb(0xffca72);
    place(root,PI*.25f);
    box({0,h*.5f,0},{a*2,h,d*2},stone,Stone);
    for(int i:{-1,1}) {
        float x=i*a;
        face({x,h,d},{x,h,-d},{x,height,0},{x,height,0},stone,Stone);
        shaft({x,0,0},{x,h,0},.13f,.1f,trim,4,Wood);
        float roseY=h+.30f*(height-h),roseR=std::min(.31f*d,(height-h)*.287f);
        shaft({x,roseY,0},{x+i*.11f,roseY,0},roseR*1.22f,roseR*1.16f,trim,16);
        shaft({x+i*.11f,roseY,0},{x+i*.15f,roseY,0},roseR*1.16f,roseR,ochre,16);
        paintedSeal({x+i*.16f,roseY,0},{0,0,roseR},{0,-roseR,0},false);
        for(float z:{-d,0.f,d}) {
            box({x,h*.5f,z},{.4f,h,.4f},rgb(0x795c50),Stone);
            box({x,.39f,z},{.59f,.8f,.59f},ochre,Stone);
            for(float y:{.83f,h*.72f,h-.29f})
                box({x,y,z},{.52f,.14f,.52f},ochre);
            if(z!=0) {
                shaft({x,h-.27f,z},{x,h+.21f,z},.405f,.31f,ridge,8,Slate);
                shaft({x,h+.21f,z},{x,h+1.34f,z},.34f,.026f,slate,8,Slate);
                shaft({x,h+1.13f,z},{x,h+1.54f,z},.091f,0,gold,6);
            }
        }
        for(int j:{-1,1}) {
            float z=j*d*.5f;
            box({x,h*.52f,z},{.17f,h*.47f,.85f},trim,Wood);
            box({x,h*.52f,z},{.2f,h*.4f,.64f},gold,Lit);
            box({x,h*.52f,z},{.25f,h*.42f,.06f},trim);
            box({x,h*.52f,z},{.25f,.07f,.68f},trim);
        }
        // Large shingled planes with projecting courses and carved eaves.
        for(int j=0;j<5;j++) {
            float f=j/5.f,t=(j+1)/5.f;
            float y0=h+(height-h)*f,y1=h+(height-h)*t;
            float z0=i*((d+.3f)*(1-f)+.065f),z1=i*(d+.3f)*(1-t);
            float w=a+.25f;
            face({-w,y0,z0},{w,y0,z0},{w,y1,z1},{-w,y1,z1},shade(slate,.9f+j*.05f),Slate);
            box({0,y0,z0},{2*w,.066f,.087f},ridge);
        }
        for(int j:{-1,1}) shaft({j*(a+.25f),h,i*(d+.37f)},{j*(a+.25f),height,0},.12f,.12f,ochre,5,Wood);
        box({0,h-.07f,i*d},{2*a+.34f,.24f,.36f},trim,Wood);
        box({0,.16f,i*d},{2*a+.22f,.33f,.22f},ochre,Stone);
        // Project the central gable out across the two main roof planes.
        float frontZ=i*(d+.35f),peak=h+(height-h)*.69f;
        float span=a*.391f,sill=h*.673f;
        box({0,(h+sill)*.5f,i*d},{2*span,h-sill,.61f},stone,Stone);
        face({-span,h,frontZ},{span,h,frontZ},{0,peak,frontZ},{0,peak,frontZ},stone,Stone);
        box({0,sill,i*d},{2*span+.24f,.148f,.82f},trim,Wood);
        box({0,sill+.11f,i*d},{2*span+.35f,.087f,.87f},ochre);
        for(int side:{-1,1}) {
            float end=side*(span+.18f),eave=h-.063f;
            V corner{end,eave,frontZ+i*.19f},top{0,peak+.079f,frontZ+i*.19f};
            face(corner,{end,eave,0},{0,peak+.079f,0},top,slate,Slate);
            shaft(corner,top,.09f,.086f,ochre,6);
            shaft({side*span,sill,frontZ},{side*span,h,frontZ},.09f,.11f,trim,5,Wood);
            shaft({side*span,sill+.13f,frontZ},{side*(span+.53f),h-.16f,frontZ-i*.15f},.084f,.1f,trim,5,Wood);
            box({side*a*.7f,h*.732f,i*d},{a*.497f,.148f,.32f},trim,Wood);
            for(int k=0;k<4;k++) {
                float offset=side*a*(.477f+k*.13f);
                box({offset,.84f*h,i*d},{.09f,h*.26f,.28f},trim,Wood);
            }
            float u=side*a*.43f;
            spray(Plant::Ivy,{side*a*.8f,h-1.88f,i*(d+.27f)},a*.48f,1.73f,
                i>0?0:PI,0,rgb(0xb7b685),side*2.f);
            spray(Plant::Fern,{u,.07f,i*(d+.21f)},1.f,.65f,i>0?0:PI,.42f,rgb(0xd3bd8c),u);
        }
        float cy=h*.968f,r=std::min(span*.736f,(h-sill)*.69f);
        shaft({0,cy,frontZ-i*.09f},{0,cy,frontZ+i*.13f},r*1.19f,r*1.12f,trim,24);
        shaft({0,cy,frontZ+i*.13f},{0,cy,frontZ+i*.17f},r*1.12f,r,ochre,24);
        paintedSeal({0,cy,frontZ+i*.18f},{r,0,0},{0,-r,0},false);
        shaft({0,peak,frontZ},{0,peak+.53f,frontZ},.092f,0,gold,5);
        for(int j=-1;j<=1;j++) {
            float x=j*a*.635f,z=i*(d+.026f),r=a*.228f,base=h*.48f;
            Color panel=j==0?rgb(0x573225):rgb(0xffb75d);
            Finish finish=j==0?Wood:Lit;
            float bottom=j==0?.04f:.65f;
            box({x,(base+bottom)*.5f,z},{2*r,base-bottom,.13f},panel,finish);
            for(int k=0;k<8;k++) {
                float t=PI*k/8,u=PI*(k+1)/8;
                V b{x+cosf(t)*r,base+sinf(t)*r,z+i*.072f};
                V c{x+cosf(u)*r,base+sinf(u)*r,z+i*.072f};
                V center{x,base,z+i*.072f};
                face(center,b,c,center,panel,finish);
                shaft(b,c,.126f,.126f,shade(trim,1+.07f*(k%2)),5,Wood);
            }
            for(int sign:{-1,1}) {
                float cx=x+sign*r;
                box({cx,base*.5f,z},{.18f,base,.33f},trim,Wood);
                box({cx,.23f,z},{.32f,.46f,.46f},ochre,Stone);
                box({cx,base,z},{.31f,.18f,.38f},ochre);
            }
            // Continuous UVs on the rectangular panel and its arched head.
            const float front=z+i*.103f;
            auto pane=[&](float dx,float y) {
                decorate({x+dx,y,front},j?Rose:OakDoor,.5f+.5f*dx/r,(base+r-y)/(base+r-bottom));
            };
            pane(-r,base);pane(r,base);pane(r,bottom);pane(-r,bottom);
            for(int k=0;k<8;k++) {
                float t=PI*k/8,u=PI*(k+1)/8;
                pane(0,base);pane(cosf(t)*r,base+sinf(t)*r);
                pane(cosf(u)*r,base+sinf(u)*r);pane(0,base);
            }
            if(!j) {
                for(int k=0;k<3;k++)
                    box({x,.035f+k*.06f,z+i*(.36f-.145f*k)},{2*r+.47f-.14f*k,.08f,.39f},rgb(0xad9381),Rock);
                for(int sign:{-1,1}) {
                    float u=x+sign*r*1.39f;
                    box({u,base+.25f,z},{.075f,.076f,.95f},trim);
                    shaft({u,base+.25f,z+i*.42f},{u,base+.37f,z+i*.42f},.058f,.015f,gold,5);
                    // Pleats are evaluated along the leading edge of each strip.
                    auto banner=[&](float s,float v) {
                        float ripple=sinf(s*10.5f+v*1.9f+clockTime*1.7f)*v;
                        decorate({u+sign*(s-.5f)*.47f,base+.21f-v*(1.18f+.29f*(1-fabsf(2*s-1))),
                            z+i*(.211f+.08f*ripple+.064f*v)},Pennant,s,v,shade(WHITE,.84f+.135f*ripple));
                    };
                    for(int m=0;m<8;m++) {
                        float b=m/8.f,e=b+.125f;
                        banner(b,0);banner(e,0);banner(e,1);banner(b,1);
                    }
                }
            } else {
                box({x,bottom,z},{2*r+.33f,.12f,.54f},rgb(0x614034),Wood);
                box({x,bottom+.068f,z},{2*r+.38f,.065f,.58f},ochre);
            }
        }
    }
    box({0,height,0},{2*a+.65f,.22f,.28f},ochre,Wood);
    bellTower(-a*.56f,height-.1f,std::min(a*.26f,.78f));
    for(int side:{-1,1}) {
        shaft({a*side,height-.43f,0},{a*side,height+.15f,0},.245f,.214f,ridge,6);
        shaft({a*side,height+.15f,0},{a*side,height+.87f,0},.21f,0,ochre,6);
    }
}
void wallTrim(const Placement& p,bool railing) {
    float length=p.w*sqrtf(1+p.slope*p.slope);
    float h=p.h,thick=p.depth;
    place({p.x,0,p.z},-atanf(p.slope));
    Color edge=rgb(railing?0x4e5054:0xb19b7b);
    if(railing) {
        for(float y:{.15f,h-.12f}) box({0,y,0},{length+.024f,.075f,thick+.05f},edge);
        box({length*.47f,h*.5f,0},{.086f,h+.14f,thick+.08f},edge);
        return;
    }
    box({0,.18f,0},{length+.045f,.36f,thick+.115f},rgb(0x65594e),Stone);
    box({0,.4f,0},{length+.05f,.092f,thick+.15f},edge);
    if(h>3 && length>.85f && length<2 && (swatches[p.swatch].id==773 || swatches[p.swatch].id==778)) {
        for(int side:{-1,1}) {
            float z=(thick*.5f+.068f)*side;
            relief({-.32f,2.4f,z},{.32f,2.4f,z},{.32f,1.61f,z},{-.32f,1.61f,z},Lion);
            spray(Plant::Ivy,{0,h-2.19f,side*(thick*.5f+.115f)},length*1.58f,2.19f,
                side>0?0:PI,0,rgb(0xb8b777),p.key%8);
        }
    }
    box({0,h-.14f,0},{length+.05f,.22f,thick+.08f},rgb(0x775243),Stone);
    box({0,h,0},{length+.07f,.127f,thick+.18f},edge,Stone);
    if(h>2.1f) {
        box({0,h*.5f,0},{.13f,h,thick+.042f},rgb(0x715045),Wood);
        box({0,h-.48f,0},{length,.12f,thick+.065f},rgb(0x634434),Wood);
    }
}
void sandbags(const Placement& p) {
    float length=p.w*sqrtf(1+p.slope*p.slope);
    place({p.x,0,p.z},-atanf(p.slope));
    int courses=std::max(1,int(roundf(p.h/.29f)));
    float h=p.h/courses;
    for(int j=0;j<courses;j++) {
        float y=(j+.43f)*h;
        // A slice spans one long sack. Preserve the original seams instead
        // of dividing each slice into two vertical stacks of octagons.
        int count=length>1.63f?2:1;
        for(int i=0;i<count;i++) {
            float x=length*((i+.5f)/count-.5f)+.037f*sinf(3*j+p.key*.51f);
            Color hemp=rgb((j+i)%2?0xb09064:0xbca372);
            const bool woven=avenue.id && !depthPass && distance2(p.x,p.z)<sq(14);
            if(woven) hemp=rgb((j+i)%2?0xd6c7c1:0xfbe9d0);
            float dx=length*.499f/count;
            auto point=[&](int k,float vertical,float radius) {
                float a=tau*k/8+PI/8;
                float u=cosf(a),v=sinf(a);
                return V{x+dx*(1.38f*u-.4f*u*u*u)*radius,y+h*(vertical+.047f*sinf(k*3.f+j)),
                    .289f*(1.38f*v-.4f*v*v*v)*radius};
            };
            for(int k=0;k<8;++k) {
                int e=(k+1)%8;
                Color hem=shade(hemp,.86f+rand01(k+p.key)*.09f);
                if(woven) {
                    float u=(k%4)*.25f;
                    V a=point(k,.45f,.86f),b=point(e,.45f,.86f);
                    V d=point(k,0,1),c=point(e,0,1);
                    streetPanel(StreetPanel::Hemp,a,b,c,d,hem,u,u+.25f,0,.49f);
                    streetPanel(StreetPanel::Hemp,d,c,point(e,-.49f,.85f),point(k,-.49f,.85f),shade(hem,.77f),u,u+.25f,.49f,1);
                    if(j==courses-1) {
                        V peak{x,y+.52f*h,0};
                        // Project the whole lid in one plane. A different
                        // UV at the shared centre of each fan triangle makes
                        // the weave appear to spiral towards the middle.
                        auto lid=[&](V p) {
                            vert(space(p),{-27.f+.75f+.21f*(p.x-x)/dx,.75f+p.z*.69f},hemp);
                        };
                        lid(a);lid(b);lid(peak);lid(peak);
                    }
                    if(k%4==1 && distance2(p.x,p.z)<sq(7)) shaft(d,c,.007f,.007f,rgb(0x684426),4);
                    continue;
                }
                face(point(k,-.49f,.85f),point(e,-.49f,.85f),point(e,0,1),point(k,0,1),shade(hem,.77f));
                face(point(k,0,1),point(e,0,1),point(e,.45f,.85f),point(k,.45f,.85f),hem);
                V peak{x,y+.54f*h,0};
                face(point(k,.45f,.85f),point(e,.45f,.85f),peak,peak,hemp);
            }
        }
    }
}
// Hammered brass guardian on a stepped porphyry pedestal. The silhouette
// (crested sallet, fluted spaulders, shield and mantle) reads from the back.
void sentinel(float h,float w,bool reverse) {
    Color gold=rgb(0xcd9142),bright=rgb(0xf8ca70),shadow=rgb(0x754327);
    Color stone=rgb(0x32415b),cloth=rgb(0x2f455b),deep=rgb(0x2e2325);
    float r=std::min(.53f,w*.33f);
    float scale=std::min(1.31f,std::max(.83f,h*.525f));
    box({0,.092f,0},{r*2.13f,.21f,r*2.13f},stone,Stone);
    box({0,.215f,0},{r*1.986f,.053f,r*1.986f},gold);
    box({0,.29f,0},{r*1.84f,.148f,r*1.84f},stone,Slate);
    bool fine=!depthPass && distance2(space.at.x,space.at.z)<sq(12);
    space.at.y+=.353f;space.scale=scale;
    shaft({0,.64f,0},{0,1.16f,0},.176f,.282f,gold,9,Plain,.71f);
    shaft({0,.53f,0},{0,.752f,0},.274f,.172f,shadow,9,Plain,.78f);
    shaft({0,.734f,0},{0,.791f,0},.206f,.211f,bright,9,Plain,.81f);
    shaft({0,1.13f,0},{0,1.227f,0},.272f,.119f,shadow,8);
    for(int i:{-1,1}) {
        float x=.127f*i;
        shaft({x,.474f,0},{x*.78f,.671f,0},.101f,.124f,shadow,6);
        shaft({x,.059f,.013f},{x,.423f,.029f},.063f,.104f,gold,7);
        shaft({x,.386f,.016f},{x,.481f,.063f},.117f,.097f,bright,6);
        shaft({x,.106f,0},{x,.041f,.126f},.092f,.116f,shadow,7,Plain,.59f);
        shaft({i*.28f,1.081f,0},{i*.32f,.79f,.043f},.116f,.081f,shadow,6);
        shaft({i*.32f,.8f,.048f},{i*.248f,.656f,.224f},.101f,.064f,gold,7);
        shaft({i*.31f,1.001f,0},{i*.274f,1.161f,0},.168f,.117f,gold,8);
        shaft({i*.31f,.99f,0},{i*.31f,1.029f,0},.178f,.164f,bright,8);
        V top{.215f*i,1.148f,-.117f},hem{.314f*i,.174f,-.243f};
        face(top,hem,{0,.086f,-.336f},{0,1.186f,-.212f},cloth);
        shaft(top,hem,.018f,.013f,gold,4);
        shaft(hem,{0,.086f,-.336f},.014f,.012f,bright,4);
        if(fine) {
            V centre{0,.73f,-.289f};
            shaft({i*.167f,.99f,-.21f},centre,.026f,.013f,bright,4);
            shaft(centre,{i*.121f,.51f,-.304f},.016f,.004f,gold,4);
            for(int j=0;j<3;j++) {
                float y=1.075f-.084f*j;
                shaft({i*(.215f-.019f*j),y,.101f},{0,y-.097f,.187f},.019f,.021f,bright,4);
            }
        }
    }
    shaft({0,1.18f,.017f},{0,1.428f,0},.124f,.166f,gold,9);
    shaft({0,1.42f,0},{0,1.53f,-.021f},.164f,.054f,bright,9);
    shaft({0,1.32f,0},{0,1.369f,0},.163f,.169f,deep,9);
    shaft({0,1.365f,0},{0,1.393f,0},.176f,.171f,bright,9);
    shaft({0,1.502f,.019f},{0,1.637f,-.107f},.054f,.109f,shadow,6,Plain,.52f);
    shaft({0,1.622f,-.105f},{0,1.463f,-.29f},.103f,.018f,gold,6,Plain,.56f);
    if(fine) {
        shaft({0,1.45f,.116f},{0,1.243f,.16f},.029f,.012f,bright,5);
        for(int i:{-1,1}) {
            shaft({.03f*i,1.348f,.164f},{.112f*i,1.349f,.127f},.013f,.008f,rgb(0x7febe6),5,Lit);
            shaft({i*.12f,1.35f,.097f},{i*.102f,1.189f,.115f},.045f,.021f,shadow,5);
        }
        float x=reverse?-.198f:.198f;
        inlaidPanel({x-.224f,.931f,.269f},{x+.224f,.931f,.269f},
                    {x+.214f,.457f,.296f},{x-.214f,.457f,.296f},true,WHITE);
        shaft({x,.462f,.28f},{x,.29f,.285f},.211f,.018f,gold,4,Plain,.21f);
    }
}

void well(float w,float h,bool domed) {
    Color rock=rgb(0x997960),sand=rgb(0xcfa274),slate=rgb(0x35627a),wood=rgb(0x60372b);
    float r=w*.43f,ledge=h*.205f,eave=h*.56f;
    auto at=[](float a,float r,float y)->V{return {r*cosf(a),y,r*sinf(a)};};
    for(int i=0;i<12;i++) {
        float a=i*tau/12,b=(i+1)*tau/12;
        face(at(a,r,0),at(b,r,0),at(b,r,ledge),at(a,r,ledge),i%2?rock:sand,Stone);
        face(at(a,r*1.05f,ledge),at(b,r*1.05f,ledge),at(b,r*.69f,ledge),at(a,r*.69f,ledge),sand);
        face(at(a,r*.7f,ledge),at(b,r*.7f,ledge),at(b,r*.7f,0),at(a,r*.7f,0),wood);
        face(at(a,r,.07f),at(b,r,.07f),{0,.07f,0},{0,.07f,0},rgb(0x1f6063));
        if(i%2==0) {
            V from=at(a,.81f*r,ledge),to=at(a,.81f*r,eave);
            shaft(from,to,r*.1f,r*.078f,wood,6,Wood);
            shaft(from,at(a,.81f*r,ledge+.22f),r*.145f,r*.133f,rock,6);
            shaft(at(a,.81f*r,eave-.23f),to,r*.089f,r*.19f,sand,6);
        }
        float mid=eave+(h-eave)*.42f,rin=r*(domed?.88f:.49f);
        face(at(a,r*1.08f,eave),at(b,r*1.08f,eave),at(b,rin,mid),at(a,rin,mid),slate,Slate);
        face(at(a,rin,mid),at(b,rin,mid),at(b,r*.08f,h),at(a,r*.08f,h),rgb(0x33717c),Slate);
        shaft(at(a,r*1.09f,eave),at(b,r*1.09f,eave),.073f,.073f,wood,4);
        if(i%2==0) {
            shaft(at(a,r*1.09f,eave),at(a,rin,mid),.044f,.041f,sand,4);
            shaft(at(a,rin,mid),at(a,r*.08f,h),.041f,.028f,sand,4);
        }
    }
    shaft({0,h-.03f,0},{0,h+.31f,0},.128f,.03f,rgb(0xe5ad5e),6);
    shaft({0,eave+.07f,0},{0,eave-.51f,0},.036f,.033f,wood,4);
    shaft({0,eave-.75f,0},{0,eave-.51f,0},.117f,.16f,rgb(0xffc071),6,Lit);
}
void laboratory(const Placement& p,unsigned id) {
    const Color steel=rgb(0x547083),ceramic=rgb(0xd5d6bd),dark=rgb(0x233246);
    float w=p.w*.65f,h=std::min(p.h,1.9f);
    bool flip=id==4307 || id==4309 || id==4312 || (id>=4316 && id<=4318) || id>=4330;
    place({p.x,0,p.z},flip?-PI/4:PI/4);
    if(id>=4310 && id<=4312) {
        shaft({0,.04f,0},{0,.43f,0},.068f,.07f,steel,6);
        box({0,.44f,0},{.61f,.13f,.62f},dark);
        box({0,.81f,-.28f},{.59f,.72f,.12f},dark);
        for(float i:{-1.f,1.f}) box({.33f*i,.64f,0},{.066f,.06f,.52f},steel);
        return;
    }
    if(id==4345 || id==4346) {
        box({0,.34f,0},{w,.53f,.26f},steel);
        box({0,.34f,.14f},{w*.88f,.42f,.035f},rgb(0x386a80),Lit);
        box({0,.05f,.18f},{w,.067f,.52f},ceramic);
        return;
    }
    box({0,h*.37f,0},{w,h*.74f,w*.61f},steel,Plain);
    box({0,h*.07f,0},{w+.035f,h*.14f,w*.63f},dark);
    box({0,h*.76f,0},{w+.07f,.09f,w*.69f},ceramic);
    for(int i=0;i<3;i++) {
        float y=h*(.25f+i*.19f);
        box({0,y,w*.31f},{w*.88f,h*.17f,.05f},rgb(0x92a5ac));
        box({0,y+.044f,w*.34f},{w*.27f,.038f,.037f},dark);
    }
    if(id<4313 || id>=4325) {
        box({0,h*.91f,-.12f*w},{w*.85f,h*.31f,w*.36f},steel);
        box({0,h*.91f,w*.07f},{w*.73f,h*.23f,.05f},dark);
        for(int i=0;i<4;i++) box({w*(i-1.5f)*.15f,h*.91f,w*.077f+.05f},
            {.062f,.065f,.04f},rgb(i==0?0xff7942:0x4fddd2),Lit);
    }
}
