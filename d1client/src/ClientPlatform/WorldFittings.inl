// Clothing hardware follows the same bind axes as the skin. All lengths
// below are in metres except t, the fraction along the current bone.
namespace Tailor {
namespace Fittings {
using Held::add;
using Held::plate;

struct Frame {
    Matrix basis;
    float scale;
    int sign;
    Frame(V a,V b,float width,int i):basis(BodyPose::bone({},a,b,1.f)),scale(width),sign(i) {}
    V at(float t,float x,float z) const {
        return Vector3Transform({sign*x*scale,-t,z*scale},basis);
    }
    V axis() const {return Vector3Normalize({basis.m4,basis.m5,basis.m6});}
    V outward(float x,float z) const {
        return Vector3Normalize(Vector3Subtract(at(0,x,z),at(0,0,0)));
    }
    // Open, elliptical bands. The fold and its shadow are built into the
    // silhouette, without disks cutting across the joint at either end.
    void wrap(float t,float span,float width,float depth,float z,Color hide,Color rim,
              bool fine,float pitch=0) const {
        const int n=fine?12:8;
        auto node=[&](float f,float x,float front,float flare) {
            return at(t+span*f+pitch*x,x*(width+flare),z+front*(depth+flare));
        };
        V top{},edge{},lower{},base{};
        for(int j=0;j<=n;j++) {
            float angle=j*tau/n,x=sinf(angle),front=cosf(angle);
            V a=node(0,x,front,0),b=node(.2f,x,front,.002f);
            V c=node(.88f,x,front,0),d=node(1,x,front,-.002f);
            if(j) {
                if(fine) {
                    plate(top,a,b,edge,rim);
                    face(lower,c,b,edge,hide);
                    face(base,d,c,lower,shade(hide,.56f));
                } else face(base,d,a,top,hide);
            }
            top=a;edge=b;lower=c;base=d;
        }
    }
    // Fold the buckle around the front-outside quadrant of the band.
    void buckle(float t,float width,float depth,float z,float radius,Color metal,Color hide) const {
        V c=at(t,.72f*width+.003f,z+.695f*depth+.004f);
        V up=axis(),normal=outward(.72f,.695f);
        V tangent=Vector3Normalize(Vector3CrossProduct(up,normal));
        auto pt=[&](float x,float y,float h) {
            return add(add(add(c,tangent,radius*x),up,radius*y),normal,h);
        };
        face(pt(-1,-1,0),pt(1,-1,0),pt(1,1,0),pt(-1,1,0),hide);
        for(int i:{-1,1}) {
            plate(pt(-1,i,0),pt(1,i,0),pt(.74f,i*.72f,.003f),pt(-.74f,i*.72f,.003f),metal);
            plate(pt(i,-1,0),pt(i,1,0),pt(i*.74f,.72f,.003f),pt(i*.74f,-.72f,.003f),shade(metal,.87f));
        }
        plate(pt(-1,-.1f,.003f),pt(.24f,-.1f,.003f),pt(.24f,.1f,.004f),pt(-1,.1f,.004f),metal);
    }
};

// The crease runs through all three panels. Bright edge planes catch the
// light on a turn and the dark return tucks into the underlying leather.
void crest(V crown,V left,V right,V stop,V rise,Color enamel,Color edge,bool fine) {
    for(int j:{-1,1}) {
        V side=j>0?right:left;
        V t=mix(crown,rise,.17f),b=mix(stop,rise,.12f),m=mix(side,rise,.14f);
        plate(crown,side,m,t,edge);
        plate(side,stop,b,m,shade(edge,.76f));
        plate(t,m,rise,rise,j>0?enamel:shade(enamel,1.31f));
        plate(m,b,rise,rise,shade(enamel,j>0?.68f:.97f));
        if(fine) {
            plate(t,mix(t,m,.072f),mix(rise,m,.052f),rise,shade(edge,1.14f));
            plate(rise,mix(rise,m,.052f),b,b,edge);
        }
    }
}

struct Finger { V root,knuckle,bend,tip; float radius; };
struct Hand {
    const Matrix& joint;
    V origin;
    float width;
    int sign;
    bool gripping;
    Hand(const VisualActor& a,const Ensemble& e,const BodyPose& p,int k):
        joint(p.joint[k?HandR:HandL]),origin(p.side[k].palm),
        width(Held::armWidth(a)*(e.gloves?1.16f:1.f)),sign(k?1:-1),
        gripping(Held::joined(a) || a.pose==Slash || a.pose==Shoot) {
        if(const Dye* item=Held::mounted(e,k)) gripping=item->category!=Held::Focus;
        if(a.pose==Fall) gripping=false;
    }
    // Local coordinates relative to the wrist bind point at y=-.085.
    V at(float x,float length,float z) const {
        V v{sign*width*x,-length,width*z};
        return Vector3Add(origin,{joint.m0*v.x+joint.m4*v.y+joint.m8*v.z,
                                  joint.m1*v.x+joint.m5*v.y+joint.m9*v.z,
                                  joint.m2*v.x+joint.m6*v.y+joint.m10*v.z});
    }
    Finger finger(int j) const {
        const float lengths[]={.78f,.95f,1.f,.92f};
        const float z=(j-1.5f)*.021f,h=Held::palmReach-.004f*(j==0);
        const float l=lengths[j];
        V a=at(.011f,h,z);
        V b=at(gripping?.013f:.008f,h+.04f*l,1.04f*z);
        V c=at(gripping?-.018f:-.002f,h+(gripping?.049f:.064f)*l,z*1.074f);
        V d=at(gripping?-.04f:-.017f,h+(gripping?.019f:.079f)*l,z*1.04f);
        return {a,b,c,d,width*(j?.0111f:.0098f)};
    }
};

// A continuous sweep across the knuckles, with a flattened nail plane.
// Skin and leather use their respective painted material paths.
void digit(const Finger& f,V sideAxis,Color tint,bool glove,bool fine) {
    const int n=fine?6:4;
    const V centers[]={f.root,f.knuckle,f.bend,f.tip};
    const float radius[]={1.f,.94f,.82f,.63f};
    V prev[6]{};
    for(int i=0;i<4;i++) {
        if(i==1 && !fine) continue;
        V forward=Vector3Subtract(centers[i==3?3:i+1],centers[i==0?0:i-1]);
        V across=Vector3Normalize(Vector3CrossProduct(forward,sideAxis));
        V normal=Vector3Normalize(Vector3CrossProduct(across,forward));
        V last{},bottom{},first=prev[0];
        for(int j=0;j<=n;j++) {
            float t=tau*j/n,r=radius[i]*f.radius;
            V next=add(add(centers[i],across,r*cosf(t)),normal,r*sinf(t));
            V prior=j==n?first:prev[j];
            if(i && j) {
                auto put=[&](V v,float h) {
                    rlNormal3f(v.x,v.y,v.z);
                    vert(space(v),{glove?-.48f:-.3f,h},tint);
                };
                put(bottom,.36f);put(prior,.36f);put(next,1);put(last,1);
                if(i==3) {put(last,1);put(next,1);put(f.tip,1);put(f.tip,1);}
            }
            if(j) prev[j-1]=last;
            bottom=prior;last=next;
        }
    }
}

// The two ceremonial coats share the same bronze thorn edge. The men's
// cuff folds back toward the elbow, the women's opens into scalloped lace
// over the hand. Bracelets and paired talons stay clear of the loose hem.
void courtCuff(const Frame& arm,const Hand& hand,const Ensemble& e,bool female,bool fine) {
    const Dye& w=e.coat;
    Color shadow=blend(w.lining,rgb(0x201829),.52f);
    Color edge=blend(w.edge,rgb(0xd2b5a6),.68f);
    bool talon=e.main.category==Held::Talon || e.off.category==Held::Talon;
    const int n=fine?16:10;
    V prevA{},prevB{},prevC{};
    for(int j=0;j<=n;j++) {
        float theta=j*tau/n;
        float x=cosf(theta),z=sinf(theta);
        float peak=std::max(0.f,x);
        float t=.658f-(female?.184f:.302f)*peak;
        float r=.057f+.016f*peak;
        V a=arm.at(t,x*r,z*r),b=arm.at(t+.024f,x*(r+.001f),z*(r+.001f));
        V c=arm.at(talon?.724f:.886f,x*.048f,z*.048f);
        if(j) {
            plate(prevA,a,b,prevB,edge);
            face(prevC,c,b,prevB,shade(shadow,j%2?1.27f:.91f));
        }
        prevA=a;prevB=b;prevC=c;
    }
    if(fine) for(int j=0;j<3;j++) {
        float t=.475f+.101f*j,r=.067f-.007f*j;
        V button=arm.at(t,r,.014f);
        shaft(button,add(button,arm.outward(1,.21f),.006f),.008f,.006f,edge,5);
    }
    if(!female || talon) return;
    const int pleats=fine?12:8;
    auto lace=[&](float index,float fall,float r) {
        float a=index*tau/pleats;
        return hand.at(cosf(a)*r,fall,sinf(a)*r);
    };
    for(int j=0;j<pleats;++j) {
        V a=lace(float(j),-.034f,.047f),b=lace(j+1.f,-.034f,.047f);
        V c=lace(j+1.f,.046f,.066f),d=lace(float(j),.046f,.066f);
        V tip=lace(j+.5f,.063f+.011f*(j%2),.074f);
        face(a,b,c,d,shade(shadow,j%2?.76f:1.11f));
        if(fine) {
            V center=mix(mix(a,b,.5f),tip,.72f);
            V inner=mix(tip,center,.23f);
            plate(d,tip,inner,inner,shade(edge,.62f));
            plate(tip,c,inner,inner,shade(edge,.73f));
            face(d,c,inner,inner,shadow);
        } else face(d,c,tip,tip,shadow);
    }
}

void sleeve(const Frame& arm,const Ensemble& e,bool fine) {
    const Dye& w=e.gloves?e.gloves:e.coat;
    const bool armor=e.gloves?w.cut>=2:e.hard || e.parade || e.leaf;
    const Color edge=blend(w.edge,rgb(e.vamp?0xc9c2d4:0xfac36d),.41f);
    const Color leather=blend(w.lining,rgb(e.vamp?0x321f32:e.leaf?0x233738:0x442623),.51f);
    const Color plateColor=blend(w.cloth,rgb(e.vamp?0x888194:e.leaf?0x699383:0x9eb6dc),.47f);
    const float radius=e.gloves?.048f:.043f;
    arm.wrap(.816f,.112f,radius,radius+.001f,0,leather,edge,fine);
    if(!armor) {
        if(e.gloves && w.cut==1) {
            arm.wrap(.184f,.17f,.071f,.07f,0,leather,edge,fine,.03f);
            if(fine) arm.buckle(.29f,.071f,.07f,0,.016f,edge,leather);
        } else if(fine) arm.buckle(.871f,radius,radius+.001f,0,.011f,edge,leather);
        return;
    }
    const bool high=e.parade || (e.gloves && w.cut==3);
    arm.wrap(.18f,.092f,.071f,.07f,0,leather,edge,fine);
    V tip=arm.at(high?-.068f:.052f,high?.092f:.071f,.035f);
    V left=arm.at(.28f,.067f,-.047f),right=arm.at(.28f,-.008f,.078f);
    V raised=arm.at(.317f,.068f,.064f);
    V end=arm.at(.935f,.034f,.041f);
    crest(tip,left,right,end,raised,plateColor,edge,fine);
    if(fine || high) {
        Held::Mount m(raised,arm.axis(),Vector3CrossProduct(arm.axis(),arm.outward(.72f,.69f)));
        m.gem(0,0,0,.014f,.022f,edge,w.gem,4);
        for(int j=0;j<(high?3:2);j++) {
            float t=.36f+.147f*j;
            V root=arm.at(t+.217f,.051f-.005f*j,.051f-.004f*j);
            V fold=arm.at(t,.077f-.005f*j,.01f);
            V wing=arm.at(t-(e.leaf?.087f:.024f),.08f-.005f*j,-.043f);
            m.leaf(root,fold,wing,.013f,e.leaf?leather:plateColor,edge);
        }
    }
}

void trousers(const Frame& thigh,const Frame& calf,const Ensemble& e,bool fine) {
    const Dye& w=e.pants?e.pants:e.coat;
    const bool steel=!e.vamp && w.cut>=2 && w.cut<=4;
    const bool ornate=steel && (w.cut==3 || w.cut==4);
    const Color edge=blend(w.edge,rgb(e.vamp?0xe3d6ca:ornate?0xffcf78:0xd3a564),.52f);
    const Color hide=blend(w.lining,rgb(e.vamp?0x332538:0x593126),.59f);
    const Color metal=blend(w.cloth,rgb(e.vamp?0x7b758b:0x95abc8),.54f);
    if(!e.vamp) {
        const bool cross=w.cut==1;
        // Keep the inner seam inside its own leg. Only the outer strap
        // carries the tool pouch, and it moves with the thigh on a stride.
        thigh.wrap(.528f,.079f,.095f,.103f,.011f,hide,edge,fine,cross?.038f:0);
        if(fine) thigh.buckle(cross?.595f:.568f,.095f,.103f,.011f,.02f,edge,hide);
        if(cross || ornate)
            thigh.wrap(.691f,.048f,.087f,.095f,.012f,hide,edge,fine,-.024f);
        if(w.cut==5)
            thigh.wrap(.742f,.104f,.081f,.091f,.011f,w.lining,edge,fine,.019f);
        if(w.cut==4) {
            // Two overlapping flutes on the heavy tasset. The pointed
            // ends remain above the kneecap throughout a deep stride.
            for(int j=0;j<2;j++) {
                float t=.346f+.128f*j,r=.119f-.009f*j;
                V t0=thigh.at(t,r,.026f),t1=thigh.at(t+.105f,r,-.058f);
                V t2=thigh.at(t+.089f,.07f,.109f),t3=thigh.at(t+.279f,r-.011f,.041f);
                V spine=thigh.at(t+.117f,r+.017f,.032f);
                crest(t0,t1,t2,t3,spine,metal,edge,fine);
            }
        }
        if(fine && thigh.sign<0 && (cross || w.cut==0)) {
            V a=thigh.at(.45f,.088f,-.033f),b=thigh.at(.45f,.088f,.048f);
            V c=thigh.at(.49f,.132f,.048f),d=thigh.at(.49f,.132f,-.033f);
            V l=thigh.at(.696f,.113f,-.03f),r=thigh.at(.696f,.113f,.046f);
            V f=thigh.at(.592f,.132f,.008f);
            face(a,b,c,d,shade(hide,1.41f));face(d,c,r,l,hide);
            face(a,d,l,thigh.at(.68f,.079f,-.03f),shade(hide,.66f));
            face(b,c,r,thigh.at(.68f,.079f,.046f),shade(hide,.77f));
            face(d,c,f,f,shade(hide,1.29f));
            shaft(f,add(f,thigh.outward(1,0),.006f),.008f,.007f,edge,6);
        }
    }
    if(steel) {
        thigh.wrap(.872f,.064f,.072f,.082f,.004f,hide,shade(edge,.63f),fine,.053f);
        // Each edge follows the bone it sits on. The central ridge bisects
        // thigh and shin to keep the bright rim clear of the kneecap.
        V crown=thigh.at(ornate?.706f:.782f,.007f,.119f);
        V stop=calf.at(.179f,0,.091f);
        V left=mix(thigh.at(1,-.071f,.038f),calf.at(0,-.071f,.038f),.5f);
        V right=mix(thigh.at(1,.079f,.038f),calf.at(0,.079f,.038f),.5f);
        V peak=mix(thigh.at(1,0,.121f),calf.at(0,0,.121f),.5f);
        crest(crown,left,right,stop,peak,metal,edge,fine);
        if(ornate && fine) {
            Held::Mount m(peak,Vector3Subtract(crown,stop),thigh.outward(float(thigh.sign),0));
            m.gem(0,0,0,.016f,.024f,edge,w.gem,4);
            for(int j:{-1,1})
                m.leaf(j<0?left:right,thigh.at(.94f,j*.055f,.081f),crown,.008f,metal,edge);
        }
    }
    if(!e.boots) {
        calf.wrap(.78f,.08f,.049f,.059f,-.004f,hide,edge,fine);
        if(e.vamp || w.cut==1 || w.cut==5) {
            calf.wrap(.208f,.101f,.077f,.082f,-.015f,hide,edge,fine,.025f);
            if(fine) calf.buckle(.275f,.077f,.082f,-.015f,.016f,edge,hide);
        }
        if(e.vamp || steel) {
            V tip=calf.at(.115f,e.vamp?.061f:0,.076f);
            crest(tip,calf.at(.281f,-.061f,.041f),calf.at(.26f,.079f,.043f),
                  calf.at(.816f,0,.061f),calf.at(.31f,.013f,.089f),e.vamp?hide:metal,edge,fine);
        }
    }
}

// The toe is on the foot joint, independent of the shin during footfall.
// Cross-sections follow the tread, toe box, welt and instep in player_forms.
void toe(V foot,int sign,float scale,Color hide,Color metal,Color edge,bool fine,bool armored) {
    Matrix pivot=MatrixRotateY(.128f*sign);
    auto at=[&](float x,float y,float z) {
        return Vector3Add(foot,Vector3Transform({x*scale,y,z},pivot));
    };
    auto row=[&](int j,int n,float r,float w,float h,float inset) {
        float a=(float(j)/n-.5f)*2.32f;
        return at(w*sinf(a),h-inset*sinf(a)*sinf(a),.067f+r*scale*cosf(a));
    };
    int n=fine?10:6;
    V prev[5]{};
    for(int j=0;j<=n;j++) {
        V ring[]={row(j,n,.149f,.066f,-.058f,0),row(j,n,.152f,.065f,-.051f,0),
                  row(j,n,.143f,.06f,-.036f,.009f),row(j,n,.074f,.056f,-.022f,.015f),
                  row(j,n,.068f,.055f,-.02f,.016f)};
        if(j) {
            face(prev[0],ring[0],ring[1],prev[1],hide);
            if(armored) {
                plate(prev[1],ring[1],ring[2],prev[2],edge);
                plate(prev[2],ring[2],ring[3],prev[3],metal);
                if(fine) plate(prev[3],ring[3],ring[4],prev[4],edge);
            } else if(fine) {
                face(prev[1],ring[1],ring[2],prev[2],shade(hide,1.26f));
                face(prev[2],ring[2],ring[3],prev[3],hide);
                face(prev[3],ring[3],ring[4],prev[4],shade(hide,1.55f));
            }
        }
        std::copy(ring,ring+5,prev);
    }
    // A separate heel counter and stitched welt read from the chase view.
    if(fine) {
        V prevHeel{},prevWelt{},prevCollar{};
        for(int j=0;j<=8;++j) {
            float theta=(float(j)/8-.5f)*2.74f;
            float x=sinf(theta),z=-cosf(theta);
            V heel=at(.062f*x,-.067f,.015f+.088f*z*scale);
            V welt=at(.064f*x,-.056f,.015f+.09f*z*scale);
            V collar=at(.055f*x,-.016f,.015f+.078f*z*scale);
            if(j) {
                face(prevHeel,heel,welt,prevWelt,shade(hide,.72f));
                face(prevWelt,welt,collar,prevCollar,shade(hide,1.24f));
            }
            prevHeel=heel;prevWelt=welt;prevCollar=collar;
        }
    }
}

void boots(const Frame& calf,const Limb& leg,const Ensemble& e,bool fine) {
    const Dye& w=e.boots;
    const bool tall=w.cut==3,steel=w.cut>=2;
    const Color edge=blend(w.edge,rgb(e.leaf?0xf4c665:0xe1b474),.48f);
    const Color leather=blend(w.lining,rgb(e.leaf?0x263737:0x482b28),.53f);
    const Color armor=blend(w.cloth,rgb(e.leaf?0x638987:0x96a7bd),.42f);
    calf.wrap(.798f,.083f,.056f,.063f,0,leather,edge,fine,-.019f);
    if(fine) calf.buckle(.825f,.056f,.063f,0,.016f,edge,leather);
    if(w.cut==0) {
        calf.wrap(.658f,.103f,.062f,.069f,-.004f,leather,edge,fine,.019f);
    } else {
        calf.wrap(.168f,.109f,.08f,.086f,-.011f,leather,edge,fine,.016f);
        if(fine) calf.buckle(.228f,.08f,.086f,-.011f,.018f,edge,leather);
    }
    if(w.cut==1 && fine) {
        for(int j=0;j<5;++j) {
            float t=.269f+.104f*j;
            float width=.038f-.003f*j;
            for(int s:{-1,1}) {
                V a=calf.at(t,s*width,.067f-.0025f*j);
                V b=calf.at(t+.051f,0,.079f-.003f*j);
                V c=calf.at(t+.104f,-s*(width-.003f),.0645f-.0025f*j);
                shaft(a,b,.004f,.004f,leather,4);
                shaft(b,c,.004f,.004f,leather,4);
                shaft(a,add(a,calf.outward(.5f*s,1),.005f),.006f,.005f,edge,5);
            }
        }
    } else if(steel) {
        V crown=calf.at(tall?-.085f:.074f,e.leaf?.071f:.01f,e.leaf?.072f:.104f);
        V ridge=calf.at(.265f,0,.112f);
        V end=calf.at(.832f,0,.071f);
        crest(crown,calf.at(.255f,-.072f,.043f),calf.at(.24f,.083f,.039f),end,ridge,armor,edge,fine);
        if(fine || tall) {
            Held::Mount m(ridge,calf.axis(),calf.outward(float(calf.sign),0));
            if(tall) m.gem(0,0,0,.014f,.026f,edge,w.gem,4);
            for(int j=0;j<(tall?3:2);++j) {
                float t=.303f+.135f*j;
                float x=.08f-.0075f*j;
                for(int s:{-1,1}) {
                    V root=calf.at(t+.174f,0,.103f-.009f*j);
                    V fold=calf.at(t+.037f,x*.73f*s,.071f-.006f*j);
                    V tip=calf.at(t-(e.leaf?.115f:.038f),x*s,.014f);
                    m.leaf(root,fold,tip,e.leaf?.014f:.02f,armor,edge);
                }
            }
        }
    }
    toe(leg.foot,calf.sign,calf.scale,leather,armor,edge,fine,steel);
}
} // namespace Fittings

void leggings(const VisualActor& a,const Ensemble& e,const Limb& leg,int i,bool fine) {
    if(!e.pants && !e.boots && !(e.vamp && e.coat)) return;
    constexpr float widths[]={.99f,.953f,.929f,.932f,.914f};
    const float width=widths[bodyIndex(a)];
    Fittings::Frame thigh(leg.hip,leg.knee,width,i),calf(leg.knee,leg.foot,width,i);
    if(e.pants || (e.vamp && e.coat)) Fittings::trousers(thigh,calf,e,fine);
    if(e.boots) Fittings::boots(calf,leg,e,fine);
}

void hands(const VisualActor& a,const Ensemble& e,const BodyPose& p,int k,bool fine) {
    using namespace Fittings;
    const Limb& arm=p.side[k];
    Hand hand(a,e,p,k);
    if(e.gloves || (e.coat && (!e.shortSleeve || e.leaf))) {
        Frame frame(arm.elbow,arm.palm,Held::armWidth(a),hand.sign);
        const Dye* item=Held::mounted(e,k);
        if(e.vamp && !e.gloves && !e.hard) courtCuff(frame,hand,e,a.female,fine);
        else if(!item || item->category!=Held::Focus || e.gloves) sleeve(frame,e,fine);
    }
    Color tint=e.gloves?blend(e.gloves.lining,e.gloves.cloth,.34f):e.skin;
    V transverse=Vector3Normalize(Vector3Subtract(hand.at(0,0,1),hand.origin));
    for(int j=0;j<4;++j) {
        Finger finger=hand.finger(j);
        digit(finger,transverse,tint,bool(e.gloves),fine);
        if(fine && e.vamp && !hand.gripping) {
            V along=Vector3Normalize(Vector3Subtract(finger.tip,finger.bend));
            shaft(finger.tip,add(finger.tip,along,.011f),.006f,0,rgb(0xc9a5a9),4);
        }
        if(fine && e.gloves && e.gloves.cut>=2) {
            V a0=hand.at(.023f,.053f,(j-1.5f)*.019f);
            V a1=hand.at(.024f,.083f,(j-1.5f)*.022f);
            V a2=hand.at(.023f,.098f,(j-1.5f)*.022f);
            V normal=Vector3Normalize(Vector3Subtract(hand.at(1,0,0),hand.origin));
            V raised=add(a1,normal,.005f);
            crest(a0,add(a1,transverse,-.009f),add(a1,transverse,.009f),a2,raised,
                  e.gloves.cloth,e.gloves.edge,false);
        }
    }
    Finger thumb{hand.at(-.009f,.023f,.023f),hand.at(-.027f,.056f,.042f),
                 hand.at(-.038f,.078f,.041f),hand.at(-.043f,hand.gripping?.096f:.102f,
                 hand.gripping?.01f:.033f),.0155f*hand.width};
    V dorsal=Vector3Normalize(Vector3Subtract(hand.at(1,0,0),hand.origin));
    digit(thumb,dorsal,tint,bool(e.gloves),fine);
}
} // namespace Tailor
