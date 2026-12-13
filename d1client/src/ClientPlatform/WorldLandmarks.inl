// Two halves meet at the original cut between the facade and gable sprites.
// The roof ridge, timber frame and arcade are local to this single building.
void abbey(V root,float halfWidth,float height) {
    const float a=halfWidth,d=a*.82f,h=height*.63f;
    const Color trim=rgb(0x573126),ochre=rgb(0xbd7943),stone=rgb(0xe2be8c);
    const Color slate=rgb(0x356c7b),ridge=rgb(0x244659),gold=rgb(0xffca72);
    place(root,PI*.25f);
    box({0,h*.5f,0},{a*2,h,d*2},stone,Stone);
    for(int i:{-1,1}) {
        float x=i*a;
        face({x,h,d},{x,h,-d},{x,height,0},{x,height,0},stone,Stone);
        shaft({x,0,0},{x,height,0},.13f,.1f,trim,4,Wood);
        for(float z:{-d,0.f,d}) {
            box({x,h*.5f,z},{.31f,h,.31f},trim,Wood);
            box({x,.32f,z},{.48f,.64f,.48f},ochre,Stone);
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
            box({x,(base+bottom+r)*.5f,z+i*.109f},{.085f,base-bottom+r,.065f},trim);
            for(float y:{base*.62f,base}) box({x,y,z+i*.117f},{r*2,.08f,.066f},trim);
            if(!j) {
                box({x,.08f,z},{2*r,.17f,.55f},rgb(0xad9381),Stone);
                box({x+.19f,.84f,z+i*.137f},{.09f,.12f,.08f},gold,Lit);
            }
        }
    }
    box({0,height,0},{2*a+.65f,.22f,.28f},ochre,Wood);
    box({a*.59f,height-.64f,-.55f},{.58f,2.2f,.62f},rgb(0xa06955),Stone);
    box({a*.59f,height+.46f,-.55f},{.75f,.16f,.78f},trim);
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
    box({0,h-.14f,0},{length+.05f,.22f,thick+.08f},rgb(0x775243),Stone);
    box({0,h,0},{length+.07f,.127f,thick+.18f},edge);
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
        for(int i=0;i<2;i++) {
            float x=length*(i-.5f)*.5f;
            Color hemp=rgb((j+i)%2?0xb09064:0xbca372);
            box({x,y,0},{length*.49f,h*.94f,.51f},hemp,Plain);
            box({x,y,0},{length*.42f,h,.56f},hemp,Plain);
            box({x,y,0},{length*.48f,.025f,.57f},shade(hemp,.79f));
        }
    }
}
void sentinel(float h,float w,bool reverse) {
    Color brass=rgb(0xd09a44),bronze=rgb(0x765237);
    box({0,.1f,0},{w*.74f,.2f,w*.74f},rgb(0x575361),Stone);
    box({0,.23f,0},{w*.61f,.07f,w*.61f},brass);
    for(float i:{-1.f,1.f}) {
        shaft({i*w*.112f,.26f,0},{i*w*.093f,h*.51f,0},w*.086f,w*.11f,bronze,6);
        shaft({i*w*.16f,h*.74f,0},{i*w*.216f,h*.5f,reverse?-.08f:.08f},w*.112f,w*.07f,brass,6);
    }
    shaft({0,h*.4f,0},{0,h*.75f,0},w*.18f,w*.224f,brass,7,Plain,.67f);
    shaft({0,h*.44f,0},{0,h*.52f,0},w*.23f,w*.17f,bronze,6);
    clump({0,h*.86f,0},w*.128f,h*.135f,w*.126f,rgb(0xe6b961),31);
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
