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
// Each family should remain legible with the color removed. Ground strokes
// use a single quad rather than extruded tubes for small filigree.
void stroke(V a,V b,float width,Color hue) {
    V d=Vector3Subtract(b,a);
    V wing=Vector3Scale(Vector3Normalize({d.z,0,-d.x}),width*.5f);
    face(Vector3Add(a,wing),Vector3Subtract(a,wing),Vector3Subtract(b,wing),Vector3Add(b,wing),hue,Lit);
}
void sigil(Element type,float t,float strength) {
    Color hue=elementColor(type);
    float r=.72f+.052f*sinf(t*3);
    Color edge=alpha(hue,.71f*strength),soft=alpha(hue,.25f*strength);
    if(type==Frost) {
        for(int j=0;j<6;j++) {
            float angle=j*tau/6+.155f*t;
            stroke(polar(angle,.086f,.081f),polar(angle,r+.28f,.081f),.034f,edge);
            for(float d:{-.27f,.27f}) {
                stroke(polar(angle,.55f,.081f),polar(angle+d,.83f,.081f),.024f,edge);
                stroke(polar(angle,.32f,.081f),polar(angle+1.9f*d,.53f,.081f),.018f,soft);
            }
        }
    } else if(type==Blood) {
        // Three inward crescents, each tapering to a thorn.
        for(int k=0;k<3;k++) {
            auto arc=[&](float u,float offset) {
                float w=sinf(PI*u);
                return polar(k*tau/3-t*.71f+u*2.61f,.96f-u*.51f+w*offset,.082f);
            };
            for(int j=0;j<14;j++) {
                float u=j/14.f,v=(j+1)/14.f;
                face(arc(u,.09f),arc(v,.09f),arc(v,-.03f),arc(u,-.03f),edge,Lit);
            }
        }
    } else if(type==Venom) {
        for(int k=0;k<3;++k) {
            float a=k*tau/3+.21f*t;
            V p=polar(a,.41f,.077f);
            band(p.x,p.z,p.y,.407f,edge,.029f,tau-1.12f,a+.56f);
            V q=polar(a,.61f,.079f);
            band(q.x,q.z,q.y,.104f,soft,.078f);
        }
    } else {
        bool sun=type==Radiance;
        int count=sun?8:5;
        band(0,0,.069f,r,edge,.016f);
        for(int i=0;i<count;++i) {
            float a=i*tau/count+t*(sun?.34f:.74f);
            float ray=sun && i%2==0?.41f:.14f;
            face(polar(a,r+ray,.08f),polar(a+.098f,r,.08f),polar(a,r-.31f,.08f),
                 polar(a-.098f,r,.08f),edge,Lit);
            if(!sun) band(0,0,.073f,r-.09f,edge,.03f,tau/count-.28f,a+.14f);
        }
    }
}
// Two concentric facets and a brilliant ridge give the ice a glassy core.
void prism(V p,V tip,float radius,float turn,Color tint) {
    V mid=mix(p,tip,.68f);
    auto ring=[&](int j){return Vector3Add(mid,polar(turn+j*tau/5,radius,0));};
    for(int j=0;j<5;j++) {
        V a=ring(j),b=ring(j+1);
        face(p,a,b,p,alpha(tint,j%2?.27f:.086f),Lit);
        face(a,tip,tip,b,alpha(j==3?WHITE:tint,j==1?.53f:.28f),Lit);
        if(j==0 || j==2) {
            face(p,a,mix(a,b,.21f),p,alpha(tint,.55f),Lit);
            face(a,tip,tip,mix(a,b,.17f),alpha(WHITE,.79f),Lit);
        }
    }
}
void bloodCrest(float t) {
    float y=1.24f+.12f*sinf(3*t);
    V across{cosf(yaw),0,-sinf(yaw)};
    auto point=[&](float x,float lift){return Vector3Add(Vector3Scale(across,x),V{0,y+lift,0});};
    for(int i:{-1,1}) {
        V root=point(.069f*i,-.089f),elbow=point(.38f*i,.266f);
        V last=point(.11f*i,-.27f);
        for(int j=1;j<=5;j++) {
            float u=j*.2f;
            V tip=point(i*(.09f+.79f*u),-.25f+.82f*u*u+.155f*u*sinf(4*t-u));
            V fold=mix(last,tip,.49f);fold.y+=.091f;
            face(elbow,last,fold,elbow,alpha(rgb(0xff1139),.46f),Lit);
            face(elbow,fold,tip,elbow,alpha(rgb(0xff1830),.23f),Lit);
            face(elbow,mix(elbow,fold,.098f),tip,tip,alpha(rgb(0xff6670),.73f),Lit);
            last=tip;
        }
        face(root,elbow,last,point(i*.32f,.112f),alpha(rgb(0xff2d47),.74f),Lit);
        face(root,elbow,point(.1f*i,-.26f),root,alpha(rgb(0xff2951),.46f),Lit);
    }
    prism(point(0,-.37f),point(0,.381f),.124f,t,rgb(0xff193e));
}
void eruption(Element type,float t) {
    Color hue=elementColor(type);
    sigil(type,t,1);
    if(type==Frost) {
        prism({0,.084f,0},{0,1.89f+.13f*sinf(t*3),0},.206f,t*.73f,rgb(0x3792ff));
        for(int i=0;i<6;i++) {
            float a=i*tau/6;
            float h=.68f+.22f*sinf(t*4.7f+a)+rand01(i)*.61f;
            prism(polar(a,.32f,.073f),polar(a,.804f,h),.135f,a+1,rgb(0x51dcff));
        }
    } else if(type==Flame || type==Blood) {
        if(type==Blood) bloodCrest(t);
        // Flames climb and narrow. Blood coils inward towards the centre.
        for(int k=0;k<5;k++) {
            auto point=[&](float u,float spread) {
                float a=k*tau/5+t*(type==Blood?-2.f:3.f)+u*2.7f;
                float h=(type==Blood?1.15f:1.84f)+.32f*sinf(k+t*6);
                float r=type==Blood?.66f*(1-u):.31f+.17f*sinf(u*4);
                return polar(a+spread*(1-u),r,.085f+u*h);
            };
            for(int j=0;j<16;j++) {
                float u=j/16.f,v=u+.0625f;
                face(point(u,-.45f),point(v,-.45f),point(v,.45f),point(u,.45f),alpha(hue,(type==Blood?.21f:.37f)*(1-u)),Lit);
                face(point(u,-.07f),point(v,-.07f),point(v,.07f),point(u,.07f),
                     alpha(type==Flame?rgb(0xffdc58):rgb(0xff5770),.71f*(1-u)),Lit);
            }
        }
    } else if(type==Radiance) {
        // Luminous vanes unfurl either side of the central shaft.
        for(int sign:{-1,1}) for(int j=0;j<6;++j) {
            float a=yaw+sign*PI*.5f;
            float open=.12f*sinf(2.6f*t-.2f*j);
            V toe=polar(a,.071f,.29f+.11f*j);
            V tip=polar(a,.565f+.076f*j,.937f+.197f*j+open);
            V ridge=mix(toe,tip,.73f);ridge.y+=.077f;
            V base=mix(toe,tip,.53f);base.y-=.061f;
            face(toe,ridge,tip,base,alpha(hue,.5f),Lit);
            face(ridge,tip,tip,mix(ridge,base,.33f),alpha(WHITE,.77f),Lit);
        }
        prism({0,.07f,0},{0,2.2f,0},.077f,t,hue);
        for(int i=0;i<8;i++) {
            float a=t*.6f+tau*i/8,h=1.2f+.52f*sinf(t*4+i);
            face(polar(a-.12f,.5f,.08f),polar(a+.12f,.5f,.08f),polar(a,.5f,h),polar(a,.5f,h),
                 alpha(hue,.32f),Lit);
            shaft(polar(a,.5f,.08f),polar(a,.5f,h),.015f,0,alpha(hue,.52f),4,Lit);
        }
    }
    if(type==Venom) {
        for(int k=0;k<3;k++) {
            auto tendril=[&](float u,float delta){
                float a=k*tau/3+.52f*t+u*3.58f;
                return polar(a+delta,(.46f+.17f*cosf(t*3+u*6))*(1-u*.6f),.1f+u*1.41f);
            };
            for(int j=0;j<10;++j) {
                float u=.1f*j,v=u+.1f;
                face(tendril(u,0),tendril(v,0),tendril(v,.18f),tendril(u,.18f),alpha(hue,.42f),Lit);
                if(j%3==0) {
                    V tip=tendril(u,.61f);tip.y-=.036f;
                    face(tendril(u,0),tendril(v,.18f),tip,tip,alpha(rgb(0xb9ff26),.58f),Lit);
                }
            }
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
            flare(p,1.04f,alpha(hue,.23f));
        }
    }
    for(const auto& a:poses.list) {
        if(a.kind>=Loot || distance2(a.x,a.z)>sq(15)) continue;
        float u=unit(a.progress),pulse=sinf(u*PI);
        V root=&a==&poses.list.front()?player:V{a.x,heightAt(a.x,a.z),a.z};
        float angle=a.turn;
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
