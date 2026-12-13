// Equipment and furniture are located by the source sprite's feet. The
// archive cuts long tables in half and bookcases into individual bays.
bool bookcase(unsigned id) {
    return (id>=248 && id<=253) || id==3276 || id==3277 || id==3284 || id==3285;
}
bool roomProp(unsigned id) {
    if(region==Region::Grotto)
        return (id>=3271 && id<=3272) || (id>=3274 && id<=3281) || bookcase(id);
    if(region!=Region::Hall) return false;
    switch(id) {
    case 245:case 254:case 379:case 386:case 395:case 398:case 404:case 411:
    case 424:case 425:case 450:case 458:case 459:case 467:case 468:case 469:
    case 380:case 384:case 397:case 401:case 415:case 423:case 447:case 448:case 449:return true;
    default:return bookcase(id);
    }
}
void turnCandle(float x,float y,float z,float height,float phase) {
    Color brass=rgb(0xd1903f);
    shaft({x,y,z},{x,y+.047f,z},.115f,.081f,brass,7);
    shaft({x,y+.042f,z},{x,y+height,z},.047f,.039f,rgb(0xe1bd7e),7);
    if(depthPass) return;
    float glow=.13f+.022f*sinf(clockTime*6+phase);
    shaft({x,y+height,z},{x+.018f,y+height+glow,z},.049f,0,rgb(0xffde70),5,Lit);
    shaft({x,y+height,z},{x,y+height+.068f,z},.053f,0,rgb(0xfff9cd),5,Lit);
}
void roomFurniture(const Placement& p,V root,unsigned id,unsigned seed,bool close) {
    Color oak=rgb(0x874026),walnut=rgb(0x462527),trim=rgb(0xc68042),iron=rgb(0x373547),gold=rgb(0xe0a74f);
    bool detail=close && !depthPass;
    bool reverse=id==411 || id==3275 || id==424 || id==459 || id==3276 || id==3284 || id==469;
    float angle=(reverse?-1:1)*PI*.25f;
    place(root,angle);
    if(bookcase(id)) {
        float width=id<300?p.w*1.4142f+.02f:1.17f;
        float h=id<300?2.56f:2.19f;
        box({0,h*.5f,-.183f},{width,h,.11f},walnut,Wood);
        for(float s:{-1.f,1.f}) {
            box({s*(width*.5f-.051f),h*.5f,0},{.108f,h,.54f},oak,Wood);
            box({s*(width*.5f-.052f),h*.5f,.267f},{.061f,h,.048f},trim,Wood);
        }
        for(int k=0;k<=5;k++) {
            float y=.11f+k*(h-.18f)*.2f;
            box({0,y,0},{width,.084f,.52f},oak,Wood);
            box({0,y,.264f},{width,.037f,.031f},k==0||k==5?gold:trim);
            if(k==5 || depthPass) continue;
            if(!close) {box({0,y+.17f,.02f},{width-.19f,.31f,.33f},rgb(k%2?0x783932:0x2f535a));continue;}
            const unsigned bindings[]={0x743036,0x92522a,0x395356,0x355055,0x672646,0xb8864e,0x486139};
            for(int j=0;j<8;j++) {
                unsigned book=hash(seed+8*k+j);
                float w=(width-.22f)/8,x=(j-3.5f)*w;
                float size=(.49f+.31f*rand01(book))*(h-.18f)*.2f;
                box({x,y+.04f+size*.5f,.052f},{w*.94f,size,.292f},rgb(bindings[book%7]));
                if(book%3) box({x,y+size*.81f,.201f},{w*.91f,.022f,.015f},gold);
            }
        }
        box({0,h,0},{width+.04f,.125f,.63f},trim,Wood);
        return;
    }
    if(id==245) {
        for(float x:{-.31f,.31f}) {
            for(float z:{-.53f,.53f}) shaft({x,0,z},{x,1.56f,0},.058f,.05f,oak,5,Wood);
        }
        for(int j=1;j<=6;j++) box({0,j*.235f,.53f-j*.078f},{.72f,.074f,.105f},trim,Wood);
        return;
    }
    if(id==254 || id==450) {
        shaft({0,0,0},{0,.48f,0},.19f,.29f,rgb(0x953f29),8);
        shaft({0,.396f,0},{0,.464f,0},.312f,.317f,gold,8);
        if(id==450) shaft({0,.46f,0},{0,1.43f,0},.082f,.042f,oak,6,Wood);
        clump({0,id==450?1.24f:.61f,0},.37f,id==450?.98f:.39f,.34f,rgb(0x577433),seed);
        return;
    }
    if(id==398 || id==411 || id==3274 || id==3275) {
        for(float x:{-.211f,.211f}) for(float z:{-.197f,.197f}) {
            float h=z<0?1.12f:.45f;
            box({x,h*.5f,z},{.074f,h,.077f},oak,Wood);
            if(z<0) box({x,h,z},{.087f,.083f,.087f},gold);
        }
        box({0,.443f,0},{.561f,.115f,.518f},trim,Wood);
        box({0,.515f,0},{.478f,.067f,.452f},rgb(0x712332));
        box({0,1.f,-.202f},{.511f,.148f,.085f},oak,Wood);
        for(int j=-1;j<=1;j++) box({j*.109f,.75f,-.202f},{.061f,.412f,.063f},trim,Wood);
        return;
    }
    if(id>=3279 && id<=3281) {
        jar(p.w*1.08f,std::max(.39f,p.h),id==3279?3138:3139);
        return;
    }
    if(id==395 || id==404 || id==424 || id==425) {
        float w=std::min(p.w,2.18f);
        box({0,.34f,0},{w,.57f,.764f},walnut,Wood);
        box({0,.69f,0},{w+.041f,.181f,.796f},oak,Wood);
        for(float x:{-.41f*w,.41f*w}) {
            box({x,.43f,0},{.113f,.759f,.824f},iron);
            if(detail) for(float y:{.208f,.638f}) box({x,y,.424f},{.052f,.052f,.028f},gold);
        }
        box({0,.56f,.42f},{.22f,.237f,.06f},gold);
        box({0,.556f,.452f},{.048f,.078f,.013f},iron);
        return;
    }
    if(id==380 || id==384 || id==397 || id==401 || id==415 || id==423 || id==447 || id==448 || id==449) {
        // Bound supply bales. Round the chamfered corners under the ropes.
        float width=std::min(1.46f,p.w*.71f),depth=width*.74f;
        int rows=(id==397 || id==447 || id==448)?3:2;
        for(int k=0;k<rows;k++) {
            float y=.218f+k*.412f;
            box({0,y,0},{width,.398f,depth},shade(rgb(0xb98f5e),1-.08f*k),Wood);
            box({0,y+.187f,0},{width*.91f,.085f,depth*.94f},rgb(0xc19767));
            for(float s:{-.29f,.29f}) box({s*width,y,0},{.066f,.474f,depth+.039f},walnut);
            box({0,y,0},{width+.028f,.46f,.064f},walnut);
        }
        return;
    }
    bool longTable=id==3271 || id==3272;
    float w=longTable?p.w*1.27f:std::min(2.59f,p.w*.86f);
    float depth=longTable?1.25f:1.013f;
    box({0,.783f,0},{w+.04f,.139f,depth+.04f},oak,Wood);
    box({0,.696f,0},{w,.047f,depth},gold);
    box({0,.645f,0},{w-.08f,.081f,depth-.08f},walnut,Wood);
    for(float x:{-.414f*w,.414f*w}) for(float z:{-.382f*depth,.382f*depth}) {
        shaft({x,0,z},{x,.66f,z},.082f,.112f,oak,6,Wood);
        if(detail) shaft({x,.438f,z},{x,.517f,z},.132f,.121f,trim,6);
    }
    if(!detail) return;
    box({0,.868f,0},{std::min(1.12f,w*.39f),.021f,depth*.566f},rgb(0xdec58e));
    for(int i=0;i<4;i++) box({0,.883f,(i-1.5f)*.094f},{(.18f+.03f*i)*std::min(w,2.76f),.006f,.016f},walnut);
    turnCandle(w*.32f,.857f,0,.34f,rand01(seed)*tau);
    turnCandle(w*.37f,.857f,-.18f,.24f,rand01(seed+1)*tau);
    box({-.33f*w,.91f,-.053f},{.314f,.123f,.369f},rgb(0x762d33));
    box({-.33f*w,.91f,-.053f},{.321f,.062f,.33f},rgb(0xe7c17c));
}
