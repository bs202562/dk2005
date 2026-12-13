// Visual-only hand attachments in actor space. The animation chooses the
// pose. Gear changes never change timing, range, or equipment rules.
namespace Tailor {
namespace Held {
enum Category { Straight=14,Curved=15,Bulwark=16,Relic=17,Emitter=20,Compact=21,
    Pulse=22,Beacon=23,Sceptre=35,Talon=44,Wheel=59,Focus=65 };
bool projected(int c) {return c>=Emitter && c<=Beacon;}
bool shared(int c) {return projected(c) || c==Curved || c==Relic || c==Sceptre;}
bool casting(const VisualActor& a) {return a.pose==Cast || a.pose==Drain;}
bool joined(const VisualActor& a) {
    const auto& l=a.wear[WearLeft];
    const auto& r=a.wear[WearRight];
    return shared(r.itemClass) && (!l.equipped() || (l.itemClass==r.itemClass && l.itemType==r.itemType)) &&
        a.pose!=Fall && !casting(a);
}
// A single paired gauntlet record dresses both hands. Mirrored records for
// a one-piece item must not produce either a second model or a phantom fist.
const Dye* mounted(const Ensemble& e,int k) {
    if(k) return e.main?&e.main:nullptr;
    if(!e.off) return e.main.category==Talon || e.main.category==Focus?&e.main:nullptr;
    if(e.off.category==e.main.category && e.off.type==e.main.type &&
       (shared(e.main.category) || e.main.category==Wheel)) return nullptr;
    return &e.off;
}
// Bind lengths in player_forms.py. The contact lies just inside the first
// row of knuckles, shared with the hand and ring geometry in WorldFittings.
constexpr float upperArm=.318f,forearm=.260f,palmReach=.083f;
float armWidth(const Actor& a) {
    // Matches the arm profiles, including the glove shell, in player_forms.
    constexpr float widths[]={1.05f,.835f,.958f,.791f,.812f};
    return widths[bodyIndex(a)];
}
V grasp(const Limb& limb) {
    V reach=Vector3Normalize(Vector3Subtract(limb.palm,limb.elbow));
    return Vector3Add(limb.palm,Vector3Scale(reach,palmReach));
}
V add(V a,V v,float t) {return Vector3Add(a,Vector3Scale(v,t));}
// Each hand must reach its authored contact without stretching the elbow
// or skipping an animation frame when a target passes the reach limit.
void reach(Limb& limb,V contact,int side) {
    constexpr float lower=forearm+palmReach;
    V delta=Vector3Subtract(contact,limb.shoulder);
    float d=Vector3Length(delta);
    float span=std::max(lower-upperArm+.001f,std::min(d,upperArm+lower-.002f));
    V axis=d>.0001f?Vector3Scale(delta,1/d):V{0,-1,0};
    contact=add(limb.shoulder,axis,span);
    V hint{side*.69f,-1,-.32f};
    V bend=add(hint,axis,-Vector3DotProduct(hint,axis));
    if(Vector3LengthSqr(bend)<.0001f) bend=Vector3CrossProduct(axis,{0,0,1});
    float x=(upperArm*upperArm-lower*lower+span*span)/(2*span);
    limb.elbow=add(add(limb.shoulder,axis,x),Vector3Normalize(bend),sqrtf(std::max(0.f,upperArm*upperArm-x*x)));
    limb.palm=mix(limb.elbow,contact,forearm/lower);
}
}
void poseHeld(const VisualActor& a,BodyPose& p,float strike,float pulse) {
    const int kind=a.wear[WearRight].itemClass;
    if(!Held::joined(a)) {
        if(a.pose!=Rest && a.pose!=Run) return;
        // Keep the open side of the ring clear of the elbow. A small
        // open stance also exposes both claw profiles to the chase camera.
        if(kind==Held::Wheel || kind==Held::Talon || kind==Held::Focus) {
            for(int k=kind==Held::Wheel?1:0;k<2;++k) {
                V contact=Held::grasp(p.side[k]);
                contact.x+=(k?1:-1)*(kind==Held::Wheel?.031f:.063f);
                contact.z+=kind==Held::Wheel?.104f:-.064f;
                contact.y-=kind==Held::Wheel?.017f:.077f;
                Held::reach(p.side[k],contact,k?1:-1);
            }
        }
        return;
    }
    const bool forward=Held::projected(kind),curved=kind==Held::Curved;
    const float gait=a.stride*sinf(a.gait);
    V centre{(forward?.038f:.106f)+.035f*gait,p.hips+.217f-.04f*a.stride,p.lean+.37f};
    V along{curved?.652f:.69f,.791f,.149f-.083f*gait};
    if(forward) {
        float aim=a.pose==Shoot?pulse:0;
        centre.y+=.106f+.151f*aim;
        centre.z+=.023f*aim;
        along={.85f-.62f*aim,.21f-.35f*aim,-.49f-.51f*aim};
    } else if(a.pose==Slash) {
        float wind=unit(a.progress/.22f)*(1-unit((a.progress-.22f)/.18f));
        centre.x+=.16f*wind+.136f*strike*(1-2*unit((a.progress-.38f)/.27f));
        centre.y+=.379f*wind+.195f*strike;
        centre.z+=.091f*strike-.063f*wind;
        along=mix(along,{.69f,.591f,-.341f},wind);
        along=mix(along,{.29f-.56f*unit((a.progress-.38f)/.27f),-.18f,1},strike);
    }
    // Project the shared centre into both reach spheres. This preserves the
    // separation of the two hand contacts throughout the action.
    V delta=Vector3Scale(Vector3Normalize(along),forward?.132f:.084f);
    for(int pass=0;pass<3;pass++) for(int k=0;k<2;k++) {
        V joint=Held::add(p.side[k].shoulder,delta,k?-1.f:1.f);
        V v=Vector3Subtract(centre,joint);
        float d=Vector3Length(v);
        constexpr float reach=Held::upperArm+Held::forearm+Held::palmReach-.018f;
        if(d>reach) centre=Held::add(joint,v,reach/d);
    }
    Held::reach(p.side[0],Vector3Subtract(centre,delta),-1);
    Held::reach(p.side[1],Vector3Add(centre,delta),1);
}
namespace Held {
// The same brushed metal pass as the fitted garments. V runs from the
// recessed inside of a panel to its raised, light-catching bevel.
void plate(V a,V b,V c,V d,Color color) {
    auto put=[&](V p,float h) {
        rlNormal3f(p.x,p.y,p.z);
        vert(space(p),{-.71f,h},color);
    };
    put(a,0);put(b,0);put(c,1);put(d,1);
}
// Build the model in its own coordinates. Each mounting uses the same
// orthonormal basis for the enamel, raised edges and animated jewelwork.
struct Mount {
    V at,u,v,n;
    Mount(V anchor,V along,V across={1,0,0}):at(anchor) {
        v=Vector3Normalize(along);
        if(fabsf(Vector3DotProduct(across,v))>.964f) across={0,0,1};
        n=Vector3Normalize(Vector3CrossProduct(across,v));
        u=Vector3CrossProduct(v,n);
    }
    V operator()(float x,float y,float z=0) const {
        return add(add(add(at,u,x),v,y),n,z);
    }
    V radial(float centre,float t,float r,float z) const {
        return (*this)(sinf(t)*r,centre+cosf(t)*r,z);
    }
    void gem(float x,float y,float z,float r,float h,Color metal,Color stone,int steps=6) const {
        auto pt=[&](int i,float scale,float depth) {
            float t=tau*i/steps;
            return (*this)(x+r*scale*sinf(t),y+h*scale*cosf(t),z+r*depth);
        };
        V point=(*this)(x-.12f*r,y+.16f*h,z+.78f*r),back=(*this)(x,y,z-r*.58f);
        for(int i=0;i<steps;++i) {
            V a=pt(i,1,0),b=pt(i+1,1,0),c=pt(i+1,.79f,.23f),d=pt(i,.79f,.23f);
            plate(a,b,c,d,metal);
            plate(d,c,point,point,shade(stone,.97f+.37f*cosf(tau*(i+1)/steps)));
            face(b,a,back,back,shade(metal,.68f));
        }
    }
    void leaf(V root,V bend,V tip,float width,Color base,Color edge) const {
        V axis=Vector3Normalize(Vector3CrossProduct(n,Vector3Subtract(tip,root)));
        V s=add(bend,axis,width),t=add(bend,axis,-width),peak=add(bend,n,width*.76f);
        face(root,s,peak,peak,base);
        plate(s,tip,peak,peak,shade(edge,.81f));
        plate(root,peak,t,t,shade(base,1.29f));
        plate(peak,tip,t,t,edge);
        face(root,t,tip,s,shade(base,.63f));
    }
    void circle(float y,float r,float halfWidth,float depth,int segments,Color base,Color edge,
                float sweep=tau,float start=0) const {
        for(int i=0;i<segments;i++) {
            float a=start+sweep*i/segments,b=start+sweep*(i+1)/segments;
            V l=radial(y,a,r-halfWidth,depth),r1=radial(y,b,r-halfWidth,depth);
            V m=radial(y,a,r,depth+halfWidth*.71f),p=radial(y,b,r,depth+halfWidth*.71f);
            V x=radial(y,a,r+halfWidth,depth),z=radial(y,b,r+halfWidth,depth);
            plate(l,r1,p,m,base); plate(x,z,p,m,edge);
            face(l,x,z,r1,shade(base,.74f));
        }
    }
};

// The two original families vary independently. Bend is a lateral offset in
// the silhouette, swell controls the upper outline and the point taper.
struct Line {float length,width,bend,swell;};
void court(const Mount& m,const Dye& w,bool fine) {
    static const Line straight[]={
        {.659f,.028f,0,.81f},{.739f,.036f,0,.81f},{.724f,.059f,0,.92f},
        {.783f,.051f,0,.79f},{.756f,.025f,0,.72f},{.804f,.038f,0,1.f},
        {.812f,.049f,0,.98f},{.873f,.066f,0,.94f},{.789f,.037f,0,.85f},
        {.857f,.053f,.025f,.83f},{.924f,.082f,.018f,.78f},{.883f,.059f,.041f,1.06f},
        {.647f,.061f,0,.88f}};
    static const Line bent[]={
        {.667f,.058f,.142f,1.46f},{.764f,.039f,.087f,.88f},{.728f,.064f,.097f,1.11f},
        {.694f,.084f,.061f,1.64f},{.757f,.043f,.177f,1.04f},{.781f,.031f,.096f,.79f},
        {.713f,.072f,.139f,1.39f},{.776f,.056f,.169f,1.22f},{.746f,.081f,.177f,1.36f},
        {.847f,.031f,.085f,.96f},{.783f,.094f,.123f,1.54f},{.819f,.069f,.223f,1.19f},
        {.842f,.079f,.113f,1.02f}};
    const bool curved=w.category==Curved;
    const int id=w.type>=0 && w.type<13?w.type:0;
    const Line& line=curved?bent[id]:straight[id];
    const Color pale=blend(w.edge,rgb(0xdce9fe),.77f);
    const Color steel=blend(w.cloth,rgb(0x9db9db),.54f);
    const float bottom=curved?-.277f:-.136f;
    shaft(m(0,bottom),m(0,.139f),.019f,.022f,w.lining,7);
    shaft(m(0,bottom-.029f),m(0,bottom+.019f),.034f,.046f,w.edge,7);
    if(fine) for(float t=bottom+.061f;t<.119f;t+=.055f)
        shaft(m(0,t),m(0,t+.009f),.022f,.023f,w.cloth,6);
    for(int s:{-1,1}) {
        V a=m(0,.148f),b=m(.107f*s,.159f),c=m((.149f+.012f*w.tier)*s,
            w.cut==1?.103f:w.cut==2?.198f:w.cut==3?.267f:.139f);
        shaft(a,b,.041f,.022f,w.edge,6);
        m.leaf(m(.055f*s,.145f),b,c,.029f+.006f*w.tier,w.cloth,w.edge);
        if(w.cut==2 && s<0) {
            shaft(c,m(-.124f,.012f),.015f,.011f,w.edge,5);
            shaft(m(-.124f,.012f),m(0,bottom+.021f),.011f,.017f,w.edge,5);
        }
    }
    m.gem(0,.143f,.038f,.051f,.069f,w.edge,w.gem,4);
    auto curve=[&](float t,float x,float z) {
        float f=1+(line.swell-1)*t*t;
        if(t>.792f) f*=std::max(0.f,(1-t)/.208f);
        return m(line.bend*t*t+x*line.width*f,.16f+t*line.length,z*f);
    };
    // Separate value planes on either side of the raised centreline.
    int steps=fine?10:5;
    for(int i=0;i<steps;i++) {
        float a=float(i)/steps,b=float(i+1)/steps;
        for(int s:{-1,1}) {
            V edgeA=curve(a,float(s),0),edgeB=curve(b,float(s),0);
            V tipA=curve(a,s*.77f,.009f),tipB=curve(b,s*.77f,.009f);
            plate(tipA,tipB,edgeB,edgeA,pale);
            plate(tipA,tipB,curve(b,0,.024f),curve(a,0,.024f),s>0?steel:shade(pale,.86f));
            plate(edgeA,edgeB,curve(b,0,-.018f),curve(a,0,-.018f),s>0?pale:steel);
        }
        if(fine && i<steps-2 && (w.cut>1 || w.tier>=2))
            shaft(curve(a,0,.024f),curve(b,0,.024f),.008f,.007f,i%3?w.cloth:w.gem,4);
    }
    if((curved && (id==6 || id==10)) || (!curved && id==10)) for(int i=0;i<3;i++) {
        V p=curve(.27f+i*.185f,-.89f,0);
        if(curved) {
            Mount loop= m;loop.at=add(p,m.u,-.029f);
            loop.circle(0,.036f,.007f,0,8,w.cloth,w.edge);
        } else m.leaf(p,add(p,m.u,-.047f),add(add(p,m.u,-.097f),m.v,-.084f),.021f,steel,pale);
    }
}

void shield(const Mount& m,const Dye& w,bool fine) {
    const int n=fine?20:12;
    float rx=w.cut==1?.245f:.291f,ry=w.cut==0?.29f:w.cut==1?.412f:.365f;
    auto rim=[&](int i,float k,float z) {
        float x=sinf(tau*i/n),y=cosf(tau*i/n);
        if(w.cut==1) {
            x=copysignf(sqrtf(fabsf(x)),x);y=copysignf(sqrtf(fabsf(y)),y);
        } else if(w.cut==2) {
            x*=.92f+.35f*y;
            y=y>0?std::min(.79f,y*1.26f):y*1.19f;
        } else if(w.cut==3) {
            if(i%2==0) {x*=1.14f;y*=1.12f;}
            if(y<0) {x*=1+.37f*y;y*=1.17f;}
        }
        return m(k*x*rx,k*y*ry,z);
    };
    shaft(m(0,-.127f,-.087f),m(0,.127f,-.087f),.026f,.026f,w.lining,6);
    for(int i=0;i<n;++i) {
        V a=rim(i,1,0),b=rim(i+1,1,0),c=rim(i+1,.88f,.033f),d=rim(i,.88f,.033f);
        plate(a,b,c,d,w.edge);
        face(d,c,m(0,0,.078f),m(0,0,.078f),w.type==2 && i%2?w.edge:w.cloth);
        face(b,a,m(0,0,-.089f),m(0,0,-.089f),w.lining);
        if(fine && i%2==0) shaft(rim(i,.949f,.012f),rim(i,.949f,.03f),.014f,.011f,w.lining,5);
    }
    if(w.type==0 || w.type==1 || w.type==6) {
        for(int i:{-1,1}) {
            V a=w.type==0?m(.158f*i,.172f,.062f):m(.226f*i,0,.059f);
            V b=w.type==0?m(.158f*i,-.172f,.062f):m(0,.242f*i,.061f);
            shaft(a,m(0,0,.082f),.031f,.044f,w.edge,5);
            shaft(b,m(0,0,.082f),.031f,.044f,w.edge,5);
        }
    } else if(w.type==5) {
        // Coiled spine with paired fins, fitted to the smaller kite shield.
        for(int i=0;i<12;i++) {
            auto node=[&](float t) {
                return m(.093f*sinf(t*2.39f*PI),.181f-.418f*t,.092f-.024f*fabsf(2*t-1));
            };
            V a=node(i/12.f),b=node((i+1)/12.f);
            shaft(a,b,.038f-.002f*i,.036f-.002f*i,w.edge,6);
            if(i%2) for(int s:{-1,1})
                m.leaf(a,add(a,m.u,.059f*s),add(add(a,m.u,.084f*s),m.v,.065f),.018f,w.cloth,w.edge);
        }
        m.gem(0,.187f,.097f,.052f,.059f,w.edge,w.gem);
        return;
    } else if(w.type==7) {
        // A silver equine crest, sculpted in relief over the deep blue field.
        Color enamel=rgb(0xd0e5fb);
        m.leaf(m(-.066f,-.139f,.09f),m(.012f,.049f,.103f),m(-.047f,.112f,.092f),
               .088f,w.edge,enamel);
        m.leaf(m(.031f,.11f,.101f),m(-.068f,.071f,.107f),m(-.134f,-.018f,.108f),
               .047f,enamel,w.edge);
        shaft(m(-.04f,.112f,.105f),m(-.151f,.196f,.081f),.026f,0,w.edge,5);
        for(int i=0;i<3;i++) m.leaf(m(0,.094f-i*.04f,.092f),m(.089f,.092f-i*.051f,.109f),
            m(.149f,.13f-i*.062f,.08f),.028f,enamel,w.edge);
        m.gem(-.035f,.071f,.145f,.017f,.018f,w.edge,w.gem);
        return;
    } else if(fine && sigils.id && w.type==8) {
        // The fitted oval carries the same heraldry as the upper garment.
        for(int i=0;i<n;i++) {
            auto put=[&](float x,float y) {
                vert(space(m(.161f*x,.19f*y,.086f)),{.25f+.216f*x-24.f,.25f-.219f*y},WHITE);
            };
            float a=i*tau/n,b=(i+1)*tau/n;
            put(0,0);put(cosf(a),sinf(a));put(cosf(b),sinf(b));put(0,0);
        }
        m.circle(0,.19f,.012f,.079f,n,w.cloth,w.edge);
        return;
    } else {
        int petals=w.cut==3?8:5;
        for(int j=0;j<petals;j++) {
            float t=tau*j/petals;
            m.leaf(m(0,0,.084f),m.radial(0,t+.15f,.103f,.086f),
                   m.radial(0,t,.208f,.063f),.033f,w.edge,w.cloth);
        }
    }
    m.gem(0,0,.097f,.082f,.087f,w.edge,w.gem,8);
}

void talisman(const Mount& m,const Dye& w,bool fine,float spell,Color light) {
    const bool cross=w.category==Relic;
    const int id=std::max(0,w.type);
    const float h=.541f+.035f*w.tier+.012f*(id%3);
    const float r=.092f+.012f*w.tier,low=-.526f-.054f*(id%4);
    Color stone=blend(w.gem,light,spell);
    Color silver=blend(w.edge,rgb(0xe6efff),.66f);
    shaft(m(0,low),m(0,h),.021f,.033f,w.cloth,8);
    shaft(m(0,low-.081f),m(0,low+.011f),.004f,.049f,w.edge,6);
    shaft(m(0,low+.008f),m(0,low+.05f),.048f,.024f,w.edge,6);
    shaft(m(0,-.243f),m(0,.081f),.024f,.026f,w.lining,7);
    for(float y:{-.243f,.079f,h-.14f})
        shaft(m(0,y),m(0,y+.029f),.044f,.046f,w.edge,7);
    if(fine && w.tier>0) for(int k=0;k<8;k++) {
        float a=k*tau*.225f,b=(k+1)*tau*.225f;
        shaft(m(.037f*sinf(a),.093f+.038f*k,.037f*cosf(a)),
              m(.037f*sinf(b),.131f+.038f*k,.037f*cosf(b)),.008f,.007f,w.edge,4);
    }
    if(cross) {
        // Three arms and a split finial. More ornate relics gain a
        // counter-rotating halo while the same centre follows the hand.
        float reach=.134f+(id%4)*.012f;
        for(int k=-1;k<=1;k++) {
            float t=PI*.5f*k;
            V end=m.radial(h,t,reach,0);
            shaft(m(0,h),end,.04f,.027f,silver,7);
            shaft(end,m.radial(h,t,reach+.037f,0),.052f,.038f,w.edge,7);
            if(w.cut>0) for(int s:{-1,1}) {
                V tip=m.radial(h,t+.21f*s,reach+.071f,0);
                m.leaf(m.radial(h,t,.088f,0),m.radial(h,t+.17f*s,reach,.013f),tip,.029f,w.edge,silver);
            }
        }
        if(id==10 || id==5) shaft(m(-.109f,h-.16f),m(.109f,h-.16f),.023f,.023f,w.edge,6);
        if(id==4 || id==8) for(int j=0;j<8;j++) {
            float a=tau*j/8,b=tau*(j+1)/8;
            shaft(m(.123f*sinf(a),h+.085f*cosf(a),0),m(.123f*sinf(b),h+.085f*cosf(b),0),.017f,.016f,w.edge,5);
        }
    } else {
        // Split cage, folded leaves, or a ring of suspended crystal petals.
        int petals=4+(id%3);
        for(int i=0;i<petals;i++) {
            float t=tau*i/petals;
            V root=m(0,h-.141f);
            V bend=m(r*cosf(t),h-.031f,r*sinf(t));
            float f=w.cut==0?.61f:w.cut==3?1.31f:.89f;
            V tip=m(r*f*cosf(t+.18f),h+.101f+.023f*(i%2),r*f*sinf(t+.18f));
            m.leaf(root,bend,tip,.033f,w.cloth,w.edge);
            if(fine) shaft(bend,tip,.011f,.003f,silver,4);
        }
        if(w.cut==1 || w.cut==2 || id==9) for(int s:{-1,1}) {
            m.leaf(m(0,h-.11f),m(.121f*s,h-.023f),m(.207f*s,h+.103f),.054f,w.cloth,w.edge);
            m.leaf(m(.058f*s,h-.061f),m(.149f*s,h-.079f),m(.218f*s,h-.034f),.027f,w.edge,silver);
        }
    }
    m.gem(0,h,cross?.035f:0,r*.79f,r*(cross?.92f:1.2f),w.edge,stone,cross?4:7);
    if(w.cut>=2 || spell>.01f) {
        float radius=r*(1.29f+.49f*spell);
        for(int i=0;i<3;i++) m.circle(h,radius,.014f,-.039f,6,w.cloth,stone,tau*.277f,
            tau*i/3+clockTime*.46f+spell);
    }
}

// Fantasy projection items share a luminous spine and swept coloured
// vanes. Alter their proportions and cut with the inventory silhouette.
void starfall(const Mount& m,const Dye& w,bool fine,float pulse,Color light) {
    float span=w.category==Compact?.476f:w.category==Emitter?.686f:w.category==Beacon?.94f:.795f;
    span+=w.cut*.028f;
    const float r=w.category==Emitter?.089f:w.category==Compact?.068f:.074f;
    Color glow=blend(w.gem,light,pulse);
    shaft(m(0,-.138f),m(0,.24f),.051f,.072f,w.lining,6);
    shaft(m(0,.213f),m(0,span),.056f,.031f,w.cloth,7);
    const float back=w.category==Compact?-.106f:-.223f;
    const int cuts=2+w.cut;
    int ornament=std::max(w.type,0)%4;
    for(int s:{-1,1}) {
        V tail=m(s*r*1.18f,back),joint=m(s*r,.106f),nose=m(s*r*.57f,.206f);
        m.leaf(tail,joint,nose,r*.57f,w.cloth,w.edge);
        shaft(m(.038f*s,.321f,.052f),m(.009f*s,span,.03f),.016f,.008f,glow,5);
        float width=r*(w.category==Emitter?1.54f:w.category==Compact?1.12f:1.32f);
        V petal=m(s*width,.382f+.023f*ornament);
        m.leaf(m(.023f*s,.304f),petal,m(.047f*s,span),.034f,w.cloth,w.edge);
        if(w.category==Emitter || w.category==Pulse)
            m.leaf(m(.041f*s,span),m(.061f*s,span-.123f,.03f),
                m(.128f*s,span-.171f,.021f),.03f,w.edge,glow);
        if(w.cut>=2 || w.category==Beacon) {
            V root=m(s*.053f,.361f),b=m(s*(.109f+.026f*w.tier),.234f);
            m.leaf(root,b,m(s*.17f,.107f),.032f,w.cloth,w.edge);
        }
        if(fine) for(int i=0;i<cuts;i++) {
            V p=m(s*r*(.94f-.07f*i),.129f+.063f*i,.049f);
            shaft(p,add(add(p,m.v,.033f),m.u,s*.028f),.017f,.011f,w.edge,5);
        }
    }
    m.gem(0,.149f,.082f,.057f,.089f,w.edge,glow,4);
    if(w.category==Beacon || w.cut==3) m.circle(.136f,.114f,.014f,.011f,16,w.edge,w.gem);
    Mount orbit(m(0,span-.057f),m.u,m.n);
    orbit.circle(0,r*.85f,.016f,0,10,w.cloth,w.edge);
    if(w.category==Emitter) orbit.circle(0,r*1.17f,.014f,-.096f,12,w.edge,glow);
    if(w.category==Beacon) for(int j=0;j<3;j++)
        orbit.circle(0,.068f-j*.009f,.009f,-.038f-j*.049f,10,w.edge,glow);
    if(!depthPass && !outlinePass && pulse>.55f) {
        float power=(pulse-.55f)*2.222f;
        for(int i=0;i<5;i++) {
            V p=orbit.radial(0,tau*i/5+clockTime*2,r*.62f,0);
            shaft(p,add(p,m.v,power*(.205f+.116f*(i%2))),.032f*power,0,light,4,Lit);
        }
    }
}

void wheel(const Mount& m,const Dye& w,bool fine,float spell,Color light) {
    float r=.196f+.024f*w.tier;
    float y=r+.017f;
    const bool open=w.cut==3;
    float span=open?tau*.72f:tau;
    float start=open?.37f:0.f;
    Color stone=blend(w.gem,light,spell);
    int n=fine?28:16;
    shaft(m(-.082f,.011f),m(.082f,.011f),.019f,.019f,w.lining,7);
    m.circle(y,r,w.cut==1?.049f:.027f,0,n,w.cloth,w.edge,span,start);
    if(fine) m.circle(y,r-.012f,.008f,.022f,n,w.edge,stone,span,start);
    if(w.cut==0 && w.type==0) return;
    if(open) for(float t:{start,start+span}) {
        V cap=m.radial(y,t,r,.017f);
        shaft(cap,add(cap,m.n,.024f),.042f,.03f,stone,6);
    }
    int petals=3+(std::max(0,w.type)%4);
    for(int j=0;j<petals;j++) {
        float t=start+span*j/petals;
        float tip=t+span*.79f/petals;
        V root=m.radial(y,t,r,.017f),end=m.radial(y,tip,r,.016f);
        if(w.cut==2 || open || w.type==9) {
            V bend=m.radial(y,(t+tip)*.5f,r+.061f,.029f);
            m.leaf(root,bend,end,.038f,w.edge,stone);
        } else {
            V centre=m(0,y,.012f);
            V bend=m.radial(y,t+.4f,r*.52f,.009f);
            m.leaf(centre,bend,root,.029f,w.cloth,w.edge);
        }
        if(fine) shaft(root,add(root,m.n,.027f),.028f,.019f,stone,6);
    }
    if(!open && w.cut!=2) m.gem(0,y,.023f,.061f,.061f,w.edge,stone);
    if(spell>.01f) for(int i=0;i<3;i++) {
        V p=m.radial(y,tau*i/3+clockTime*3.5f,r*.57f,.034f);
        shaft(p,add(p,m.n,.058f*spell),.024f*spell,0,light,5,Lit);
    }
}

void bracer(const Mount& m,const Dye& w,float scale,bool fine,float spell,Color light) {
    const bool claws=w.category==Talon;
    const Color stone=blend(w.gem,light,spell);
    const Color edge=blend(w.edge,rgb(claws?0xcbbfd3:0xf6cb81),.42f);
    const Color bright=blend(w.cloth,rgb(claws?0xa5b9ce:0x8fcec1),.4f);
    const float start=claws?-.165f:-.287f;
    // The mount origin is the grasp. Its dorsal normal comes from the
    // animated hand. A narrow waist at the wrist separates cuff and palm.
    auto band=[&](float from,float to,float r,float end,Color c) {
        auto at=[&](int i,float y,float width) {
            float t=tau*i/10;
            return m(width*scale*sinf(t),y,width*scale*cosf(t));
        };
        for(int i=0;i<10;i++) {
            float k=i==0 || i==9?1.18f:i>=3 && i<7?.73f:.95f;
            plate(at(i,from,r),at(i+1,from,r),at(i+1,to,end),at(i,to,end),shade(c,k));
        }
    };
    float cuff=claws?.059f:.074f;
    band(start-.013f,start,cuff-.014f,cuff,edge);
    band(start,start+.014f,cuff,cuff-.002f,edge);
    band(start+.014f,-.092f,cuff-.002f,.047f,w.cloth);
    band(-.092f,-.074f,.048f,.049f,edge);
    if(claws) {
        band(-.074f,-.017f,.048f,.054f,w.lining);
        band(-.017f,.019f,.054f,.043f,w.cloth);
        band(.019f,.027f,.043f,.031f,edge);
        for(int j=0;j<4;j++) {
            const float x=(j-1.5f)*.02f*scale;
            V cap=m(x,.033f-.19f*fabsf(x),.006f);
            shaft(m(x,.005f,.035f*scale),cap,.012f*scale,.01f*scale,bright,5);
            if(fine) shaft(cap,m(x,.024f,-.02f*scale),.01f*scale,.008f*scale,edge,5);
        }
    }
    const float length=claws?(w.cut==0?.054f:w.cut==1?.117f:.191f):
        (w.cut==0?.082f:w.cut==1?.126f:w.cut==2?.186f:.157f);
    const int count=claws?3+(std::max(0,w.type)%2):2+(w.cut%2);
    for(int i=0;i<count;i++) {
        float q=i-(count-1)*.5f;
        float f=length*(1-.095f*fabsf(q));
        if(claws) {
            V root=m(q*.025f*scale,-.033f,.039f*scale);
            V bend=m(q*.036f*scale,.026f+f*.42f,.055f*scale);
            V tip=m(q*.048f*scale,.026f+f,w.cut==2?-.025f:.036f);
            m.leaf(root,bend,tip,.017f*scale,bright,edge);
            if(fine) shaft(root,bend,.009f,.004f,edge,4);
            if(w.cut==2) shaft(bend,tip,.009f,0,shade(edge,1.15f),5);
        } else {
            V root=m(q*.026f*scale,-.092f,.044f*scale);
            V b=m(q*.06f*scale,-.169f,.079f*scale);
            V t=m(q*(w.cut==2?.156f:.102f)*scale,-.146f-f,.072f+f*.25f);
            m.leaf(root,b,t,.034f*scale,bright,edge);
            if(fine) shaft(b,t,.009f,.002f,stone,4);
            if(w.cut==1 || w.cut==3) {
                V tip=m(q*.115f*scale,-.283f,.071f*scale);
                m.leaf(root,m(q*.064f*scale,-.205f,.087f*scale),tip,.021f*scale,edge,stone);
            }
        }
    }
    m.gem(0,claws?-.077f:-.182f,(claws?.051f:.076f)*scale,
          (claws?.024f:.033f)*scale,claws?.034f:.047f,edge,stone,w.element==1?6:w.element==2?5:4);
    if(!claws && (w.cut>=2 || spell>.01f)) {
        Mount ring(m(0,-.168f),m.n,m.u);
        float r=.098f+.032f*spell;
        for(int j=0;j<3;j++) ring.circle(0,r,.007f,0,5,edge,stone,tau*.22f,
            tau*j/3+.61f*clockTime);
    }
}
} // namespace Held

void heldItems(const VisualActor& a,const Ensemble& e,const BodyPose& p,
               bool detailed,float strike,float pulse,Color light) {
    if(!e.main && !e.off) return;
    const bool both=Held::joined(a);
    float spell=Held::casting(a)?pulse:0.f;
    for(int i=0;i<2;++i) {
        const auto* gear=Held::mounted(e,i);
        if(!gear) continue;
        const auto& item=*gear;
        int s=i?1:-1;
        V point=Held::grasp(p.side[i]);
        V along{s*.309f,.82f,.336f-.14f*a.stride*sinf(a.gait)};
        if(a.pose==Slash) along=mix(along,{-.26f*s,-.19f,.95f},strike);
        if(Held::casting(a)) along={s*.475f,.797f,.304f};
        if(both && i) along=Vector3Subtract(point,Held::grasp(p.side[0]));
        if(item.category==Held::Bulwark) {
            V normal{s*.518f,0,.855f};
            Held::shield(Held::Mount(Held::add(point,normal,.083f),{0,1,0},{.855f,0,-s*.518f}),item,detailed);
        } else if(item.category==Held::Straight || item.category==Held::Curved) {
            Held::court(Held::Mount(point,along),item,detailed);
        } else if(item.category==Held::Relic || item.category==Held::Sceptre) {
            Held::talisman(Held::Mount(point,along),item,detailed,spell,light);
        } else if(Held::projected(item.category)) {
            V axis=both?Vector3Negate(along):V{.28f*s,.29f,.9f};
            Held::starfall(Held::Mount(point,axis,{0,1,0}),item,detailed,a.pose==Shoot?pulse:0.f,light);
        } else if(item.category==Held::Wheel) {
            V axis{.851f*s,.539f,.233f+.3f*strike};
            Held::wheel(Held::Mount(point,axis),item,detailed,spell,light);
        } else if(item.category==Held::Talon || item.category==Held::Focus) {
            V reach=Vector3Subtract(p.side[i].palm,p.side[i].elbow);
            const Matrix& hand=p.joint[i?HandR:HandL];
            V dorsal{s*hand.m0,s*hand.m1,s*hand.m2};
            V out=Vector3Normalize(Vector3CrossProduct(reach,dorsal));
            Held::bracer(Held::Mount(point,reach,out),item,Held::armWidth(a),detailed,spell,light);
        }
    }
}
} // namespace Tailor
