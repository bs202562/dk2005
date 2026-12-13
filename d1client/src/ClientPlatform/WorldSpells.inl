// The emissive pass uses depth testing, but never writes to the depth buffer.
// Only skill events from the scene can start an effect. These rings indicate
// animation timing, not server range, collision, or damage.
struct TrailPoint { V position; float time; Element element; };
std::unordered_map<unsigned,TrailPoint> missiles;
Color alpha(Color c,float opacity) {
    c.a=static_cast<unsigned char>(255*unit(opacity));
    return c;
}
V polar(float angle,float r,float y) { return {r*sinf(angle),y,r*cosf(angle)}; }
void flare(V p,float size,Color c) {
    V eye=Vector3Normalize(Vector3Subtract(camera.position,p));
    V side=Vector3Scale(Vector3Normalize(Vector3CrossProduct(camera.up,eye)),size);
    V up=Vector3CrossProduct(eye,side);
    auto edge=[&](float a) {
        return Vector3Add(p,Vector3Add(Vector3Scale(side,cosf(a)),Vector3Scale(up,sinf(a))));
    };
    auto transparent=alpha(c,0);
    for(int i=0;i<16;i++) {
        vert(p,{},c);vert(edge(i*tau/16),{},transparent);
        vert(edge((i+1)*tau/16),{},transparent);vert(p,{},c);
    }
}
void sigil(Element type,float t,float strength) {
    Color hue=elementColor(type);
    float r=.72f+.055f*sinf(t*3);
    band(0,0,.064f,r+.06f,alpha(hue,.21f*strength),.15f);
    band(0,0,.069f,r,alpha(hue,.65f*strength),.018f);
    int count=type==Frost?6:5;
    for(int i=0;i<count;++i) {
        float a=i*tau/count+t*.65f;
        band(0,0,.073f,r-.09f,alpha(hue,.76f*strength),.03f,tau/count-.28f,a+.14f);
        face(polar(a,r+.14f,.08f),polar(a+.084f,r,.08f),polar(a,r-.16f,.08f),
             polar(a-.084f,r,.08f),alpha(hue,strength),Lit);
    }
}
void eruption(Element type,float t) {
    Color hue=elementColor(type);
    sigil(type,t,1);
    if(type==Frost) {
        for(int i=0;i<6;i++) {
            float a=i*tau/6;
            float h=.52f+.26f*sinf(t*5+a)+rand01(i)*.42f;
            V tip=polar(a,.84f,h);
            for(int j=0;j<4;j++) {
                V a0=polar(a,.49f,.08f);
                auto base=[&](int k){return Vector3Add(a0,polar(k*PI/2,.145f,0));};
                face(base(j),base(j+1),tip,tip,alpha(j==0?WHITE:hue,j==1?.11f:.31f),Lit);
            }
            shaft(polar(a,.52f,.12f),tip,.035f,0,alpha(hue,.26f),4,Lit);
        }
    } else if(type==Flame || type==Blood) {
        // Flames climb and narrow. Blood coils inward towards the centre.
        for(int k=0;k<5;k++) {
            auto point=[&](float u,float spread) {
                float a=k*tau/5+t*(type==Blood?-2.f:3.f)+u*2.7f;
                float h=(type==Blood?.9f:1.36f)+.35f*sinf(k+t*6);
                float r=type==Blood?.66f*(1-u):.31f+.17f*sinf(u*4);
                return polar(a+spread*(1-u),r,.085f+u*h);
            };
            for(int j=0;j<16;j++) {
                float u=j/16.f,v=u+.0625f;
                face(point(u,-.45f),point(v,-.45f),point(v,.45f),point(u,.45f),alpha(hue,.32f*(1-u)),Lit);
                face(point(u,-.07f),point(v,-.07f),point(v,.07f),point(u,.07f),
                     alpha(type==Flame?rgb(0xffdc58):rgb(0xff5770),.71f*(1-u)),Lit);
            }
        }
    } else if(type==Radiance) {
        for(int i=0;i<8;i++) {
            float a=t*.6f+tau*i/8,h=1.2f+.52f*sinf(t*4+i);
            face(polar(a-.12f,.5f,.08f),polar(a+.12f,.5f,.08f),polar(a,.5f,h),polar(a,.5f,h),
                 alpha(hue,.32f),Lit);
            shaft(polar(a,.5f,.08f),polar(a,.5f,h),.015f,0,alpha(hue,.52f),4,Lit);
        }
    }
    for(int i=0;i<19;i++) {
        float u=fmodf(t*(type==Venom?.65f:1.12f)+rand01(i),1.f);
        V p=polar(i*2.4f+t,.18f+.51f*rand01(i+40),.1f+u*1.55f);
        if(type==Venom) {
            float r=(.03f+rand01(i)*.09f)*sinf(u*PI);
            band(p.x,p.z,p.y,r,alpha(hue,.7f),r*.22f);
            shaft(p,{p.x,p.y+2*r,p.z},r,0,alpha(hue,.18f),6,Lit);
        } else {
            shaft(p,{p.x,p.y+.15f*(1-u),p.z},.021f*(1-u),0,alpha(hue,.82f),3,Lit);
        }
    }
}
#include "WorldRadiance.inl"
void drawSpellFX() {
    BeginBlendMode(BLEND_ADDITIVE);
    rlDisableDepthMask();
    illumination();
    rlSetTexture(rlGetTextureIdDefault());
    rlBegin(RL_QUADS);
    motes();
    for(auto it=missiles.begin();it!=missiles.end();) {
        if(clockTime-it->second.time>.16f) it=missiles.erase(it);
        else ++it;
    }
    int budget=48;
    for(const auto& e:scene.spells) {
        if(distance2(e.x,e.z)>sq(19) || !visible(e.x,e.z,2)) continue;
        if(--budget<0) break;
        V p{e.x,heightAt(e.x,e.z)+std::max(0.f,e.lift),e.z};
        Color hue=elementColor(e.element);
        if(e.moving) {
            place();
            if(e.lift<=0) p.y+=.9f;
            auto it=missiles.find(e.id);
            if(e.id && it!=missiles.end() && it->second.element==e.element) {
                V delta=Vector3Subtract(p,it->second.position);
                float d=Vector3Length(delta);
                if(d>.001f && d<2) {
                    V tail=Vector3Subtract(p,Vector3Scale(delta,std::min(1.15f/d,
                        .065f/std::max(.005f,clockTime-it->second.time))));
                    shaft(p,tail,.08f,0,alpha(hue,.28f),6,Lit);
                    shaft(p,tail,.024f,0,alpha(WHITE,.39f),4,Lit);
                }
            }
            if(e.id) missiles[e.id]={p,clockTime,e.element};
            flare(p,.44f,alpha(hue,.78f));flare(p,.14f,WHITE);
        } else {
            place(p);
            eruption(e.element,clockTime);
            p.y+=.4f;
            flare(p,1.1f,alpha(hue,.32f));
        }
    }
    for(const Actor& a:scene.actors) {
        if(a.kind>=Loot || distance2(a.x,a.z)>sq(15)) continue;
        float u=unit(a.progress),pulse=sinf(u*PI);
        V root=&a==&scene.actors.front()?player:V{a.x,heightAt(a.x,a.z),a.z};
        float angle=facing.count(a.id)?facing.at(a.id):(a.direction-2)*PI/4;
        place(root,angle);
        if(a.pose==Slash && pulse>.07f) {
            Color hue=a.element==Neutral?rgb(0xffb34c):elementColor(a.element);
            auto arc=[&](float f,float r) {return polar(1.65f-3.3f*u+1.55f*f,r,1.48f-u*.75f+f*.21f);};
            for(int i=0;i<24;i++) {
                float f=i/24.f,g=f+1/24.f;
                face(arc(f,.81f+f*.37f),arc(f,1.22f),arc(g,1.22f),arc(g,.81f+g*.37f),
                     alpha(hue,pulse*(1-f)*.53f),Lit);
                face(arc(f,1.16f),arc(f,1.2f),arc(g,1.2f),arc(g,1.16f),alpha(WHITE,pulse*(1-f)),Lit);
            }
        }
        if(a.pose!=Cast && a.pose!=Drain) continue;
        Element type=a.pose==Drain?Blood:a.element;
        Color hue=elementColor(type);
        sigil(type,clockTime,.42f+.58f*pulse);
        V focusPoint=space({0,1.27f,.5f});
        flare(focusPoint,.28f+.41f*pulse,alpha(hue,.79f));
        flare(focusPoint,.14f*pulse,WHITE);
        for(int i=0;i<14;i++) {
            float t=fmodf(clockTime*1.06f+rand01(i),1.f);
            V p=polar(i*2.4f+4*t,.59f*(1-t),.12f+1.16f*t);p.z+=t*.5f;
            shaft(p,{p.x,p.y+.095f,p.z},.019f,0,alpha(hue,.64f),3,Lit);
        }
    }
    place();
    for(const auto& hit:hits) {
        float f=(clockTime-hit.start)/.34f;
        if(f>=1 || f<0) continue;
        V p=hit.at;p.y-=.79f;
        Color hue=rgb(hit.change>0?0x4bff97:0xff632f);
        flare(p,.66f,alpha(hue,.64f*(1-f)));
        for(int i=0;i<11;i++) {
            V dir=polar(i*tau/11,.68f,rand01(i)*1.32f-.36f);
            V q=Vector3Add(p,Vector3Scale(dir,f));q.y-=f*f*.44f;
            shaft(q,Vector3Add(q,Vector3Scale(dir,.25f)),.021f,0,alpha(hue,1-f),3,Lit);
        }
    }
    rlEnd();
    rlDrawRenderBatchActive();
    rlEnableDepthMask();
    EndBlendMode();
}
