// Open tubes along local Z. Inner faces and the end lips are drawn
// separately so the bore remains visible from either end.
void openRim(V p,float radius,float core,float length,Color shell,Color edge,int count) {
    auto pt=[&](int i,float r,float s) -> V {
        float a=tau*i/count;
        return {p.x+cosf(a)*r,p.y+sinf(a)*r,p.z+s*length*.5f};
    };
    for(int i=0;i<count;i++) {
        V a=pt(i,radius,-1),b=pt(i+1,radius,-1),c=pt(i+1,radius,1),d=pt(i,radius,1);
        V e=pt(i,core,-1),f=pt(i+1,core,-1),g=pt(i+1,core,1),h=pt(i,core,1);
        face(a,b,c,d,shade(shell,.89f+.053f*(i%4)),Iron);
        face(f,e,h,g,shade(shell,.33f));
        face(a,e,f,b,edge);
        face(d,c,g,h,edge);
    }
}

void stairwell(V root,float w,unsigned id) {
    // A flight of steps on its own, or a stone socket around the animated
    // seal if this particular MAP instance also contains a MIP entrance.
    int x=int(roundf(root.x)),z=int(roundf(root.z));
    for(int j=z-1;j<=z+1;j++) for(int i=x-1;i<=x+1;i++) if(inside(i,j)) {
        float radius=gateRadius[j*scene.width+i];
        if(radius<=0) continue;
        place({float(i),heightAt(i,j),float(j)});
        for(int k=0;k<16;k++) {
            auto point=[&](float t,float r,float y)->V {
                float a=(k+t)*tau/16;
                return {radius*r*cosf(a),y,radius*r*sinf(a)};
            };
            V a=point(.017f,1.04f,.054f),b=point(.983f,1.04f,.054f);
            V c=point(.983f,1.24f,.027f),d=point(.017f,1.24f,.027f);
            face(a,b,c,d,rgb(k%2?0x997859:0xad906e),Stone);
            face(d,c,point(.983f,1.24f,-.06f),point(.017f,1.24f,-.06f),rgb(0x615047),Stone);
        }
        return;
    }
    place(root,id==621?PI*.25f:-PI*.25f,w/3.55f);
    for(int side:{-1,1}) box({side*1.12f,.04f,0},{.19f,.104f,2.5f},rgb(0x938476),Stone);
    for(int k=0;k<8;k++) {
        float z=(k-3.5f)*.31f;
        box({0,.023f,z},{2.09f,.063f,.306f},shade(rgb(0xb6ab8a),1-k*.11f),Stone);
        box({0,.061f,z-.12f},{2.09f,.022f,.041f},rgb(0x322730));
    }
}

void wagon(bool close) {
    Color oak=rgb(0x9c572e),ash=rgb(0xd39452),iron=rgb(0x41404b),brass=rgb(0xe0a451);
    box({0,.69f,0},{2.22f,.17f,1.18f},oak,Wood);
    for(float x:{-.72f,.72f}) {
        shaft({x,.48f,-.96f},{x,.48f,.96f},.094f,.094f,iron,7);
        for(int side:{-1,1}) {
            float z=side*.776f;
            openRim({x,.48f,z},.49f,.383f,.158f,iron,ash,14);
            shaft({x,.48f,z-.13f},{x,.48f,z+.13f},.145f,.144f,oak,8,Wood);
            if(close) {
                for(int k=0;k<5;k++) {
                    float a=k*PI/5;
                    V dir{.413f*sinf(a),.413f*cosf(a),0},hub{x,.48f,z};
                    shaft(Vector3Add(hub,dir),Vector3Subtract(hub,dir),.035f,.035f,ash,4,Wood);
                }
                shaft({x,.48f,z+side*.115f},{x,.48f,z+side*.18f},.092f,.068f,brass,6);
            }
        }
    }
    for(int side:{-1,1}) {
        for(int j=0;j<3;j++) {
            float y=.822f+.173f*j;
            box({0,y,side*(.58f+j*.029f)},{2.26f,.157f,.093f},shade(oak,1+.156f*j),Wood);
            box({side*1.08f,y,0},{.098f,.157f,1.09f+j*.058f},ash,Wood);
        }
        box({0,1.274f,.65f*side},{2.35f,.073f,.147f},ash,Wood);
        for(float x:{-1.f,-.08f,1.f}) {
            box({x,1,side*.692f},{.11f,.686f,.105f},iron);
            if(close) for(float y:{.81f,1.24f})
                box({x,y,side*.752f},{.06f,.06f,.023f},brass);
        }
        shaft({1,.637f,.41f*side},{2.13f,.273f,.36f*side},.07f,.045f,ash,5,Wood);
    }
    // Cargo sits inside the sloping side planks.
    for(int j=0;j<3;j++) {
        float x=(j-1)*.57f,z=(j%2?.18f:-.18f),y=1.096f+.09f*(j%2);
        shaft({x,.74f,z},{x,y,z},.26f,.351f,rgb(0xb99c71),8);
        shaft({x,y,z},{x,y+.24f,z},.352f,.058f,rgb(0xd8b379),8);
        shaft({x,y+.2f,z},{x,y+.32f,z},.049f,.122f,oak,6,Wood);
    }
}

void animalPens(bool stack,bool close) {
    const Color wood=rgb(0xaa6836),iron=rgb(0x434151);
    auto pen=[&](float x,float y,float z) {
        box({x,y+.04f,z},{1.23f,.11f,.76f},wood,Wood);
        box({x,y+.67f,z},{1.28f,.104f,.8f},wood,Wood);
        for(int s:{-1,1}) {
            for(int k:{-1,1})
                box({x+.54f*s,y+.36f,z+.295f*k},{.091f,.65f,.093f},wood,Wood);
            if(close) {
                for(int k=-3;k<=3;k++)
                    box({x+k*.132f,y+.352f,z+s*.31f},{.034f,.57f,.035f},iron);
                for(int k=-1;k<=1;k++)
                    box({x+s*.534f,y+.352f,z+k*.139f},{.042f,.57f,.042f},iron);
                box({x,y+.38f,z+s*.343f},{.152f,.146f,.046f},rgb(0xbd7e3c));
            }
        }
    };
    if(stack) {
        pen(0,0,-.4f);pen(0,0,.4f);pen(.09f,.72f,-.06f);
    } else pen(0,0,0);
}

void hangingPots(bool close) {
    const Color beam=rgb(0x764225),rail=rgb(0xac663a),iron=rgb(0x393747),brass=rgb(0xc18746);
    for(int s:{-1,1}) {
        float x=s*1.23f;
        box({x,1.36f,0},{.161f,2.72f,.176f},beam,Wood);
        box({x,.185f,0},{.34f,.39f,.36f},iron,Stone);
        shaft({x,1.91f,0},{x-s*.61f,2.55f,0},.073f,.069f,beam,4,Wood);
        box({x,2.72f,0},{.229f,.131f,.24f},brass);
    }
    box({0,2.526f,0},{2.96f,.173f,.19f},rail,Wood);
    box({0,.82f,-.18f},{2.57f,.17f,.152f},rail,Wood);
    for(int j=0;j<4;j++) {
        float x=-.867f+.578f*j,y=j==1?1.56f:j==3?1.31f:.97f;
        bool lantern=j==1;
        shaft({x,2.57f,0},{x,y+.49f,0},.025f,.026f,iron,4);
        shaft({x,y-.05f,0},{x,y+.09f,0},.132f,.234f,iron,8);
        shaft({x,y+.09f,0},{x,y+.39f,0},.232f,.199f,lantern?rgb(0xffbf52):rgb(0x626474),8,lantern?Lit:Plain);
        shaft({x,y+.39f,0},{x,y+.51f,0},.222f,.063f,iron,8);
        if(close) {
            for(float v:{.081f,.369f}) shaft({x,y+v,0},{x,y+v+.035f,0},.242f,.24f,brass,8);
            for(int s:{-1,1}) box({x+.165f*s,y+.228f,.14f},{.029f,.32f,.031f},iron);
        }
    }
    spray(Plant::Ivy,{-.92f,1.21f,.1f},1.08f,1.36f,0,0,rgb(0xd9c387),1);
}

void pipeStack(bool large,bool close) {
    const float length=large?6.f:3.93f,r=large?.536f:.406f;
    Color metal=rgb(0x675753),rust=rgb(0xb37549),rim=rgb(0xbb9b72);
    for(int k=0;k<2;k++) for(int j=0;j<3-k;j++) {
        float x=r*(2*j+k-2),y=r*(1.04f+1.746f*k);
        openRim({x,y,0},r,r*.85f,length,metal,rim,12);
        if(close) {
            for(int sign:{-1,1}) {
                float z=sign*(length*.5f-.21f);
                openRim({x,y,z},r*1.068f,r*.995f,.24f,rust,rim,12);
                openRim({x,y,z-sign*.118f},r*1.085f,r*.998f,.052f,metal,rust,12);
                for(int k=0;k<6;k++) {
                    float a=k*tau/6;
                    box({x+r*1.055f*cosf(a),y+r*1.055f*sinf(a),z},{.062f,.061f,.069f},rim);
                }
            }
        }
    }
    for(int side:{-1,1}) {
        float z=length*.27f*side;
        box({0,.042f,z},{6.72f*r,.14f,.24f},rust,Wood);
        for(int s:{-1,1})
            shaft({s*3.12f*r,.035f,z},{s*1.57f*r,r*3.67f,z},.065f,.062f,metal,4);
        box({0,r*3.67f,z},{3.26f*r,.067f,.129f},metal);
    }
}
