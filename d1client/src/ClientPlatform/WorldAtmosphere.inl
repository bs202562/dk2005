Color elementColor(Element type) {
    switch(type) {
        case Frost: return rgb(0x72dfff);
        case Flame: return rgb(0xff7426);
        case Venom: return rgb(0xacfd55);
        case Blood: return rgb(0xff2352);
        case Radiance: return rgb(0xffe890);
        default: return rgb(0xd4b1ff);
    }
}

void sky(int w,int h) {
    V direction=Vector3Subtract(camera.position,camera.target);
    float slope=direction.y/std::max(.01f,hypotf(direction.x,direction.z));
    int horizon=int(h*.5f-slope*h/(2*tanf(camera.fovy*DEG2RAD*.5f)));
    int base=std::max(0,horizon+h/6);
    auto blend=[](Color a,Color b,float t) {
        auto c=[&](int x,int y){return (unsigned char)roundf(x+(y-x)*t);};
        return Color{c(a.r,b.r),c(a.g,b.g),c(a.b,b.b),255};
    };
    Color mist=blend(rgb(0x1a294a),rgb(0x6b879c),daylight);
    DrawRectangleGradientV(0,0,w,h,mist,rgb(0x283545));
    if(!base) return;
    float dusk=unit(1.f-fabsf(fabsf(scene.hour-12)-6)*.45f);
    Color horizonColor=blend(rgb(0x334571),rgb(0xb5d9e3),daylight);
    if(!scene.rain) horizonColor=blend(horizonColor,rgb(0xfa996c),dusk);
    DrawRectangleGradientV(0,0,w,base,blend(rgb(0x080f2c),scene.rain?rgb(0x4e6275):rgb(0x5277a1),daylight),horizonColor);
    if(!scene.rain && !scene.snow) {
        if(daylight<.55f) for(int i=0;i<530;i++) {
            int x=int(w*(.5f+remainderf(yaw-rand01(i)*tau,tau)*.81f));
            int y=horizon-int(h*(.06f+rand01(i+531)*.46f));
            if(x>=0 && x<w && y>=0) DrawPixel(x,y,rgb(0xe6f0ff,(unsigned char)((.55f-daylight)*(200+160*rand01(i+1100)))));
        }
        bool moon=scene.hour<6 || scene.hour>=18;
        float phase=fmodf(scene.hour+6,12.f)/12;
        int x=int(w*(.5f+remainderf(yaw-.67f-phase*PI,tau)*.81f));
        int y=int(horizon-h*(.04f+.26f*sinf(phase*PI)));
        if(x>-w && x<2*w) {
            DrawCircleGradient({float(x),float(y)},h*.21f,moon?rgb(0x91c7ff,140):rgb(0xffbe81,155),rgb(0xec9782,0));
            DrawCircle(x,y,h*.035f,moon?rgb(0xd9edff):rgb(0xffe8c6));
        }
    }
    for(int layer=0;layer<3;layer++) {
        int y0=0;
        Color c=layer==0?rgb(0x918496):layer==1?rgb(0x75809a):rgb(0x6b879c);
        c=blend(mist,c,daylight);
        for(int x=-8;x<w+8;x+=8) {
            float a=yaw+.98f*x/w+layer*3.9f;
            int y=horizon+layer*22+int(h*(.048f*sinf(12*a)+.018f*sinf(47*a)+.011f*cosf(71*a)));
            if(x>=0) {
                DrawRectangle(x-8,std::max(y,y0),8,std::max(0,base-std::max(y,y0)),c);
                if(y<y0) DrawTriangle({float(x-8),float(y0)},{float(x),float(y0)},{float(x),float(y)},c);
                else DrawTriangle({float(x-8),float(y0)},{float(x-8),float(y)},{float(x),float(y)},c);
            }
            y0=y;
        }
    }
}

void particles() {
    for(auto& e:scene.spells) {
        if(distance2(e.x,e.z)>sq(19)) continue;
        place({e.x,heightAt(e.x,e.z)+std::max(0.f,e.lift),e.z});
        Color light=elementColor(e.element);
        if(e.moving) {
            float h=e.lift>0?.03f:.9f;
            shaft({0,h-.12f,0},{0,h+.12f,0},.084f,.046f,light,6,Lit);
            for(int i=0;i<6;i++) {
                float a=clockTime*12+i*1.047f;
                box({.11f*cosf(a),h+.11f*sinf(a),.05f*cosf(a*2)},{.045f,.05f,.045f},WHITE,Lit);
            }
        } else {
            for(int i=0;i<12;i++) {
                float a=clockTime+i*tau/12;
                float lift=fmodf(clockTime*1.7f+rand01(i),1.f);
                float r=.42f-.14f*lift;
                V p{r*sinf(a),lift*.68f,r*cosf(a)};
                shaft(p,{p.x,p.y+.16f,p.z},.056f*(1-lift),0,light,4,Lit);
            }
            band(0,0,.078f,.47f,light,.032f);
        }
    }
    if(!scene.rain && !scene.snow) return;
    place();
    for(int i=0;i<740;i++) {
        const float speed=scene.rain?7.6f:1.16f;
        float wind=scene.rain?-.018f:0;
        float x=ox+rand01(i)*19-9.5f+.25f*sinf(clockTime+i);
        float z=oz+rand01(i+780)*19-9.5f;
        float y=8-fmodf(clockTime*speed+rand01(i+1600)*8,8.f);
        float d=scene.rain?.009f:.024f,h=scene.rain?.084f:.038f;
        face({x-d,y,z},{x+d,y,z},{x+d+wind,y+h,z},{x-d+wind,y+h,z},
             rgb(0xc3ddf3,scene.rain?127:212),Lit);
    }
}
