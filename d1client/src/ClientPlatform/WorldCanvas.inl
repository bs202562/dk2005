// The two ridge directions are encoded by the original sprite number.
// Canvas spans the ridge and side poles, with a shallow sag between ropes.
void fieldTent(unsigned id,float w,float h,bool detail) {
    const bool large=id>=1203,open=id==1205;
    float half=w*(large?.232f:.251f),end=w*(large?.354f:.326f);
    float high=std::min(h,half*(large?1.43f:1.76f)),low=high*(large?.6f:.075f);
    Color cloth=rgb(large?0x9da892:0xc3c5a7),border=rgb(0x544537);
    Color line=rgb(0xc3a771),wood=rgb(0x74452c),dark=rgb(0x231e24);
    int panels=large?6:4;
    auto roof=[&](float x,float z) {
        float billow=.045f*sinf(PI*fabsf(x))+.023f*cosf(z*PI*panels);
        return V{half*x,high-(high-low)*fabsf(x)-high*billow,end*z};
    };
    shaft({0,high-.044f,-end-.124f},{0,high-.044f,end+.124f},.073f,.073f,border,8);
    if(large && detail) for(int j=-2;j<=2;j++) {
        float z=j*end/3;
        shaft({0,high-.044f,z-.043f},{0,high-.044f,z+.043f},.079f,.079f,line,8);
    }
    for(int i:{-1,1}) {
        for(int row=0;row<panels;row++) {
            float z=-1+2.f*row/panels,next=-1+2.f*(row+1)/panels;
            for(int k=0;k<4;k++) {
                float x=k*.25f;
                V a=roof(x*i,z),b=roof(x*i,next),c=roof((x+.25f)*i,next),d=roof((x+.25f)*i,z);
                streetPanel(StreetPanel::Hemp,a,b,c,d,shade(cloth,row%2?.92f:1.f),
                    (row%2)*.5f,(row%2+1)*.5f,x,x+.25f);
                if((detail && row%2==0) || !row) shaft(a,d,.019f,.019f,border,4);
                if(row==panels-1) shaft(b,c,.022f,.022f,border,4);
            }
            float edgeX=large?.938f:.884f;
            V ta=roof(edgeX*i,z),tb=roof(edgeX*i,next);
            V a=roof(float(i),z),b=roof(float(i),next);
            ta.y+=.024f;tb.y+=.024f;
            face(ta,tb,b,a,border);
            shaft(ta,tb,.017f,.017f,line,4);
            shaft(a,b,.037f,.036f,border,5);
            if(!open) {
                V c{b.x*.973f,-.068f,b.z},d{a.x*.973f,-.068f,a.z};
                streetPanel(StreetPanel::Hemp,a,b,c,d,shade(cloth,.75f));
                if(large) {
                    V p=mix(a,d,.86f),q=mix(b,c,.86f);
                    p.x+=.016f*i;q.x+=.016f*i;
                    face(p,q,c,d,border);
                    shaft(p,q,.018f,.018f,line,4);
                    if(detail && row%2==0) {
                        shaft(a,d,.045f,.051f,wood,6,Wood);
                        V u=mix(a,d,.13f),v=mix(a,d,.178f);
                        shaft(u,v,.067f,.067f,line,7);
                    }
                }
            }
            if(detail && row%2==0) {
                V stake{a.x+.26f*i,.04f,z*end*1.08f};
                shaft(stake,{stake.x,.254f,stake.z},.044f,.034f,wood,5);
                shaft(roof(.725f*i,z),{stake.x,.167f,stake.z},.016f,.014f,line,4);
            }
        }
        V peak=roof(0,float(i));
        shaft({0,-.056f,end*i},peak,.057f,.055f,wood,7,Wood);
        for(int j:{-1,1}) {
            V eave=roof(float(j),float(i));
            V lower{eave.x,-.043f,end*i};
            if(large) shaft(lower,eave,.063f,.057f,wood,6,Wood);
            if(open) continue;
            V floor{0,-.04f,end*i};
            face(peak,eave,lower,floor,dark);
            // Recess a dark doorway between the two folded flaps.
            V tip{0,peak.y,(end+.029f)*i};
            V tuck{half*.296f*j,high*.342f,(end+.095f)*i};
            V corner{half*.41f*j,-.013f,(end+.117f)*i};
            eave.z+=i*.028f;lower.z+=i*.029f;
            streetPanel(StreetPanel::Hemp,tip,eave,lower,corner,shade(cloth,.83f));
            face(tip,tuck,corner,corner,shade(border,.73f));
            shaft(tip,tuck,.032f,.042f,cloth,6);
            shaft(tuck,corner,.047f,.062f,cloth,6);
            if(detail) shaft(tuck,mix(tuck,eave,.21f),.051f,.021f,line,5);
        }
        if(detail) {
            V tip{0,high-.034f,i*(end+.097f)},stake{0,.123f,i*(end+.417f)};
            shaft(tip,stake,.017f,.014f,line,4);
            shaft({0,-.037f,stake.z}, {0,.203f,stake.z},.044f,.032f,wood,6);
        }
    }
}
