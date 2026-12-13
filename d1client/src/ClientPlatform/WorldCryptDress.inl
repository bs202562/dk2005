// Distinct silhouettes for the dungeon patrol. Garments, bones and jewelry
// stay in the same local space as the articulated head and rib cage.
void cryptHead(const Actor& a,Form form,bool detail) {
    const auto brass=rgb(0xc38b49),night=rgb(0x242137),ivory=rgb(0xf6d793);
    const unsigned seed=hash(a.id);
    if(form==Form::Demon) {
        const auto ash=rgb(0x82535a),horn=rgb(0x482139),edge=rgb(0xd99960);
        shaft({0,-.118f,.033f},{0,.047f,-.006f},.133f,.216f,ash,9);
        shaft({0,.043f,-.006f},{0,.201f,-.055f},.216f,.085f,shade(ash,1.19f),9);
        shaft({0,-.197f,.143f},{0,-.048f,.129f},.058f,.126f,ash,7);
        shaft({0,-.137f,.168f},{0,-.085f,.18f},.093f,.096f,night,7,Plain,.46f);
        for(int s:{-1,1}) {
            // Swept ram horns: heavy roots, a broken outer ridge and pale tips.
            const V h[]={{s*.116f,.113f,-.021f},{s*.249f,.168f,-.053f},
                {s*.327f,.273f,-.099f},{s*.284f,.387f,-.038f},
                {s*(seed%2?.206f:.247f),.463f,.069f}};
            const float radius[]={.107f,.089f,.065f,.035f,0};
            for(int j=0;j<4;j++) {
                shaft(h[j],h[j+1],radius[j],radius[j+1],j==3?ivory:j==2?edge:horn,6);
                if(detail && j<2) shaft(mix(h[j],h[j+1],.35f),mix(h[j],h[j+1],.51f),
                    radius[j],radius[j]-.007f,brass,6);
            }
            shaft({s*.132f,.031f,-.04f},{s*.34f,.091f,-.19f},.079f,.002f,horn,5,Plain,.53f);
            shaft({s*.027f,.052f,.178f},{s*.173f,.109f,.11f},.068f,.041f,horn,5);
            shaft({s*.113f,-.093f,.107f},{s*.148f,-.171f,.205f},.056f,.003f,edge,5);
            if(!detail) continue;
            shaft({s*.034f,.004f,.202f},{s*.145f,.058f,.16f},.038f,.029f,night,5);
            shaft({s*.031f,.003f,.232f},{s*.134f,.043f,.183f},.017f,.008f,rgb(0xff5425),5,Lit);
            shaft({s*.06f,-.126f,.22f},{s*.079f,-.043f,.261f},.027f,0,ivory,5);
        }
        shaft({0,.144f,.114f},{0,-.068f,.257f},.054f,.027f,horn,5);
        if(detail) shaft({0,.161f,.147f},{0,.07f,.209f},.033f,0,rgb(0xff9828),4,Lit);
    } else if(form==Form::Bones) {
        Color patina=seed&1?rgb(0x327879):rgb(0x625470);
        if(seed%3!=0) {
            shaft({0,.088f,-.022f},{0,.19f,-.046f},.191f,.125f,patina,9);
            shaft({0,.189f,-.046f},{0,.227f,-.058f},.126f,.053f,night,9);
            shaft({0,.069f,-.021f},{0,.095f,-.021f},.197f,.197f,brass,9);
            for(int s:{-1,1}) {
                shaft({s*.176f,.086f,-.018f},{s*.157f,-.107f,-.02f},.062f,.04f,patina,5);
                if(detail) shaft({0,.208f,-.046f},{s*.154f,.09f,.064f},.014f,.017f,brass,4);
            }
            shaft({0,.209f,-.041f},{0,.096f,.178f},.036f,.021f,brass,5);
            shaft({0,.116f,.171f},{0,.049f,.197f},.036f,.002f,brass,4);
        } else if(detail) {
            // A split skull and tied brow cloth on the unarmored variant.
            shaft({0,.103f,-.024f},{0,.135f,-.032f},.179f,.159f,rgb(0x984039),9);
            shaft({-.019f,.078f,.132f},{.017f,.025f,.163f},.012f,.005f,night,4);
        }
    } else if(form==Form::Shambler && detail) {
        const Color toxin=rgb(0xadeb43);
        for(int j=0;j<3;j++) {
            V p{.122f+j*.025f,.016f+j*.031f,.086f-.046f*j};
            shaft(p,{p.x+.055f,p.y+.026f,p.z+.041f},.048f,.021f,rgb(0x8f9431),6);
            shaft({p.x+.05f,p.y+.023f,p.z+.041f},{p.x+.062f,p.y+.041f,p.z+.049f},
                .015f,.005f,toxin,5,Lit);
        }
    }
}

void cryptVest(const VisualActor& a,Form form,float hips,float neck,float lean,float swing) {
    bool skull=form==Form::Bones,ghoul=form==Form::Shambler,fiend=form==Form::Demon;
    if(!skull && !ghoul && !fiend) return;
    unsigned seed=hash(a.id);
    const bool close=!depthPass && distance2(a.x,a.z)<sq(11);
    Color bone=rgb(0xe1c899),skin=rgb(0x83774c),trim=rgb(ghoul?0xae8c5b:0xe3aa54);
    Color leather=rgb(0x512833),oxide=rgb(seed&1?0x276363:0x403653);
    if(skull) {
        // Open ribs expose the dark interior. Follow the leaning spine so the
        // breastbone does not slide out of the vest on the forward lunge.
        shaft({0,hips-.058f,0},{0,neck-.099f,lean*.84f},.052f,.069f,bone,6);
        shaft({0,hips+.073f,lean*.3f},{0,neck-.119f,lean+.049f},.069f,.112f,rgb(0x372330),7);
        shaft({0,neck-.098f,lean+.197f},{0,neck-.29f,lean*.42f+.16f},.053f,.033f,bone,5);
        for(int i:{-1,1}) {
            shaft({i*.037f,neck-.094f,lean+.144f},{i*.223f,neck-.074f,lean+.011f},.043f,.039f,bone,5);
            shaft({i*.171f,hips+.018f,.01f},{i*.103f,hips-.102f,.024f},.074f,.064f,bone,6);
            if(close) for(int j=0;j<4;j++) {
                float q=j*.21f;
                V r={i*(.22f-.04f*q),neck-.213f-q*.292f,lean*(1-q)+.018f-.051f*q};
                shaft(r,{i*.03f,r.y+.057f,lean*(.66f-q*.68f)-.082f},.02f,.031f,bone,5);
            }
        }
        V badge={0,neck-.168f,lean+.199f};
        shaft({0,badge.y+.058f,badge.z},{0,badge.y-.052f,badge.z},.064f,.022f,trim,5);
        if(close) shaft({0,badge.y+.039f,badge.z+.042f},{0,badge.y-.026f,badge.z+.042f},
                        .035f,.01f,oxide,5);
    }
    if(fiend) {
        // Overlapping heated scales, widest at the collar and tapering
        // to a raised keystone. Color the bevels independently of the face.
        for(int i:{-1,1}) {
            V root{i*.247f,neck-.099f,lean};
            for(int j=0;j<3;j++) {
                float k=j*.05f;
                V hi={root.x+i*k,root.y+.112f-k,root.z};
                V lo={hi.x+i*.04f,hi.y-.102f,hi.z};
                Color armor=rgb(j%2?0x903128:0x502238);
                shaft(lo,hi,.189f-k*.42f,.123f-.35f*k,armor,7);
                shaft(lo,mix(lo,hi,.16f),.192f-k*.42f,.184f-.42f*k,trim,7);
            }
            shaft({i*.32f,neck-.03f,lean},{i*.497f,neck+.148f,lean-.071f},.071f,0,rgb(0xc88053),5);
            for(int j=0;j<3;++j) {
                float k=j*.077f;
                V p={0,neck-.155f-k,lean+.242f-k*.59f};
                V q={i*(.254f-k*.38f),p.y+.074f,p.z-.142f};
                V r={i*(.198f-k*.38f),q.y-.109f,q.z+.022f};
                V end={0,p.y-.091f,p.z-.047f};
                face(p,q,r,end,shade(rgb(0x9c3324),1.12f-j*.14f));
                face(p,q,mix(q,r,.13f),mix(p,end,.125f),j?rgb(0xd75a21):trim);
            }
        }
        if(close) shaft({0,neck-.156f,lean+.246f},{0,neck-.299f,lean+.181f},.044f,0,rgb(0xff6c2e),5,Lit);
    }
    if(ghoul) {
        V hump{0,neck-.143f,lean-.19f};
        shaft({0,hips+.099f,-.044f},hump,.149f,.223f,rgb(0x556435),8);
        for(int i=-1;i<=1;i++) for(int j=0;j<3;j++) {
            V base{.105f*i,neck-.108f-j*.082f,hump.z-.02f-j*.062f};
            V end{.23f*i,base.y+.215f-.045f*j,base.z-.238f-.04f*j};
            shaft(base,end,.07f,0,shade(skin,1.4f-j*.14f),6);
            if(close && (i+j)%2) shaft(mix(base,end,.61f),end,.033f,0,rgb(0xd0dc78),5);
        }
        for(int i:{-1,1}) {
            V top={.172f*i,neck-.04f,lean+.18f};
            V bottom={-.133f*i,hips+.006f,.154f};
            V middle=mix(top,bottom,.435f);middle.z+=.065f;
            shaft(top,middle,.042f,.047f,leather,5);
            shaft(middle,bottom,.047f,.041f,leather,5);
            if(close) shaft(mix(top,middle,.42f),mix(top,middle,.59f),.051f,.05f,trim,5);
        }
    }
    if(!close) return;
    // Split streamers lag behind the body, with a fixed attachment at the hip.
    for(int i:{-1,1}) {
        V a0{.152f*i,hips-.019f,-.111f},a1{.049f*i,hips-.019f,-.154f};
        for(int j=1;j<=4;j++) {
            float u=j*.25f;
            float pull=.109f*a.stride+.033f*sinf(clockTime*4+u*4+i);
            V b0={.152f*i+u*(.078f*i+.069f*swing),hips-u*(.32f+.05f*i),-.111f-u*(.132f+pull)};
            V b1={b0.x-i*(.103f-.042f*u),b0.y+.046f*u,b0.z-.061f};
            face(a0,a1,b1,b0,shade(fiend?leather:ghoul?skin:oxide,.84f+.239f*u));
            face(a0,mix(a0,a1,.16f),mix(b0,b1,.16f),b0,trim);
            a0=b0;a1=b1;
        }
    }
}
