bool cryptWall(unsigned id) {
    return (id>=565 && id<=578) || (id>=585 && id<=598) || (id>=1115 && id<=1121) ||
        (id>=1392 && id<=1397) || (id>=3141 && id<=3150);
}
bool cryptPier(unsigned id) {
    return (id>=579 && id<=584) || id==613 || id==614;
}
// These seven-part walls are sorted by integer sectors in MAP, sometimes
// with one group per strip. Reconstruct the common baseline only for
// contiguous source pixels, never spanning a skipped panel or a doorway.
void joinPanels() {
    std::unordered_multimap<int,Placement*> edges;
    for(auto& p:layout) if(p.shape==Shape::Cellar) {
        unsigned id=swatches[p.swatch].id;
        if((id>=565 && id<=578) || (id>=585 && id<=598))
            edges.emplace(int(roundf((p.x-p.w*.5f)*tileW)),&p);
    }
    for(auto& entry:edges) {
        auto& first=*entry.second;
        unsigned id=swatches[first.swatch].id;
        if(id!=565 && id!=572 && id!=585 && id!=592) continue;
        Placement* row[7]={&first};
        float intercept=first.z-first.x*first.slope;
        float base=intercept,top=first.h;
        int count=1;
        while(count<7) {
            auto& prev=*row[count-1];
            auto range=edges.equal_range(int(roundf((prev.x+prev.w*.5f)*tileW)));
            for(auto it=range.first;it!=range.second;++it) {
                auto& next=*it->second;
                float v=next.z-next.x*next.slope;
                if(swatches[next.swatch].id==id+count && next.slope==first.slope && fabsf(v-base)<1.1f) {
                    row[count]=&next;
                    intercept+=v;
                    top+=next.h;
                    break;
                }
            }
            if(!row[count]) break;
            ++count;
        }
        for(int i=0;i<count;i++) {
            row[i]->z=intercept/count+row[i]->x*first.slope;
            row[i]->h=top/count;
        }
    }
}
// Each modular panel meets the next along the MAP diagonal. Only the
// identified, blind strips get solid brickwork. Doorways stay in the
// original cutout pass, including the MIP clearance in the fragment shader.
void dungeonPanel(const Placement& p,unsigned id,bool near) {
    float span=p.w*sqrtf(1+p.slope*p.slope),h=p.h;
    float r=p.depth*.5f;
    Color block=rgb(0x877978),edge=rgb(0xada18a),dark=rgb(0x504549);
    place({p.x,0,p.z},-atanf(p.slope));
    box({0,h*.49f,0},{span,h*1.01f,r*2},block,Stone);
    if(!near || depthPass) return;
    box({0,.22f,0},{span+.019f,.49f,2*r+.126f},dark,Rock);
    box({0,.49f,0},{span+.019f,.094f,2*r+.165f},edge,Stone);
    box({0,h-.32f,0},{span+.02f,.113f,2*r+.094f},dark);
    box({0,h-.146f,0},{span+.023f,.209f,2*r+.19f},block,Stone);
    if(id==566 || id==570 || id==573 || id==577 || id==586 || id==590 || id==593 || id==597) {
        box({0,h*.49f,0},{.26f,h*.96f,2*r+.23f},dark,Stone);
        box({0,.44f,0},{.49f,.91f,2*r+.42f},block,Stone);
        for(float y:{.96f,h*.62f,h-.59f})
            box({0,y,0},{.41f,.125f,2*r+.36f},edge,Stone);
        for(int dir:{-1,1}) for(int side:{-1,1}) {
            float z=side*(r+.086f);
            shaft({0,h*.62f,z},{dir*span*.51f,h*.73f,z},.112f,.076f,edge,5,Stone);
        }
    }
    if(id==568 || id==575 || id==588 || id==595) {
        float half=std::min(.49f,span*.39f),top=h-.39f;
        for(int side:{-1,1}) {
            float z=side*(r+.084f);
            shaft({-half-.07f,top,z},{half+.07f,top,z},.046f,.046f,rgb(0x916039),6);
            auto curtain=[&](float u,float v) {
                float fold=sinf(u*14+clockTime*.85f+v);
                V q{(2*u-1)*half,top-v*(h*.48f+.33f*(1-fabsf(2*u-1))),
                    z+side*(.059f+fold*.043f)};
                decorate(q,Pennant,u,v,shade(WHITE,.89f+.11f*fold));
            };
            for(int j=0;j<10;j++) {
                float l=j*.1f;
                curtain(l,0);curtain(l+.1f,0);curtain(l+.1f,1);curtain(l,1);
            }
        }
    }
}
void votiveLamp(const Placement& p,bool detail) {
    Color iron=rgb(0x423241),brass=rgb(0xc78537);
    for(float sign:{-1.f,1.f}) {
        float z=sign*(p.w*.37f+.386f);
        float y=1.58f;
        box({0,y-.21f,z-sign*.459f},{.248f,.56f,.117f},iron);
        for(float d:{-.46f,.044f})
            box({0,y+d,z-sign*.453f},{.297f,.063f,.151f},brass);
        shaft({0,y-.45f,z-sign*.54f},{0,y-.168f,z},.082f,.051f,iron,6);
        shaft({0,y-.156f,z-sign*.54f},{0,y-.156f,z},.051f,.043f,brass,6);
        shaft({0,y-.21f,z},{0,y+.016f,z},.085f,.217f,iron,8);
        shaft({0,y-.038f,z},{0,y+.022f,z},.236f,.236f,brass,8);
        if(detail) for(int k=0;k<6;k++) {
            float dx=.193f*cosf(k*tau/6),dz=.193f*sinf(k*tau/6);
            shaft({dx,y,z+dz},{dx*1.13f,y+.19f,z+dz*1.13f},.036f,0,brass,4);
        }
        float flame=clockTime*6.3f+p.x+sign*z;
        float sway=.068f*sinf(flame);
        V crown{sway,y+.54f+.071f*cosf(flame),z};
        shaft({0,y+.02f,z},crown,.172f,.002f,rgb(0xff701d),7,Lit);
        for(int k=-1;k<=1;k++) {
            float x=k*.103f;
            shaft({x,y+.027f,z+sign*.052f},{x+sway*.41f,y+.317f+.074f*sinf(flame+2*k),z+sign*.073f},
                  .084f,.002f,rgb(k==0?0xfff7cb:0xffcf44),6,Lit);
        }
    }
}
void pillar(float w,float h,bool near,bool shrine) {
    float r=w*.37f;
    Color stone=rgb(shrine?0x726375:0xafa196),highlight=rgb(0xbfad87),foot=rgb(0x675d53);
    shaft({0,.12f,0},{0,h,0},r,r*.92f,stone,8,Stone);
    for(int j:{0,1}) {
        float y=j?h-.13f:.13f,d=j?-1.f:1.f;
        box({0,y,0},{w,.26f,w},foot,Rock);
        shaft({0,y+d*.11f,0},{0,y+d*.32f,0},w*.499f,r,stone,8,Stone);
        shaft({0,y+d*.32f,0},{0,y+d*.398f,0},r+.039f,r+.036f,highlight,8);
    }
    if(!near || depthPass || h<2.24f) return;
    for(int j=0;j<8;j++) {
        float a=(j+.5f)*PI/4,dx=sinf(a),dz=cosf(a);
        shaft({dx*r*.914f,.52f,dz*r*.914f},{dx*r*.87f,h-.51f,dz*r*.87f},.039f,.035f,foot,4);
    }
    if(shrine) for(int s:{-1,1}) {
        float z=s*(r+.018f),width=std::min(r*.79f,.334f);
        relief({-width,h*.67f,z},{width,h*.67f,z},{width,h*.67f-2*width,z},{-width,h*.67f-2*width,z},Lion);
    }
}
// Direction is inherited from the thin, isometric pavement overlay.
void kerb(const Placement& p,int direction) {
    place({p.x,.027f,p.z},direction*PI*.25f);
    float span=p.w*1.414f;
    int n=std::max(1,int(span/1.05f));
    float width=span/n;
    for(int j=0;j<n;j++) {
        float x=width*(j-.5f*(n-1));
        float h=.053f+.015f*rand01(p.key+j);
        box({x,.25f*h,0},{width-.012f,h,.163f},rgb(0x948a7b),Rock);
    }
}
