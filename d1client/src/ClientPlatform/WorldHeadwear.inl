#include "WorldGothicHeads.inl"

// All coordinates are relative to the moving head. +Z faces the viewer.
// Keep attachment points in that space so a fall, turn, or stride also
// carries the helmet shell, the earlobes and the ends of the hair.
namespace Headwear {

using Tailor::blend;

int cutOf(const VisualActor& a) {
    if(a.kind!=Slayer) return 0;
    // Addon.cfpk indexes the three cuts at 11..13 and 36..38.
    int cut=a.wear[WearHair].frame-(a.female?36:11);
    return cut>=0 && cut<=2?cut:0;
}

struct Palette { Color body,rim,stone; };
Palette palette(const WearCatalog::Entry& item,const WearItem& equipped) {
    Color base=rgb(item.base),trim=rgb(item.trim);
    if(equipped.tint) {
        base=blend(base,rgb(equipped.tint),.8f);
        trim=blend(trim,rgb(equipped.tint),.24f);
    }
    return {base,trim,rgb(item.accent)};
}

// Faceted setting in the XY plane. A bevel catches the key light, and a
// slanted coloured stone keeps a clear silhouette even at inventory scale.
void gem(V p,float rx,float ry,Color metal,Color jewel,int edges=6) {
    auto corner=[&](int i,float scale,float dz) {
        float t=tau*i/edges;
        return V{p.x+rx*sinf(t)*scale,p.y+ry*cosf(t)*scale,p.z+dz};
    };
    V top{p.x-.144f*rx,p.y+.19f*ry,p.z+.64f*rx};
    for(int i=0;i<edges;++i) {
        V a=corner(i,1,0),b=corner(i+1,1,0);
        V l=corner(i,.74f,.204f*rx),r=corner(i+1,.74f,.204f*rx);
        face(a,b,r,l,shade(metal,.93f+.26f*cosf(i*tau/edges)));
        face(l,r,top,top,shade(jewel,.96f+.43f*cosf((i+1)*tau/edges)));
        face(p,b,a,p,shade(metal,.56f));
    }
}

// A broad central ridge and a darker reverse plane give leaves, feathers
// and flanges the same chiselled silhouette as the body armour.
void flare(V root,V bend,V tip,float width,Color metal,Color inlay) {
    V delta=Vector3Subtract(tip,root);
    V across=Vector3Scale(Vector3Normalize(V{-delta.y,delta.x,0}),width);
    V left=Vector3Subtract(bend,across),right=Vector3Add(bend,across);
    V peak=bend;
    peak.z+=width*.61f;
    face(root,left,peak,root,shade(metal,.84f));
    face(left,tip,peak,peak,metal);
    face(root,peak,right,right,inlay);
    face(peak,tip,right,right,shade(inlay,1.21f));
    face(root,right,tip,left,shade(metal,.59f));
}

// Pins are part of the cut, not equipment. Mount them at the actual
// gathered strands so they don't float when changing cut or headgear.
void pins(int profile,int cut,bool detail) {
    using namespace GothicHeads;
    const Color gold=rgb(0xedc678),silver=rgb(0xbdbbd2),ruby=rgb(0xb42448);
    if(profile==Dryad) {
        V cord{.138f,-.164f,.136f};
        shaft({.151f,-.154f,.094f},cord,.03f,.026f,gold,9);
        if(!detail) return;
        Color leaf=rgb(0x269587);
        gem({.146f,-.178f,.15f},.014f,.02f,gold,leaf,4);
        for(int k=0;k<3;k++) {
            V base{-.066f-.013f*k,.092f-.021f*k,.074f-.012f*k};
            V mid{base.x-.018f,base.y+.011f,base.z-.005f};
            V tip{base.x-.031f,base.y+.034f,base.z-.022f};
            flare(base,mid,tip,.009f,gold,leaf);
        }
    } else if(profile==Nightlady) {
        V pin{-.084f,.098f,.057f};
        shaft({-.048f,.087f,-.043f},pin,.004f,.006f,silver,6);
        gem(pin,.015f,.023f,silver,ruby,6);
        if(detail) for(int k=0;k<3;k++) {
            V tip{-.012f-k*.049f,.166f-.012f*k,.052f-k*.026f};
            flare(pin,mix(pin,tip,.56f),tip,.008f,silver,rgb(0x5e485b));
        }
    } else if(profile==Nightlord || (profile==Watchwoman && cut==2)) {
        Color satin=rgb(0x262437);
        shaft({0,-.075f,-.109f},{0,-.096f,-.125f},.034f,.033f,satin,9);
        if(detail) for(int k:{-1,1}) {
            V knot{k*.011f,-.083f,-.143f};
            flare(knot,{k*.043f,-.069f,-.149f},{k*.066f,-.087f,-.132f},.016f,satin,satin);
            flare(knot,{k*.039f,-.14f,-.175f},{k*.054f,-.199f,-.217f},.011f,satin,satin);
        }
    } else if((profile==Watchwoman && cut==0) || cut==2)
        shaft({0,.072f,-.12f},{0,.077f,-.14f},.028f,.029f,gold,9);
}

// Rings follow the slope of the temples, extending under the occiput at
// the back. A single continuous shell encloses the bare skull in all views.
struct Ring {
    float rx,rz,y,slope,dx=0,dz=0;
    V at(float t) const { return {dx+rx*sinf(t),y+slope*cosf(t),dz+rz*cosf(t)}; }
};
void join(Ring a,Ring b,Color tint,int n) {
    V left=a.at(0),right=b.at(0);
    for(int i=1;i<=n;++i) {
        V p=a.at(i*tau/n),q=b.at(i*tau/n);
        face(left,p,q,right,tint);
        left=p;right=q;
    }
}

void slayerHelm(const WearCatalog::Entry& item,Palette p,bool detail) {
    int id=item.itemType,n=detail?16:10;
    const bool cap=id==0,steel=id==1,lens=id==2 || id==3;
    const bool sealed=id>=7;
    Color edge=blend(p.rim,rgb(0xe0e8f6),.24f);
    Color trim=shade(edge,.72f),ink=rgb(0x1d1b25),lamp=rgb(0xf8ba43);
    Ring lip{.165f,.173f,-.028f,.091f};
    Ring lower{.174f,.185f,-.014f,.09f};
    Ring belt{.174f,.182f,.068f,.036f};
    Ring brow{.173f,.181f,.083f,.032f};
    Ring dome{cap?.178f:.153f,.16f,.163f,.018f,cap?-.039f:0.f};
    Ring top{cap?.126f:.093f,.112f,cap?.219f:.215f,0,cap?-.045f:0.f,-.013f};
    Ring peak{0,0,cap?.23f:.237f,0,top.dx,-.021f};
    join({.139f,.138f,-.023f,.082f},lip,ink,n);
    join(lip,lower,trim,n);
    join(lower,belt,shade(p.body,cap?.71f:.88f),n);
    join(belt,brow,cap?trim:edge,n);
    join(brow,dome,p.body,n);
    join(dome,top,shade(p.body,1.18f),n);
    join(top,peak,p.rim,n);
    if(cap) {
        // Folded cloth sweeps to one side. The pin sits above the temple.
        for(int i=-2;i<2;++i) {
            V a=brow.at(i*.3927f),b=brow.at((i+1)*.3927f);
            V c=dome.at((i+1)*.3927f),d=dome.at(i*.3927f);
            a.z+=.004f;b.z+=.004f;c.z+=.008f;d.z+=.008f;
            face(a,b,mix(b,c,.71f-.12f*i),mix(a,d,.83f-.12f*i),shade(p.body,1.08f));
        }
        gem({.067f,.128f,.177f},.025f,.03f,trim,edge,4);
        return;
    }
    if(steel || lens) {
        Ring brim{steel?.21f:.186f,steel?.221f:.204f,-.013f,.071f};
        join(lower,brim,p.body,n);
        Ring under=brim;under.y-=.012f;
        join(brim,under,edge,n); join(under,lip,trim,n);
    }
    if(detail) for(int side:{-1,1}) {
        for(float a:{.72f,1.57f,2.38f}) {
            V v=lower.at(side*a);
            v.y+=.026f;
            shaft(v,{v.x*1.09f,v.y,v.z*1.09f},.011f,.009f,edge,6);
        }
        if(id>1) {
            float seam=side*1.57f;
            V capEdge=top.at(seam),middle=dome.at(seam),bandEdge=brow.at(seam);
            shaft(capEdge,middle,.009f,.012f,trim,5);
            shaft(middle,bandEdge,.012f,.013f,trim,5);
        }
    }
    if(steel) return;
    if(lens) {
        for(int s:{-1,1}) {
            V root{s*.057f,id==2?.123f:.008f,.171f};
            V front{root.x,root.y,root.z+.034f};
            shaft(root,front,.053f,.048f,trim,10,Plain,.81f);
            gem(front,.043f,.038f,edge,rgb(id==2?0xbbe594:0x75cdeb),8);
            shaft(root,{s*.17f,root.y,.044f},.026f,.02f,ink,6);
            if(detail && id==3) {
                shaft({s*.157f,.01f,0},{s*.204f,.01f,0},.059f,.046f,p.body,8);
                shaft({s*.198f,.01f,0},{s*.211f,.01f,0},.029f,.029f,edge,8);
            }
        }
        box({0,id==2?.123f:.01f,.181f},{.043f,.019f,.021f},edge);
        if(id==3) {
            shaft({.195f,.01f,.011f},{.151f,-.086f,.127f},.01f,.008f,trim,5);
            shaft({.151f,-.086f,.127f},{.05f,-.098f,.177f},.009f,.013f,ink,5);
            shaft({.052f,-.098f,.177f},{.023f,-.096f,.179f},.02f,.021f,p.body,7);
        }
        return;
    }
    Color visor=rgb(id==7?0xfa4d2c:id==6?0x67efde:id==11?0x4aa5a2:0x9bc8f0);
    for(int s:{-1,1}) {
        // Each cheek has its own hinged plate under the helmet rim.
        V hinge{.164f*s,.054f,.065f},rear{.166f*s,-.084f,-.088f};
        V jaw{.113f*s,id==9?-.184f:-.143f,.139f},cheek{.114f*s,.036f,.149f};
        face(hinge,rear,jaw,cheek,p.body);
        shaft(rear,jaw,.014f,.008f,trim,5);
        shaft(hinge,cheek,.015f,.012f,edge,5);
        shaft({s*.157f,.014f,.018f},{s*.189f,.014f,.018f},.049f,.044f,p.body,8);
        if(detail) shaft({s*.184f,.014f,.018f},{s*.197f,.014f,.018f},.026f,.022f,edge,7);
        V bridge{0,-.038f,.207f},snout{0,-.151f,.177f};
        V eye{.121f*s,-.018f,.148f};
        if(id!=9) {
            face(bridge,eye,jaw,snout,id==11?ink:p.body);
            shaft(bridge,eye,.012f,.009f,edge,5);
            shaft(snout,jaw,.013f,.011f,trim,5);
        }
        if(sealed || id==6) {
            V browPoint{0,.057f,.203f};
            face(browPoint,cheek,eye,bridge,ink);
            shaft(browPoint,cheek,.02f,.017f,edge,5);
            if(id==9 || id==10) shaft(browPoint,{0,id==9?-.184f:-.131f,.213f},.021f,.012f,p.rim,6);
            V glint{.025f*s,.002f,.209f};
            shaft(glint,{.104f*s,.021f,.169f},id==11?.026f:.009f,id==11?.018f:.006f,visor,5,Lit);
        }
        if(detail && id!=9 && id!=11) for(int j=0;j<3;++j) {
            float t=.22f+j*.226f;
            V v=mix(bridge,eye,t),u=mix(snout,jaw,t);
            v.z+=.005f;u.z+=.005f;
            shaft(mix(v,u,.29f),mix(v,u,id==4?.48f:.79f),.008f,.008f,ink,5);
        }
        if(id==4 || id==8 || id==9) {
            V root{.145f*s,.026f,.097f};
            flare(root,{.188f*s,.111f,.062f},{(id==8?.246f:.176f)*s,id==4?.173f:.227f,-.074f},
                  id==4?.038f:.056f,trim,edge);
        } else if(id==5 || id==6) {
            V root{.184f*s,-.011f,.036f};
            shaft(root,{s*.197f,.133f,-.091f},.021f,.017f,edge,6);
            shaft({s*.197f,.133f,-.091f},{s*.072f,.24f,-.088f},.017f,.015f,p.rim,6);
            if(id==6) flare(root,{s*.203f,.076f,.074f},{s*.237f,.237f,-.102f},.041f,p.body,visor);
        }
    }
    if(id==7) {
        gem({.052f,.13f,.173f},.04f,.043f,trim,lamp,8);
        shaft({-.017f,.111f,.173f},{-.017f,.21f,.09f},.017f,.014f,ink,6);
    } else if(id==9 || id==8 || id==4 || id==10) {
        // A bent crest with a dark spine stays legible in profile.
        float h=id==9?.368f:id==8?.297f:.244f;
        for(int s:{-1,1}) {
            V nose{0,.056f,.21f},crown{0,h,-.052f},back{0,.137f,-.152f};
            V ridge{.039f*s,.193f,.11f};
            face(nose,ridge,crown,crown,edge);
            face(crown,ridge,back,back,trim);
            shaft(nose,ridge,.01f,.014f,p.rim,5);
        }
        if(id==9) gem({0,.142f,.182f},.029f,.047f,edge,p.stone,4);
    } else if(id==11) {
        shaft({0,-.093f,.153f},{0,-.106f,.218f},.063f,.052f,trim,9);
        shaft({0,-.106f,.217f},{0,-.11f,.237f},.043f,.039f,ink,8);
        for(int j=-1;j<=1;++j) box({0,-.109f+j*.017f,.239f},{.059f,.006f,.008f},edge);
    }
}
// The Ousters circlet sits above the eyebrows and behind the forward
// sweep of the ears. It leaves the coloured, leaf-shaped locks exposed.
void circlet(const WearCatalog::Entry& item,Palette p,bool detail) {
    const int id=item.itemType;
    const Color silver=rgb(0xd5e1ef),gold=rgb(0xe5ad51);
    const Color edge=id==0?silver:id==6 || id==7?gold:
                     blend(p.rim,id==3?rgb(0x88cd54):silver,id==3?.65f:.24f);
    const Color jewel=id==1?rgb(0xb7dcff):id==4?rgb(0x61d6f7):p.stone;
    const int n=detail?24:12;
    auto at=[](float t,float raise=0.f) {
        float s=sinf(t),c=cosf(t);
        return V{.19f*s,.068f+.045f*fabsf(s)+raise,.217f*c-.03f};
    };
    const float w=id<3?.012f:id==5 || id==7?.049f:.025f;
    for(int i=0;i<n;i++) {
        float a=i*tau/n,b=(i+1)*tau/n;
        V l=at(a),r=at(b),u=at(a,w),v=at(b,w);
        face(l,r,v,u,id<3?edge:p.body);
        if(detail) {
            shaft(l,r,.006f,.006f,edge,4);
            if(id>=2) shaft(u,v,.005f,.005f,edge,4);
            if(id==0) {
                V k=mix(l,u,.5f);
                shaft(k,{k.x*1.07f,k.y,k.z*1.07f},.012f,.009f,edge,5);
            }
            if(id==3 || id==5 || id==7) {
                V x=mix(i%2?l:u,i%2?r:v,.5f);
                x.x*=1.09f;x.z*=1.09f;
                shaft(i%2?l:u,x,.008f,.007f,edge,4);
                shaft(x,i%2?r:v,.007f,.008f,edge,4);
            }
        }
    }
    if(!id) return;
    const float h=id==7?.167f:id==9?.122f:.089f;
    V stone{0,h,.205f};
    if(id==7) {
        for(int i=0;i<6;i++) {
            float t=i*tau/6;
            V base=at(t,.045f);
            V centre=at(t,.092f);
            shaft(base,centre,.009f,.014f,edge,5);
            if(i) shaft(centre,at(t,.126f),.027f,0,p.rim,4);
        }
    }
    if(id==2 || id==8 || id==9) {
        int rays=id==2?5:id==8?11:3;
        for(int i=0;i<rays;i++) {
            float t=(id==2?tau:id==9?1.78f:3.84f)*(i-(rays-1)*.5f)/(id==2?rays:rays-1);
            float d=id==2?.063f:id==9?.18f-.073f*abs(i-1):.082f+.027f*(i%2);
            V tip{d*sinf(t),h+d*cosf(t),.196f-.34f*d};
            flare(stone,mix(stone,tip,.49f),tip,id==2?.017f:id==9?.033f:.013f,edge,p.body);
        }
    }
    if(id>=3) for(int s:{-1,1}) {
        V ear=at(s*1.09f,.009f);
        if(id==3 || id==4 || id==8 || id==11) {
            // Branch of leaves, lapis-edged fins or swept silver pinions.
            int count=id==3?5:id==4?2:3;
            for(int i=0;i<count;i++) {
                V root=at(s*(.24f+.194f*i));
                float d=id==3?.049f:id==4?.113f:id==11?.186f:.145f;
                V tip{root.x+s*d,root.y+(id==3?(i%2?.053f:-.039f):d*(1.f-.31f*i)),root.z-.037f};
                V mid=mix(root,tip,.5f);
                mid.z+=.036f;mid.y-=.012f;
                flare(root,mid,tip,id==3?.021f:id==11?.033f:.024f,edge,id==4?jewel:p.body);
            }
        } else if(id==6 || id==10 || id==12) {
            const float reach=id==6?.167f:id==10?.221f:.29f;
            V bend{s*reach,id==6?.151f:.19f,.071f};
            V tip{s*(reach-.034f),id==6?.191f:id==10?.237f:.307f,-.027f};
            flare({0,.056f,.19f},at(.64f*s,.015f),bend,id==6?.014f:.034f,edge,p.body);
            flare(ear,bend,tip,id==6?.018f:.038f,p.body,edge);
            if(id==12) flare(ear,{.229f*s,.067f,.068f},{.279f*s,-.045f,.051f},.032f,p.body,edge);
        } else if(id==9) {
            for(int i=0;i<3;i++) {
                V root=at(s*(.24f+i*.31f),.021f);
                V tip{(.16f+.057f*i)*s,.19f-.028f*i,.113f-.03f*i};
                flare(root,mix(root,tip,.46f),tip,.03f,p.body,edge);
            }
        }
        if(detail && id>=4) gem({s*.136f,.119f,.134f},.019f,.025f,edge,jewel,4);
    }
    gem(stone,id==1?.048f:.04f,id==10?.073f:id==9?.067f:.048f,edge,jewel,
        id==1 || id==8?10:id==2?5:id==10 || id==12?4:6);
}

void earring(const WearCatalog::Entry& item,Palette p,int s,float swing,bool detail) {
    const int id=item.itemType;
    Color wire=id==0?rgb(0xbf7143):id==1?rgb(0xd0e4fb):id==2?rgb(0xf3c453):p.rim;
    Color stone=id==6?rgb(0xd51a42):id==8?rgb(0xb9df37):id==12?rgb(0x5cf9d7):p.stone;
    V lobe{s*.142f,-.062f,.013f};
    V stud{s*.153f,-.068f,.03f};
    V drop{s*.17f+.02f*swing,-.173f-(id%3)*.013f,.047f+s*.024f*swing};
    shaft(lobe,stud,.016f,.013f,wire,5);
    shaft(stud,drop,.008f,.006f,wire,5);
    if(detail) gem(stud,.019f,.024f,wire,stone,6);
    if(item.cut==0 || id==4) {
        V centre=mix(stud,drop,.53f);
        auto hoop=[&](float t) {
            return V{centre.x+.039f*sinf(t),centre.y+.058f*cosf(t),centre.z+s*.014f*sinf(t)};
        };
        for(int i=0;i<10;i++) shaft(hoop(tau*i/10),hoop(tau*(i+1)/10),.009f,.009f,wire,4);
        if(id==4) gem(drop,.026f,.034f,wire,stone,4);
    } else if(id==9) {
        V jaw{drop.x,drop.y-.032f,drop.z+.007f};
        shaft(jaw,{drop.x,drop.y+.004f,drop.z},.022f,.047f,wire,7);
        shaft(drop,{drop.x,drop.y+.041f,drop.z},.045f,.024f,wire,7);
        if(detail) for(int k:{-1,1})
            box({drop.x+.017f*k,drop.y+.006f,drop.z+.04f},{.019f,.022f,.012f},rgb(0x2c1930));
    } else if(id==5) {
        shaft(drop,mix(drop,stud,.52f),.044f,.018f,wire,8);
        gem({drop.x,drop.y-.009f,drop.z+.012f},.019f,.023f,wire,stone);
    } else {
        if(id==3 || id==11) for(int k=0;k<6;k++) {
            float t=tau*k/6;
            V tip{drop.x+.053f*sinf(t),drop.y+.054f*cosf(t),drop.z-.007f};
            flare(drop,mix(drop,tip,.67f),tip,id==3?.011f:.017f,wire,p.body);
        }
        gem(drop,id==8?.021f:.036f,id==12?.057f:.04f,wire,stone,id==6 || id==10?4:7);
        if(id==2 || id==7 || id==10 || id==11)
            shaft(drop,{drop.x+.009f*s,drop.y-.064f,drop.z},.017f,0,wire,5);
    }
}
} // namespace Headwear

void dressedHead(const VisualActor& a,bool detailed,Color skin,Color hair,float swing) {
    const int id=Tailor::bodyIndex(a);
    const WearItem& helm=a.wear[WearHelm];
    const WearCatalog::Entry* item=helm.equipped()?WearCatalog::find(helm):nullptr;
    const bool covered=item && item->itemClass==19 && a.kind==Slayer;
    const int cut=Headwear::cutOf(a);
    GothicHeads::visage(a,id,detailed,skin);
    if(!covered) {
        GothicHeads::locks(a,id,cut,detailed,swing,hair);
        Headwear::pins(id,cut,detailed);
    }
    // The fittings were authored on a 42 cm head form. Scale the whole
    // attachment frame once, keeping the actor's pose and tilt intact.
    float saved=space.scale;
    space.scale*=.625f;
    if(covered) Headwear::slayerHelm(*item,Headwear::palette(*item,helm),detailed);
    if(a.kind==Ousters && item && item->itemClass==60)
        Headwear::circlet(*item,Headwear::palette(*item,helm),detailed);
    if(a.kind==Vampire) for(int s:{-1,1}) {
        const WearItem& slot=a.wear[s<0?WearEarring1:WearEarring2];
        if(slot.itemClass!=42) continue;
        if(const auto* e=WearCatalog::find(slot)) Headwear::earring(*e,Headwear::palette(*e,slot),s,swing,detailed);
    }
    space.scale=saved;
}
