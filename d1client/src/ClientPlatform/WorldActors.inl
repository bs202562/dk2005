// Joint positions are evaluated in character space. +Z is the facing axis.
// Two-segment legs solve the knee from the ankle instead of scaling a sprite.
V knee(V hip,V ankle) {
    V mid=mix(hip,ankle,.5f);
    V bend=Vector3Normalize(Vector3CrossProduct({1,0,0},Vector3Subtract(ankle,hip)));
    return Vector3Subtract(mid,Vector3Scale(bend,sqrtf(std::max(0.f,.39f*.39f-Vector3DistanceSqr(hip,ankle)*.25f))));
}
void magic(const Actor& a,V palm,Color light,float power) {
    float t=clockTime*4;
    for(int j : {-1,1}) {
        band(0,0,.09f,.5f+power*.25f,light,.025f,2.9f,t+j*PI*.5f);
        for(int i=0;i<6;i++) {
            float ang=t*j+i*1.04f, r=.12f+.06f*sinf(ang*2);
            V p{palm.x+cosf(ang)*r,palm.y+sinf(ang)*r,palm.z+.07f*j};
            shaft(p,{p.x,p.y+.07f,p.z},.032f,0,light,4,Lit);
        }
    }
    if(a.pose==Drain) {
        for(int i=0;i<16;i++) {
            float f=i/16.f;
            V p{.14f*sinf(t+i),1+f*.3f,1.7f*f};
            box(p,{.05f,.06f,.095f},light,Lit);
        }
    }
}
// Four-legged and flying forms share the original creature's action clock.
void animal(const Actor& a,float cycle,float swing,float strike,Color glow) {
    Color fur=rgb(a.bat?0x51425e:0x635b61), hide=rgb(0x292439), pale=rgb(0xcbc3ae);
    float h=(a.bat?.93f:.59f)+.046f*fabsf(swing)+strike*.14f;
    float z=a.bat?.19f:.53f;
    if(a.bat) {
        shaft({0,h-.27f,-.12f},{0,h+.02f,.07f},.06f,.16f,fur);
        for(int i:{-1,1}) {
            float flap=sinf(cycle*1.53f);
            V base{0,h,0}, joint{i*.47f,h+.21f+flap*.23f,.12f};
            V end{i*.93f,h+.55f*flap,-.18f};
            shaft(base,joint,.042f,.026f,hide);
            shaft(joint,end,.026f,0,hide);
            V last{0,h-.23f,-.16f};
            for(int n=1;n<=4;n++) {
                V tip{i*.23f*n,h-.17f+n*.12f*flap,-.4f};
                if(n==4) tip=end;
                V fold=mix(last,tip,.5f);fold.z+=.12f;
                face(joint,last,fold,tip,rgb(0x832b4c));
                shaft(joint,tip,.017f,0,hide,4);
                last=tip;
            }
            face(base,joint,{0,h-.23f,-.16f},base,fur);
        }
    } else {
        shaft({0,h,-.44f},{0,h,.34f},.19f,.26f,fur,9);
        shaft({0,h,.25f},{0,h+.22f,.49f},.28f,.17f,hide,8);
        shaft({0,h,-.39f},{.095f*sinf(cycle*.4f),h-.17f,-.96f},.11f,.025f,fur,7);
        for(int i:{-1,1}) for(int j:{-1,1}) {
            float p=i*j*swing;
            V hip{i*.13f,h,j*.32f};
            V foot{i*.16f,.081f+.16f*std::max(0.f,p),j*.38f+.18f*i*j*(a.pose==Run?cosf(cycle):0)};
            V bend{i*.17f,.3f+.11f*p,j*.32f-.09f};
            shaft(hip,bend,.118f,.073f,fur);
            shaft(bend,foot,.062f,.045f,hide);
            box(foot,{.128f,.12f,.19f},pale);
        }
    }
    h+=a.bat?.04f:.24f;
    shaft({0,h,z-.16f},{0,h,z+.08f},.161f,.139f,fur);
    shaft({0,h-.04f,z+.04f},{0,h-.081f,z+.26f},.115f,.065f,hide,6);
    for(int i:{-1,1}) {
        shaft({.095f*i,h+.09f,z-.04f},{.15f*i,h+.32f,z-.12f},.075f,0,hide,4);
        box({i*.087f,h+.027f,z+.091f},{.045f,.023f,.032f},glow,Lit);
        shaft({i*.055f,h-.12f,z+.19f},{i*.05f,h-.2f,z+.2f},.026f,0,pale,4);
    }
}
void figure(const Actor& a,float turn,float dt,bool local) {
    const bool vamp=a.kind==Vampire, sylph=a.kind==Ousters;
    const bool monster=a.kind==Beast,npc=a.kind==Citizen;
    const bool rebecca=npc && a.style==255;
    const bool run=a.pose==Run,cast=a.pose==Cast || a.pose==Drain,shoot=a.pose==Shoot;
    const float stride=local?motion.weight:1.f;
    const float cycle=run && local?motion.phase:clockTime*10.f+(a.id%31)*.51f;
    const float t=unit(a.progress),swing=run?stride*sinf(cycle):0, pulse=sinf(t*PI);
    float strike=a.pose==Slash?pulse:0,hit=a.pose==Stagger?pulse:0;
    float bob=run?.045f*fabsf(swing):.016f*sinf(cycle*.22f);
    float y=heightAt(a.x,a.z);
    const float size=monster?.91f+.39f*rand01(a.style):a.female?.97f:1.04f;
    place();
    shadow(a.x,a.z,.54f*size,.41f*size);
    Color light=rgb(vamp?0xff3049:sylph?0x5cffee:monster?0xff8a31:0xffdb82);
    if(a.element!=Neutral && (cast || shoot || strike>0)) light=elementColor(a.element);
    if(a.selected || (a.id==target && target))
        band(a.x,a.z,y+.105f,.54f,monster?rgb(0xff5448):rgb(0xffd26e));
    float lift=a.flying?.41f+.08f*sinf(cycle*.26f):0;
    V origin{a.x,y+lift,a.z};
    place(origin,turn,size);
    Color gold=rgb(0xe6b867), iron=rgb(0x99b3c7), leather=rgb(0x412d32);
    Color skin=rgb(monster?0x81917b:vamp?0xc9bdcd:0xf5bb96);
    Color hair=rgb(vamp?0xe5dff9:sylph?0x75cfbe:monster?0x423942:a.female?0x9e482c:0x482e2b);
    Color cloth=rgb(vamp?0x751637:sylph?0x176d65:monster?0x473e3b:npc?0x79543b:0x244468);
    Color accent=rgb(vamp?0xe4384f:sylph?0x92fff0:monster?0x925649:npc?0xd4b980:0xc63c23);
    Color plate=monster?skin:vamp?rgb(0x4b425b):sylph?rgb(0x548f87):npc?leather:iron;
    if(a.pose==Fall) {
        float collapse=1-unit(t*1.9f);
        shaft({0,.15f,-.72f},{0,.2f,.05f},.115f,.18f,leather);
        shaft({0,.2f,.05f},{0,.22f+collapse*.65f,.57f},.18f,.25f,cloth);
        shaft({0,.16f+collapse*.65f,.7f},{0,.32f+collapse*.65f,.7f},.16f,.13f,hair);
        return;
    }
    if(a.wolf || a.bat) { animal(a,cycle,swing,strike,light); return; }
    if(rebecca) {
        cloth=rgb(0x411532); accent=rgb(0x1d1424); plate=rgb(0x892744);
        shaft({0,.13f,0},{0,.88f,0},.334f,.158f,cloth,11);
        shaft({0,.128f,0},{0,.15f,0},.342f,.34f,gold,11);
    }
    bool undead=monster && a.sprite>=5 && a.sprite<=8;
    if(monster) {
        if(a.sprite==5) { cloth=rgb(0x453c43); plate=rgb(0x76604a); }
        if(a.sprite==8) { cloth=rgb(0x3a5744); plate=rgb(0x779482); }
        if(a.sprite==4 || a.sprite==9) { cloth=rgb(0x394455); plate=iron; }
    }
    float hips=.86f+bob-.11f*hit-.06f*strike;
    float neck=hips+(monster?.44f:.55f);
    float lean=(undead?.32f:monster?.22f:0)+.095f*(run?stride:0)+strike*.17f-hit*.23f;
    V hip{0,hips,0},chest{0,neck-.11f,lean};
    shaft(hip,chest,.148f,.248f,cloth,9,Plain,.74f);
    shaft(mix(hip,chest,.55f),chest,.168f,.251f,plate,8,Plain,.73f);
    shaft({0,hips-.04f,0},{0,hips+.049f,0},.197f,.195f,leather,9,Plain,.76f);
    box({0,hips,.149f},{.12f,.081f,.032f},gold);
    shaft({0,neck-.14f,lean},{0,neck+.095f,lean},.093f,.081f,skin);
    shaft({0,neck-.115f,lean},{0,neck-.012f,lean},.25f,.154f,accent,9,Plain,.91f);
    // Layered cloak with contrasting piping and a split, wind-driven hem.
    if(!undead) for(int dir : {-1,1}) {
        float end=hips-(vamp?.68f:sylph?.33f:.46f)+dir*.075f*swing;
        float trail=-.33f-.16f*fabsf(swing)-.04f*sinf(cycle*.36f);
        V inner{.018f*dir,end+.09f,trail},outer{.344f*dir,end,trail+.053f};
        V top{.218f*dir,neck-.068f,lean-.117f},mid{0,neck-.09f,lean-.225f};
        face(mid,top,outer,inner,cloth);
        face(top,mix(top,mid,.1f),mix(outer,inner,.08f),outer,gold);
        face(inner,outer,mix(outer,top,.04f),mix(inner,mid,.04f),accent);
        V crest=mix(mid,inner,.3f); crest.z-=.043f;
        V point{crest.x,crest.y-.24f,crest.z-.042f};
        V edge{crest.x+dir*.14f,crest.y+.083f,crest.z};
        face(crest,edge,point,point,gold);
        shaft(top,outer,.019f,.012f,gold,4);
        shaft(inner,outer,.014f,.014f,accent,4);
        if(vamp || sylph) {
            // Articulated scallops and ribs read clearly from the chase camera.
            const float beat=.065f*sinf(clockTime*2.4f);
            V root{dir*.12f,neck-.16f,-.29f};
            V knuckle{dir*.43f,neck+.08f+beat,-.4f};
            Color rib=vamp?rgb(0x51213b):rgb(0xc7ba67);
            shaft(root,knuckle,.039f,.023f,rib,5);
            V prev=knuckle;
            for(int j=0;j<5;++j) {
                float u=j*.25f;
                V tip{dir*(.73f-.31f*u+.098f*sinf(u*PI)),neck+.22f-.93f*u+beat,-.51f-.09f*u};
                V scallop=mix(prev,tip,.46f);
                scallop.x-=dir*.076f;
                scallop.y+=.032f;
                face(root,prev,scallop,root,shade(accent,1-.12f*j));
                face(root,scallop,tip,root,shade(accent,.94f-.12f*j));
                shaft(root,tip,.022f,.008f,rib,4);
                prev=tip;
            }
        }
    }
    float head=neck+.167f;
    const bool detailed=distance2(a.x,a.z)<sq(9) && !depthPass;
    const Space body=space;
    place(body({0,head,lean}),turn,size);
    bool faceDrawn=detailed && model(rebecca?Rebecca:monster?Ghoul:vamp?Nocturne:sylph?Verdant:a.female?Warden:Ranger);
    space=body;
    if(!faceDrawn) {
    shaft({0,head-.134f,lean+.025f},{0,head+.093f,lean},.104f,.167f,skin,9);
    shaft({0,head+.05f,lean},{0,head+.198f,lean-.02f},.18f,.102f,hair,10);
    shaft({0,head-.133f,lean-.091f},{0,head+.1f,lean-.056f},.114f,.149f,hair,8,Plain,.75f);
    }
    if(a.female && !monster) {
        shaft({0,head+.08f,lean-.18f},{.07f*swing,neck-.22f,lean-.29f},.084f,.041f,hair);
        shaft({0,head+.051f,lean-.188f},{0,head+.01f,lean-.206f},.089f,.081f,gold);
    }
    for(int i : {-1,1}) {
        if(!faceDrawn) {
        box({i*.06f,head-.015f,lean+.139f},{.047f,.024f,.023f},monster||vamp?light:leather,Lit);
        shaft({i*.127f,head+.092f,lean+.061f},{i*.142f,head-.127f,lean+.043f},.066f,.015f,hair,5);
        if(monster || sylph) shaft({i*.106f,head+.06f,lean},{i*.29f,head+.39f,lean-.08f},.072f,0,gold,6);
        }
        V joint{.104f*i,hips-.02f,0};
        V foot{.128f*i,.109f+(run?.19f*stride*std::max(0.f,i*cosf(cycle)):0),swing*i*.31f+.05f*i+.13f*strike*i};
        V k=knee(joint,foot);
        shaft(joint,k,.112f,.081f,cloth);
        shaft(k,foot,.097f,.064f,leather);
        shaft(k,mix(k,foot,.23f),.103f,.092f,plate);
        shaft(mix(k,foot,.24f),mix(k,foot,.33f),.091f,.086f,gold);
        box({foot.x,foot.y-.033f,foot.z+.051f},{.157f,.14f,.267f},leather);
        V shoulder{i*.234f,neck-.121f,lean};
        V elbow{i*.302f,neck-.402f,lean-.035f-i*.205f*swing};
        V fist{i*.285f,neck-.627f,lean+.145f-i*.31f*swing};
        if(undead && !cast && !shoot && a.pose!=Slash) {
            elbow={i*.27f,neck-.23f,lean+.21f};
            fist={i*.23f,neck-.15f+.08f*i*sinf(cycle*.51f),lean+.46f};
        } else if(cast || shoot) {
            elbow={i*.34f,neck-.25f,lean+.24f};
            fist={i*(shoot?.095f:.27f),neck-.1f+(cast?.29f*pulse:0),lean+.49f};
        } else if(a.pose==Slash && i==1) {
            elbow={.34f,neck+.2f-.58f*t,lean+.18f};
            fist={.38f-.54f*t,neck+.46f-.85f*t,lean+.31f+.22f*pulse};
        }
        shaft(shoulder,elbow,.096f,.072f,cloth);
        place(body(shoulder),turn,size);
        bool armor=detailed && !monster && !npc && model(Mantle);
        space=body;
        if(!armor) {
        shaft(mix(shoulder,elbow,.49f),{shoulder.x,shoulder.y+.085f,lean},.151f,.086f,plate,8);
        shaft(mix(shoulder,elbow,.53f),mix(shoulder,elbow,.42f),.152f,.146f,gold);
        }
        shaft(elbow,fist,.088f,.063f,leather);
        shaft(mix(elbow,fist,.15f),mix(elbow,fist,.76f),.094f,.074f,plate);
        shaft(fist,{fist.x,fist.y-.06f,fist.z+.065f},.076f,.065f,skin);
        if(monster) for(int j=-1;j<=1;j++) {
            V root{fist.x+j*.036f,fist.y-.04f,fist.z+.06f};
            shaft(root,{root.x,root.y-.12f,root.z+.11f},.024f,0,rgb(0xe1d5ae),4);
        }
        if(cast) magic(a,fist,light,pulse);
        if(i<0 || cast || monster || npc) continue;
        if(shoot || (a.ranged && a.pose!=Slash)) {
            box({fist.x,fist.y+.04f,fist.z+.13f},{.084f,.096f,.59f},leather);
            if(pulse>.65f) shaft({fist.x,fist.y+.04f,fist.z+.43f},{fist.x,fist.y+.04f,fist.z+.8f},.105f,0,light,5,Lit);
        } else if(sylph) {
            band(fist.x,fist.z,fist.y,.25f,light,.046f);
        } else if(!vamp && (a.blade || a.pose==Slash)) {
            V tip{fist.x+.194f,fist.y+.81f-strike*.83f,fist.z+.23f+strike*.64f};
            shaft(fist,mix(fist,tip,.21f),.039f,.034f,leather);
            V guard=mix(fist,tip,.2f);
            box(guard,{.25f,.042f,.047f},gold);
            shaft(guard,tip,.071f,0,rgb(0xd3efff),4);
        }
    }
    if(strike>.13f) band(0,0,1.28f-.42f*t,1.08f,light,.07f,1.55f,1.1f-t*3.55f);
}
