// The outer pieces share the animated skeleton with the closed body meshes.
// Coats, shoulder plates and capes use their own hems, lining and piping.
namespace Tailor {
V offset(V a,float x,float y,float z) {return {a.x+x,a.y+y,a.z+z};}
void clasp(V at,float size,Color edge,Color gem) {
    shaft(offset(at,0,0,-size*.19f),at,size*1.1f,size,edge,8);
    shaft(at,offset(at,0,0,size*.48f),size*.73f,size*.41f,gem,7);
}
// Independent UV islands on the same atlases as the fitted body. A zero
// normal requests geometric shading on folds that have a sharp edge.
void panel(V a,V b,V c,V d,float u,float v,float u1,float v1,int page,Color dye) {
    if(depthPass || outlinePass) {face(a,b,c,d,dye);return;}
    float x=(page>=12?-45.f:page>=8?-42.f:page>=4?-39.f:-33.f)+.5f*(page&1)+.007f;
    float y=.5f*((page/2)&1)+.007f;
    auto point=[&](V p,float s,float t) {vert(space(p),{x+.486f*s,y+.486f*t},dye);};
    rlNormal3f(0,0,0);
    point(a,u,v);point(b,u1,v);point(c,u1,v1);point(d,u,v1);
}
void brooch(V at,float r,Color edge,Color gem,int points) {
    for(int j=0;j<points;j++) {
        float t=j*tau/points,x=sinf(t),y=cosf(t);
        float l=r*(j%2==0?1.52f:1.13f);
        V a=offset(at,(.62f*x+.24f*y)*r,(.62f*y-.24f*x)*r,0);
        V b=offset(at,(.62f*x-.24f*y)*r,(.62f*y+.24f*x)*r,0);
        V tip=offset(at,l*x,l*y,0),ridge=offset(at,r*x*.74f,r*y*.74f,r*.26f);
        face(a,tip,ridge,at,edge);face(b,at,ridge,tip,shade(edge,.62f));
    }
    clasp(at,r*.73f,edge,gem);
}
void overskirt(const VisualActor& a,const Ensemble& e,const BodyPose& p,bool fine,float cycle) {
    const Dye& w=e.coat;
    if(!w) return;
    const bool uniform=!e.leaf && !e.vamp;
    if(uniform && w.cut==0) return;
    const int n=fine?32:16,m=fine?8:4;
    const float step=tau/n;
    const float sizes[]={.48f,.26f,.52f,.74f,.66f,.79f};
    float length=uniform?(w.cut==1?.218f:e.parade?.489f:a.female?.394f:.313f):
        sizes[std::min(5,w.cut)]+(e.leaf?.032f:0);
    float flare=uniform?.047f:e.leaf?.146f:a.female?.132f:.072f;
    const bool open=w.cut!=1 || uniform;
    const float gap=uniform?.54f:e.leaf?.77f:a.female?.88f:.961f;
    auto point=[&](int j,float t) {
        float u=j*step,x=sinf(u),z=cosf(u),back=std::max(-z,0.f);
        float contour=uniform?.39f+.61f*back:e.leaf?.65f+.35f*back:
            a.female?.75f+.25f*back:.92f+.08f*back;
        if(e.leaf) contour+=.11f*cosf(6*u);
        if(open) contour-=std::max(0.f,z)*(a.female?.42f:.23f);
        if(e.vamp && back>.91f) contour-=.14f*powf(back,30);
        float fall=length*contour*t;
        float spread=flare*(.37f*t+.63f*sqrtf(t));
        float rib=(.004f+.015f*t)*cosf(u*(e.leaf?6:10));
        float wind=.019f*sinf(cycle*.31f+t*4+3*x)*t*t;
        float advance=0,reach=0;
        for(int k=0;k<2;++k) {
            const auto& leg=p.side[k];
            float influence=unit(.8f+(k?1:-1)*x*1.52f);
            V contact=fall<.428f?mix(leg.hip,leg.knee,fall/.428f):
                mix(leg.knee,leg.foot,unit((fall-.428f)/.425f));
            advance=std::max(advance,influence*unit(t*5)*std::max(0.f,contact.z*z));
            reach=std::max(reach,(fabsf(contact.x)-.12f)*fabsf(x)*t);
        }
        float fullness=unit(t*6);
        return V{x*(.187f+.022f*fullness+spread+rib+reach)+wind*.61f,
            p.hips+.023f-fall+.062f*t*a.stride*back,
            z*(.147f+.038f*fullness+spread*.8f+rib+advance)+wind-t*t*(.045f+.16f*a.stride)*back};
    };
    V grid[33][9];
    for(int j=0;j<=n;j++) for(int k=0;k<=m;k++) grid[j][k]=point(j,float(k)/m);
    auto missing=[&](int j){return open && cosf((j+.5f)*step)>gap;};
    for(int j=0;j<n;j++) {
        if(missing(j)) continue;
        const bool near=missing(j-1),far=missing(j+1);
        auto uv=[&](int s) {return .5f+asinf(sinf(s*step))/PI;};
        for(int k=0;k<m;k++) {
            float t=float(k)/m,next=float(k+1)/m;
            V l=grid[j][k],r=grid[j+1][k],b=grid[j+1][k+1],c=grid[j][k+1];
            Color dye=blend(w.cloth,w.lining,.25f+.21f*cosf(step*(j+.5f)*6));
            if(e.leaf) dye=blend(dye,rgb(0x276958),.46f);
            if(uniform) dye=blend(dye,rgb(0x171c37),.55f);
            panel(l,r,b,c,uv(j),t,uv(j+1),next,e.vamp?2:e.leaf?3:13,dye);
            if(near || far) {
                V s=near?l:r,f=near?c:b;
                V inside=mix(s,near?r:l,.38f),hem=mix(f,near?b:c,.38f);
                inside.z+=.009f;hem.z+=.009f;
                face(s,inside,hem,f,e.vamp?rgb(0x910f31):e.leaf?rgb(0xecdcb1):w.lining);
                shaft(s,f,.005f,.005f,w.edge,5);
            }
            if(k==m-1) shaft(c,b,.004f,.004f,w.edge,4);
        }
    }
}
// An upright, open collar surrounds the neck. The notches and the front
// corners lie on the chest joint and do not float forward during a swing.
void collar(const Ensemble& e,const BodyPose& p,bool fine) {
    const Dye& w=e.coat;
    auto at=[&](float x,float h,float z) {return p.chest({x,h,z});};
    bool fan=e.vamp && w && w.cut!=1;
    bool high=fan && (w.cut>=3 || e.parade);
    bool officer=w && !e.leaf && !e.vamp;
    Color edge=w?w.edge:shade(e.linen,1.46f);
    Color lining=officer?rgb(0xf1ddae):e.leaf?rgb(0xeddebb):w?rgb(0x671330):e.linen;
    float height=!w?(e.vamp?.596f:.558f):e.leaf?.587f:.608f;
    for(int i:{-1,1}) {
        V prev{},top{};
        int slices=fine?12:7;
        for(int j=0;j<=slices;j++) {
            float a=.15f+(PI-.15f)*j/slices,x=sinf(a)*i,z=cosf(a);
            V lo=at(.096f*x,.523f-.028f*std::max(0.f,z),.094f*z);
            V hi=at(.08f*x,height-.024f*std::max(0.f,z),.078f*z);
            if(j) {
                face(prev,lo,hi,top,lining);
                if(w) shaft(hi,top,.003f,.003f,edge,4);
            }
            prev=lo;top=hi;
        }
        if(!w) continue;
        if(e.leaf) {
            V a=at(.071f*i,.549f,.048f),b=at(.048f*i,.508f,.103f);
            V c=at(.018f*i,.525f,.097f),tip=at(0,.487f,.123f);
            face(a,b,tip,c,edge);shaft(a,tip,.006f,.003f,edge,4);
        }
        if(fan) {
            V base=at(.065f*i,.523f,.081f),side=at(.156f*i,.506f,.054f);
            V tip=at(i*(high?.247f:.204f),high?.709f:.628f,-.099f);
            V back=at(0,high?.656f:.606f,-.144f);
            V fold=at(i*.138f,.55f,-.115f),root=at(0,.451f,-.139f);
            face(side,tip,fold,base,w.lining);
            panel(base,side,tip,tip,0,.82f,.77f,.02f,14,w.cloth);
            face(tip,back,root,fold,shade(w.lining,.73f));
            shaft(base,tip,.007f,.004f,edge,5);
            shaft(tip,back,.004f,.006f,edge,5);
        }
        if(officer || fan) {
            V begin=at(.101f*i,.547f,.063f),v=at(.006f*i,.40f,e.hard?.178f:.157f);
            V notch=at(.119f*i,.488f,.112f),fold=at(.069f*i,.491f,.132f);
            V outer=at(.122f*i,.457f,.126f);
            Color facing=officer?blend(w.lining,rgb(0x1f2442),.62f):w.lining;
            face(begin,notch,fold,fold,facing);
            face(fold,outer,v,v,shade(facing,1.43f));
            shaft(begin,notch,.004f,.004f,edge,4);
            shaft(outer,v,.005f,.003f,edge,4);
            shaft(v,begin,.003f,.004f,edge,4);
        }
    }
    if(w && !e.neck && !e.leaf) {
        V pin=at(0,.463f,e.hard?.157f:.137f);
        if(officer) brooch(pin,.033f,blend(edge,rgb(0xe6ae45),.79f),rgb(0xab2734),12);
        else clasp(pin,.022f,edge,w.gem);
    }
}
// An asymmetric mantle drapes over just the free shoulder. The top edge is
// sewn to the moving arm. The weighted hem trails behind and to the side.
void mantle(const VisualActor& a,const Ensemble& e,const BodyPose& p,float cycle,bool fine) {
    const auto& w=e.coat;
    if(!w || e.leaf) return;
    if(e.vamp) {
        if(!e.parade && w.cut!=4) return;
        // A split velvet train with a contrasting embroidered edge. Keep
        // the cloth behind the skirt, even at the end of the long stride.
        for(int side:{-1,1}) {
            int m=fine?12:6,n=fine?10:6;
            V row[11]{};
            for(int j=0;j<=m;j++) {
                float t=float(j)/m;
                V last{},prev{};
                for(int i=0;i<=n;i++) {
                    float u=float(i)/n;
                    float rib=(.021f+.013f*t)*sinf(14*u+.36f*sinf(cycle*.31f+t*2));
                    float hem=1.182f-.184f*u*u-.124f*powf(1-u,8)-.051f*cosf(u*13);
                    float wind=sinf(cycle*.47f+t*3+u)*t*t;
                    V start=p.chest({side*u*.203f,.517f-.047f*u,-.127f+.063f*u});
                    V pos={side*(.207f*u+.19f*t*u+.044f*t*t)+.027f*wind,
                           p.hips+.519f-hem*t,
                           -.126f-.337f*t-.231f*a.stride*t+.086f*u*u+rib+.037f*wind};
                    pos=mix(start,pos,unit(t*5));
                    if(i && j) {
                        float x=side>0?.5f:0;
                        Color silk=blend(rgb(0xffb6cd),w.cloth,.27f);
                        panel(prev,row[i],pos,last,x+.5f*(i-1)/n,(j-1.f)/m,x+.5f*u,t,14,silk);
                        if(j==m) shaft(last,pos,.006f,.006f,w.edge,5);
                    }
                    if(j && (!i || i==n)) shaft(row[i],pos,.006f,.006f,w.edge,5);
                    prev=row[i];last=row[i]=pos;
                }
            }
        }
        return;
    }
    if(w.cut==0 || w.cut==2) return;
    const auto& limb=p.side[0];
    int n=fine?16:8,m=fine?8:4;
    float length=e.parade?.896f:w.cut==1?.361f:.575f;
    V last[17]{};
    for(int j=0;j<=m;j++) {
        float t=float(j)/m;
        V prev{},corner{};
        for(int i=0;i<=n;i++) {
            float u=float(i)/n,phi=u*PI;
            float rib=(.008f+.014f*t)*cosf(u*19.f+.51f*sinf(cycle*.36f+t*2));
            // Form a saddle over the deltoid, then release the red lining
            // in front of the arm. The outer panel falls behind the elbow.
            float across=sinf(phi);
            V fold=offset(limb.shoulder,.092f-.216f*across,
                          .036f+.051f*across+.006f*cosf(4*phi),.096f*cosf(phi));
            V edge={-.374f+.413f*unit((u-.47f)/.53f)+.022f*sinf(cycle*.37f+t*2),
                    p.hips+.436f-length*(.22f+.78f*sinf(PI*unit(u-.15f))),
                    -.096f-.178f*sinf(u*PI*.87f)-.186f*a.stride+rib};
            if(u<=.375f) {
                float q=u/.375f;
                edge=offset(limb.shoulder,.084f-.236f*q,-.041f-.154f*q,
                            .162f+.012f*sinf(PI*q)-.074f*q*q+rib);
            } else if(u<=.5f) {
                edge=offset(limb.shoulder,-.157f-.29f*(u-.375f),
                    -.196f-.096f*unit(8*u-3),.092f-1.91f*(u-.375f)+rib);
            }
            V pos=mix(fold,edge,t);
            pos.x-=.023f*sinf(t*PI)*across;
            pos.z+=.035f*sinf(t*PI)*cosf(phi);
            if(i && j) {
                float lo=float(i-1)/n,hi=float(j-1)/m;
                int page=u<=.5f?14:8;
                float from=page==14?lo*2:unit((lo-.5f)*2);
                float to=page==14?u*2:unit((u-.5f)*2);
                panel(corner,last[i],pos,prev,from,hi,to,t,page,page==14?WHITE:blend(w.cloth,rgb(0x161d40),.78f));
                if(j==m) shaft(pos,prev,.005f,.005f,w.edge,4);
                if(i==n/2) shaft(last[i],pos,.004f,.004f,w.edge,4);
            }
            if(j && (!i || i==n)) shaft(pos,last[i],.005f,.005f,w.edge,4);
            corner=last[i];prev=last[i]=pos;
        }
    }
}
// A pauldron follows the shoulder plane, with an independently curved lower
// lame. The arc extends from the front over the shoulder to the back.
void epaulette(const Ensemble& e,const Limb& arm,int i,bool fine) {
    const Dye& w=e.shoulder?e.shoulder:e.coat;
    if(!w || (e.vamp && w.cut==1 && !e.shoulder)) return;
    bool knight=!e.leaf && !e.vamp;
    bool shell=knight || e.hard || e.parade || e.shoulder;
    if(knight && i<0 && !e.shoulder && w.cut!=2) return;
    Color edge=blend(w.edge,rgb(e.vamp?0xb7acbb:0xe4bd70),.65f);
    Color steel=blend(w.cloth,rgb(e.vamp?0x362133:knight?0x60759b:0xe7d79e),.72f);
    V root=mix(arm.shoulder,arm.elbow,.066f);
    auto at=[&](float x,float y,float z){return offset(root,i*x,y,z);};
    float scale=e.parade?1.23f:e.shoulder?1.12f:w.cut==0?.71f:1.f;
    if(!knight) scale*=e.vamp?.78f:.68f;
    int n=fine?12:8,m=fine?6:3;
    int layers=shell?(e.parade?3:2):1;
    for(int k=layers-1;k>=0;--k) {
        V last[13]{};
        float r=(.133f-.017f*k)*scale;
        for(int j=0;j<=m;j++) {
            float t=float(j)/m;
            V prev{},corner{};
            for(int l=0;l<=n;l++) {
                float u=float(l)/n,phi=(u-.5f)*3.38f;
                float s=sinf(phi),c=cosf(phi),ridge=1-fabsf(2*t-1);
                float x=(-.105f+.055f*k+.249f*t)*scale;
                float y=r*c*(.61f+.34f*sinf(t*PI))+.021f*ridge-.034f*k-.054f*t*t;
                float z=-r*s*(.69f+.33f*sinf(t*PI));
                V pos=at(x,y-.027f*fabsf(s)*t,z);
                if(l && j) {
                    float a=float(j-1)/m,v=float(l-1)/n;
                    int page=knight?9:e.vamp?10:7;
                    panel(corner,prev,pos,last[l],a,v,t,u,page,steel);
                    if(j==m || (j==1 && k==0)) shaft(prev,pos,j==m?.006f:.003f,.004f,edge,5);
                }
                if(j>0 && (l==0 || l==n)) {
                    shaft(last[l],pos,.005f,.005f,edge,5);
                    V a=offset(last[l],0,-.022f,s*.023f),b=offset(pos,0,-.022f,s*.023f);
                    face(last[l],pos,b,a,w.lining);
                }
                corner=last[l];prev=last[l]=pos;
            }
        }
    }
    if(!knight || e.parade || e.shoulder) {
        int leaves=e.leaf?3:e.parade?3:2;
        for(int j=0;j<leaves;j++) {
            float t=j/float(leaves-1);
            V base=at(.015f,-.008f,.103f-.131f*t);
            V l=at(.054f+.03f*t,.067f+.04f*t,.142f-.147f*t);
            V r=at(.107f+.011f*t,.009f+.065f*t,.093f-.162f*t);
            V tip=at((e.vamp?.167f:.214f)-.079f*t,
                     (e.vamp?.049f:.058f)+.158f*t+.032f*e.parade,.096f-.186f*t);
            V ridge=offset(mix(base,tip,.54f),.035f*i,.022f,.016f);
            Color barb=e.leaf?blend(steel,rgb(0x3b976f),.58f):steel;
            panel(base,l,tip,ridge,0,.93f,.64f,.26f,e.leaf?7:e.vamp?10:9,barb);
            face(base,ridge,tip,r,shade(barb,.71f));
            shaft(ridge,tip,.006f,.002f,edge,5);
            shaft(l,tip,.005f,.002f,edge,4);
        }
    }
    if(fine && (e.shoulder || e.parade)) clasp(at(.013f,-.014f,.137f*scale),.021f,edge,w.gem);
}
// Tapered diagonal leather baldric. Both edges follow the changing depth
// of the torso instead of spanning a straight chord through the ribcage.
void crossBelt(const BodyPose& p,const Ensemble& e,Color edge) {
    constexpr float h[]={.528f,.467f,.394f,.327f,.23f,.145f,.038f};
    constexpr float z[]={.083f,.142f,.183f,.175f,.137f,.119f,.119f};
    V last[2];
    for(int j=0;j<7;j++) {
        float t=(.528f-h[j])/.49f,x=.137f-.287f*t;
        V row[2];
        for(int l=0;l<2;l++) {
            float side=l==0?-1.f:1.f;
            V point={x+.017f*side,h[j]-.01f*side,z[j]-(e.hard?0:.012f)-.012f*fabsf(x/.138f)};
            row[l]=mix(p.chest(point),offset(point,0,p.hips,0),unit(1-h[j]*4));
        }
        if(j) {
            panel(last[0],last[1],row[1],row[0],0,(j-1)/6.f,1,j/6.f,15,rgb(0xb58254));
            for(int k=0;k<2;k++) shaft(last[k],row[k],.0025f,.0025f,rgb(0x432419),4);
            if(j==2 || j==3) shaft(row[0],row[1],.005f,.005f,edge,6);
        }
        last[0]=row[0];last[1]=row[1];
    }
}
void waistband(const Ensemble& e,const BodyPose& p,bool fine) {
    const Dye& w=e.belt?e.belt:e.pants?e.pants:e.coat;
    bool belt=bool(e.belt),officer=e.coat && !e.vamp && !e.leaf;
    Color edge=w?blend(w.edge,rgb(0xf1c372),.51f):rgb(0x92673b);
    Color leather=belt?w.cloth:rgb(0x41292b);
    float height=p.hips+.044f,width=belt?.039f:.023f;
    float radius=e.coat?.197f:.177f;
    if(e.leaf) radius-=.011f;
    int slices=fine?24:14;
    V hi{},lo{};
    for(int j=0;j<=slices;j++) {
        float t=float(j)/slices,x=sinf(t*tau),z=cosf(t*tau);
        float slope=(belt && w.cut?-.029f:.006f)*x;
        V a={x*radius,height-width+slope,z*radius*.779f};
        V b={x*(radius-.014f),height+width+slope,z*(radius-.014f)*.779f};
        if(j) {
            if(e.leaf || e.vamp || belt) face(lo,a,b,hi,shade(leather,.67f));
            else panel(hi,b,a,lo,(j-1.f)/slices,0,t,1,15,leather);
            if(w) {
                shaft(hi,b,.003f,.003f,edge,4);
                shaft(lo,a,.004f,.004f,shade(edge,.78f),4);
            }
        }
        hi=b;lo=a;
    }
    if(e.leaf && e.coat) {
        // Taper the gold-bordered stole between the open skirt panels.
        V l{},r{};
        for(int j=0;j<=7;j++) {
            float t=j/7.f,x=.097f+.037f*t-.064f*t*t*t;
            float drop=.363f*t,reach=.176f+.021f*sinf(t*PI)+.022f*t;
            auto point=[&](int k) {
                const auto& leg=p.side[k];
                float z=mix(leg.hip,leg.knee,t*.85f).z;
                return V{(k?x:-x),height-.023f-drop,reach+std::max(0.f,z)};
            };
            V a=point(0),b=point(1);
            if(j) {
                panel(l,r,b,a,.12f,.42f+(j-1)*.08f,.88f,.42f+j*.08f,7,e.coat.cloth);
                shaft(l,a,.004f,.004f,edge);shaft(r,b,.004f,.004f,edge);
                if(j==7) {
                    V tip={0,a.y-.087f,(a.z+b.z)*.5f};
                    face(a,b,tip,tip,e.coat.lining);
                    shaft(a,tip,.005f,.003f,edge);shaft(b,tip,.005f,.003f,edge);
                    clasp(mix(mix(a,b,.5f),tip,.32f),.013f,edge,e.coat.gem);
                }
            }
            l=a;r=b;
        }
    }
    if(officer && (e.coat.cut>0 || belt)) crossBelt(p,e,edge);
    float z=radius*.779f+.003f;
    if(e.vamp || e.leaf) {
        float r=w?.025f:.012f;
        brooch({0,height,z},r,edge,w?w.gem:leather,e.leaf?10:6);
    } else {
        float b=belt?.039f:.027f,r=belt?.027f:.019f;
        box({0,height,z},{b*2.36f,r*2.39f,.012f},shade(leather,.67f));
        for(int i:{-1,1}) {
            shaft({-b,height+r*i,z+.009f},{b,height+r*i,z+.009f},.006f,.006f,edge,6);
            shaft({b*i,height-r,z+.009f},{b*i,height+r,z+.009f},.006f,.006f,edge,6);
        }
        shaft({0,height,z+.012f},{b,height,z+.012f},.004f,.004f,edge,5);
    }
    if(belt && fine && (w.cut==3 || w.cut==4)) {
        V pos={.155f,height-.058f,.102f};
        box(pos,{.073f,.093f,.048f},rgb(0x532d23));
        box(offset(pos,0,.021f,.021f),{.076f,.037f,.018f},rgb(0x804433));
        clasp(offset(pos,0,.007f,.031f),.01f,edge,w.gem);
    }
}
void dress(const VisualActor& a,const Ensemble& e,const BodyPose& p,bool fine,float cycle) {
    collar(e,p,fine);
    mantle(a,e,p,cycle,fine);
    overskirt(a,e,p,fine,cycle);
    waistband(e,p,fine);
    for(int k=0;k<2;++k) {
        epaulette(e,p.side[k],k?1:-1,fine);
        leggings(a,e,p.side[k],k?1:-1,fine);
        hands(a,e,p,k,fine);
    }
}
} // namespace Tailor
