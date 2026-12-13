// Small fittings follow the same chest, arm and hand joints as the clothes.
// Their facets use the original item colors, including option dyes.
namespace Tailor {
namespace Jewels {
V offset(V p,V axis,float distance) {return Vector3Add(p,Vector3Scale(axis,distance));}

// The rim is bevelled into a recessed setting. Side facets follow the
// attachment normal, even when the wearer raises or twists a hand.
void bezel(V p,V normal,V up,float width,float height,Color rim,Color stone,int edges=6) {
    V across=Vector3Normalize(Vector3CrossProduct(up,normal));
    V crown=offset(offset(p,normal,width*.58f),up,height*.14f);
    V prev=offset(p,up,height),in=offset(offset(p,up,height*.72f),normal,width*.18f);
    for(int i=1;i<=edges;++i) {
        float theta=i*tau/edges;
        V v=Vector3Add(Vector3Scale(across,sinf(theta)*width),Vector3Scale(up,cosf(theta)*height));
        V next=Vector3Add(p,v),inner=offset(offset(p,v,.72f),normal,width*.18f);
        float light=cosf(theta-.37f);
        Held::plate(prev,next,inner,in,shade(rim,.94f+.33f*light));
        Held::plate(in,inner,crown,crown,shade(stone,1.12f+.46f*light));
        prev=next;in=inner;
    }
}
Color inlay(const Dye& d) {
    // The magical stones and colored charms have explicit element/stone
    // palettes. Keep those hues recognizable beside the faction embroidery.
    const auto* entry=WearCatalog::byType(d.category,d.type);
    if(entry && (d.category==45 || d.category==64)) return rgb(entry->accent);
    if(d.category==10 && d.type==1) return rgb(0x24df9d);
    if(d.category==10 && d.type==5) return rgb(0x4dbaff);
    if(d.category==32 && d.type==3) return rgb(0x252036);
    return blend(d.gem,d.cloth,.26f);
}

void necklace(const VisualActor& a,const Ensemble& e,const BodyPose& p,bool close) {
    const auto& main=e.neck;
    const bool flank=e.leaf && (a.wear[WearAmulet2].equipped() || a.wear[WearAmulet3].equipped());
    if(!main && !flank) return;
    const float depth=e.parade?.201f:e.hard?.177f:e.coat?.16f:.142f;
    auto at=[&](float x,float y,float z) {return p.chest({x,y,z});};
    const V up=Vector3Normalize(Vector3Subtract(at(0,1,0),at(0,0,0)));
    const V front=Vector3Normalize(Vector3Subtract(at(0,0,1),at(0,0,0)));
    V hook=at(0,.428f,depth);
    if(close) for(int k=0;k<2;k++) {
        int s=k?1:-1;
        Dye charm(a,k?WearAmulet3:WearAmulet2);
        if(!main && !charm) continue;
        Color link=main?main.edge:charm.edge;
        V start=at(s*.067f,.552f,.019f);
        V side=at(s*.08f,.497f,.085f+.64f*(depth-.142f));
        V end=at(s*.053f,.451f,depth*.91f);
        shaft(start,side,.0035f,.004f,link,4);
        shaft(side,end,.004f,.0045f,link,4);
        if(main) shaft(end,hook,.0045f,.005f,link,4);
        if(main && main.tier>=2) {
            V pin=mix(side,end,.68f);
            bezel(pin,front,up,.006f,.009f,link,inlay(main),4);
        }
        if(e.leaf && charm) {
            V pin=at(s*.068f,.414f,depth*.93f);
            shaft(end,pin,.004f,.003f,charm.edge,4);
            bezel(pin,front,up,.016f,.019f+.0018f*charm.tier,charm.edge,inlay(charm),charm.type==0?8:4);
        }
    }
    if(!main) return;
    V gem=at(0,.398f,depth+.007f);
    V normal=Vector3Normalize(Vector3Add(front,Vector3Scale(up,.23f)));
    V along=Vector3Normalize(Vector3Subtract(up,Vector3Scale(front,.23f)));
    auto rel=[&](float x,float y){return offset(at(x,.398f,depth+.007f),along,y);};
    float size=.021f+.0025f*main.tier;
    // Crosses, fangs, crescents and the eye have distinct outlines from
    // the resource names. Other necklaces keep the cut of their bezel.
    if(close) {
        shaft(hook,gem,.006f,.008f,main.edge,4);
        if((main.category==10 && (main.type==0 || main.type==6)) ||
           (main.category==32 && main.type==8)) {
            Color edge=main.type==8?rgb(0x33263b):main.edge;
            shaft(rel(0,.034f),rel(0,-.066f),.012f,.014f,edge,4);
            shaft(rel(-.04f,0),rel(.04f,0),.011f,.011f,edge,4);
            size=.016f;
        } else if(main.category==32 && main.type==2) {
            for(int s:{-1,1}) shaft(rel(s*.025f,.015f),rel(s*.015f,-.048f),.016f,0,rgb(0xffedce),5);
            size=.017f;
        } else if((main.category==10 && main.type==4) || (main.category==62 && main.type==10)) {
            for(int s:{-1,1}) {
                V end=rel(.016f,s*.038f),mid=rel(-.019f,s*.022f);
                shaft(end,mid,0,.01f,main.edge,4);
                shaft(mid,rel(-.023f,0),.01f,.014f,main.edge,4);
            }
            size=.014f;
        } else if((main.category==32 && main.type==11) || (main.category==62 && main.type==5)) {
            bezel(gem,normal,along,.045f,.027f,main.edge,inlay(main),6);
            bezel(offset(gem,normal,.024f),normal,along,.005f,.015f,main.lining,rgb(0x191324),4);
            return;
        } else if(main.cut==4) {
            for(int s:{-1,1}) {
                V corner=rel(.056f*s,.021f),tip=rel(.045f*s,-.013f);
                face(gem,corner,tip,tip,main.cloth);
                shaft(corner,gem,.004f,.012f,main.edge,4);
            }
        } else if(main.cut==2) {
            for(int i=0;i<5;++i) {
                float angle=tau*i/5;
                shaft(gem,rel(.058f*sinf(angle),.058f*cosf(angle)),.016f,0,main.edge,4);
            }
        } else if(main.cut==3) {
            shaft(rel(0,-.016f),rel(.007f,-.061f),.017f,0,main.edge,5);
        }
    }
    bezel(gem,normal,along,size,size*1.21f,main.edge,inlay(main),close?4+(main.cut%3)*2:4);
}

// Inventory art uses three different silhouettes and five grades of enamel
// in each row. Keep the elemental hue in the heart of each stone.
void stone(V p,V normal,const Dye& d) {
    const V up{0,1,0},cross=Vector3CrossProduct(up,normal);
    constexpr unsigned enamel[]={0xffc249,0x68e881,0x58a1ff,0xff7130,0xbb65fc};
    int grade=d.type>=0?d.type%5:0;
    Color rim=blend(rgb(enamel[grade]),d.edge,.22f),core=inlay(d);
    float r=.016f+.0016f*grade;
    auto at=[&](float x,float y){return offset(offset(p,up,y*r),cross,x*r);};
    if(d.cut==3) {
        // Earth tablets have square corners and a bevelled frame.
        face(at(-1,-1.24f),at(1,-1.24f),at(1,1.24f),at(-1,1.24f),rim);
        bezel(offset(p,normal,.002f),normal,up,r*.88f,r,shade(rim,.58f),core,4);
    } else {
        V tip=at(d.cut==2?-1.03f:.24f,1.78f);
        face(at(-.91f,0),at(.91f,0),tip,tip,shade(rim,.81f));
        if(d.cut==2) shaft(tip,at(.52f,-1.22f),.003f,.006f,rim,4);
        bezel(p,normal,up,r,r*1.07f,rim,core,d.cut==2?6:8);
    }
}

// A strap sits on the waist layer and carries each separate amulet or
// elemental stone. Anchor to the pelvis so stride and spine twist are free.
void charms(const VisualActor& a,const Ensemble& e,const BodyPose& p) {
    if(!e.vamp && !e.leaf) return;
    for(int i=0;i<4;i++) {
        Dye d(a,(e.leaf?WearStone1:WearAmulet1)+i);
        if(!d) continue;
        float angle=(i%2?1:-1)*(i<2?.59f:1.03f);
        V outward{sinf(angle),0,cosf(angle)};
        float w=e.belt?.194f:e.coat?.189f:.173f;
        float z=e.belt?.146f:e.coat?.139f:.123f;
        V root{w*outward.x,p.hips+.043f,z*outward.z};
        V center=offset(root,outward,e.coat?.024f:.017f);
        center.y-=i<2?.061f:.044f;
        shaft(root,center,.005f,.006f,d.edge,4);
        float r=.017f+.002f*d.tier;
        shaft(offset(center,outward,-.018f),center,r*.86f,r,d.lining,5);
        if(e.leaf) stone(center,outward,d);
        else bezel(center,outward,{0,1,0},r,1.32f*r,d.edge,inlay(d),8);
    }
}

void hands(const VisualActor& a,const Ensemble& e,const BodyPose& p,int k,bool close) {
    Dye bracelet(a,WearBracelet1+k);
    if(!bracelet && (!close || (!a.wear[WearRing1+k].equipped() && !a.wear[WearRing3+k].equipped()))) return;
    const auto& l=p.side[k];
    const float scale=Held::armWidth(a);
    if(bracelet) {
        const bool upper=bracelet.category==57;
        const bool sleeve=e.coat && !e.shortSleeve;
        const bool covered=e.gloves || sleeve || (e.coat && e.leaf);
        const Fittings::Frame arm(upper?l.shoulder:l.elbow,upper?l.elbow:l.palm,scale,k?1:-1);
        const float t=upper?.61f:.975f;
        const float r=upper?(sleeve?.072f:.06f):covered?.051f:.0365f;
        const float z=upper?.004f:0;
        const float span=upper?.103f+.022f*bracelet.cut:.065f+.015f*bracelet.cut+.004f*bracelet.tier;
        arm.wrap(t-.5f*span,span,r,upper?r+.007f:r,z,close?bracelet.cloth:bracelet.edge,bracelet.edge,close);
        if(close) {
            V facing=arm.outward(.68f,.733f);
            V center=offset(arm.at(t,0,z),facing,(r+(upper?.006f:.003f))*scale);
            float size=(upper?.021f:.014f)*scale;
            bezel(center,facing,arm.axis(),size*1.14f,size,bracelet.edge,
                inlay(bracelet),bracelet.cut%2?4:6);
            if(upper && bracelet.cut>1) {
                Held::Mount m(center,arm.axis(),Vector3CrossProduct(arm.axis(),facing));
                for(int s:{-1,1})
                    m.leaf(center,m(s*.024f,.016f,-.004f),m(s*.046f,.04f,-.021f),
                           .009f,bracelet.cloth,bracelet.edge);
            }
        }
    }
    if(!close) return;
    // Share the finger paths so rings stay seated in open and closed poses,
    // including gloves and the two-handed grip.
    Fittings::Hand hand(a,e,p,k);
    for(int j=0;j<2;++j) {
        Dye d(a,WearRing1+k+j*2);
        if(!d) continue;
        const auto finger=hand.finger(j+1);
        const bool pair=d.category==51 || d.category==52;
        const bool split=pair?d.type==0:d.cut==3;
        const bool broad=split || (!pair && d.cut==1);
        V first=mix(finger.root,finger.knuckle,broad?.4f:.585f);
        V last=mix(finger.root,finger.knuckle,.92f);
        V tangent=Vector3Normalize(Vector3Subtract(last,first));
        V out=Vector3Subtract(hand.at(1,0,.13f),hand.origin);
        V n=Vector3Normalize(offset(out,tangent,-Vector3DotProduct(tangent,out)));
        const bool nightBand=d.category==52;
        const float r=finger.radius*(nightBand?1.31f:1.17f);
        V center=offset(mix(first,last,.5f),n,r);
        Color rim=pair?blend(d.edge,rgb(0xffbc48),.7f):blend(d.edge,d.cloth,broad?.33f:.05f);
        if(nightBand) {
            // Pale fingers hide a flush gold band when viewed edge-on.
            // Raise a closed, bevelled setting on the back of the finger,
            // continuing the two models' red channel and plain gold face.
            Color bevel=blend(rim,rgb(0xffedab),.58f);
            Color field=split?blend(d.cloth,rgb(0x8c142d),.78f):rim;
            Held::Mount setting(center,tangent,Vector3CrossProduct(tangent,n));
            setting.gem(0,0,0,r*.8f,r*(split?.97f:.76f),bevel,field,split?6:8);
        }
        if(split) {
            shaft(first,last,r,r,pair?rgb(0x81422a):d.lining,7);
            shaft(first,mix(first,last,.34f),r*1.08f,r*1.08f,rim,7);
            shaft(mix(first,last,.66f),last,r*1.08f,r*1.08f,rim,7);
        } else shaft(first,last,r,r*.986f,rim,7);
        if(pair) continue;
        if(d.category==63 && d.type==0) { // Palm fronds on the brass band
            for(int s:{-1,1}) {
                V tip=offset(offset(center,n,r*.55f),tangent,r*.85f*s);
                shaft(center,tip,r*.46f,0,rgb(0xeabd66),4);
            }
        } else if(d.category==63 && d.type==1) {
            shaft(center,offset(center,n,r*.58f),r*.42f,r*.62f,d.edge,6);
        } else {
            float size=r*(d.cut==2?.74f:d.cut==3?.65f:.52f);
            bezel(center,n,tangent,size,size*1.17f,rim,inlay(d),d.cut==1?6:4);
        }
    }
}
} // namespace Jewels

void jewels(const VisualActor& a,const Ensemble& e,const BodyPose& p,bool detailed) {
    if(depthPass) return;
    Jewels::necklace(a,e,p,detailed);
    if(detailed) Jewels::charms(a,e,p);
    for(int k=0;k<2;k++) Jewels::hands(a,e,p,k,detailed);
}
} // namespace Tailor
