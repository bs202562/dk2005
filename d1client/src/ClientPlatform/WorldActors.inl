// Joint positions are evaluated in character space. +Z is the facing axis.
// Two-segment legs solve the knee from the ankle instead of scaling a sprite.
V knee(V hip,V ankle) {
    V mid=mix(hip,ankle,.5f);
    V bend=Vector3Normalize(Vector3CrossProduct({1,0,0},Vector3Subtract(ankle,hip)));
    return Vector3Subtract(mid,Vector3Scale(bend,sqrtf(std::max(0.f,.39f*.39f-Vector3DistanceSqr(hip,ankle)*.25f))));
}
void magic(const Actor& a,V palm,Color light,float power) {
    float t=clockTime*4;
    for(int i=0;i<6;i++) {
        float ang=t+i*tau/6, r=.06f+.094f*power;
        V p{palm.x+cosf(ang)*r,palm.y+sinf(ang)*r,palm.z+.07f};
        shaft(p,{p.x,p.y+.054f,p.z},.021f,0,light,4,Lit);
    }
    if(a.pose==Drain && palm.x>0) {
        for(int i=0;i<20;i++) {
            float f=fmodf(i/20.f+clockTime*1.5f,1.f);
            float z=1.54f*(1-f);
            V p{.13f*sinf(t+z*8),1+.32f*f+.12f*cosf(t+z*8),z};
            shaft(p,{p.x,p.y,p.z+.11f},.032f,0,light,4,Lit);
        }
    }
}
// Digitigrade gait and membrane deformation are evaluated in local space for
// both the light pass and the camera. The distance clock drives foot contact,
// while breathing and wing beats continue at rest.
void animal(const VisualActor& a,float cycle,float size,float strike,Color glow) {
    bool detail=!depthPass && distance2(a.x,a.z)<sq(10);
    Color fur=rgb(a.bat?0x63354e:0x566583),hide=rgb(0x252134),pale=rgb(0xe4d4af);
    float h,z;
    if(a.bat) {
        float beat=cycle*1.42f;
        h=.986f+.067f*sinf(beat-.98f)+.036f*sinf(cycle*.38f);
        z=.165f+.155f*strike;
        shaft({0,h-.242f,-.226f},{0,h+.021f,.061f},.063f,.164f,fur);
        for(int i:{-1,1}) {
            float flap=sinf(beat);
            V base{i*.086f,h+.013f,.043f};
            V elbow{i*.29f,h+.12f+.151f*flap,.022f};
            V wrist{i*(.524f-.071f*flap),h+.194f+.302f*flap,.196f};
            V prev{i*.049f,h-.182f,-.231f};
            shaft(base,elbow,.054f,.042f,hide,6);
            shaft(elbow,wrist,.044f,.033f,fur,6);
            shaft(wrist,{wrist.x+i*.037f,wrist.y+.091f,wrist.z+.06f},.031f,0,pale,5);
            face(base,elbow,wrist,prev,fur);
            for(int j=1;j<=5;++j) {
                float s=j*.2f,lag=sinf(beat-.63f+.21f*s);
                float reach=.99f-.14f*flap*flap;
                V tip{i*(.08f+s*reach),h-.202f+.21f*s*s+s*lag*.593f,-.28f-.15f*s+.48f*s*s*s*s};
                V notch=mix(prev,tip,.5f);notch.z+=.115f;notch.y+=.06f;
                V ridge=mix(wrist,notch,.54f);
                ridge.y+=.054f*cosf(beat-.6f);ridge.z-=.043f;
                Color membrane=shade(rgb(0x962048),.73f+.17f*s+.24f*flap);
                face(wrist,prev,notch,ridge,membrane);
                face(wrist,ridge,notch,tip,shade(membrane,1.33f));
                shaft(wrist,tip,.024f,.006f,hide,4);
                if(detail) {
                    face(prev,notch,mix(notch,wrist,.045f),mix(prev,wrist,.034f),rgb(0xc38278));
                    face(tip,notch,mix(notch,wrist,.045f),mix(tip,wrist,.034f),rgb(0xde9381));
                }
                prev=tip;
            }
            shaft({i*.079f,h-.136f,-.113f},{i*.097f,h-.227f,-.34f},.038f,.013f,hide,5);
        }
    } else {
        const float phase=a.gait; // Opposite paws are in stance as a diagonal pair.
        float stride=a.stride;
        float lift=.029f*stride*cosf(2*phase)+.016f*sinf(cycle*.32f);
        float chest=.6f+lift+strike*.107f;
        h=chest+.244f-.095f*stride-.142f*strike;
        z=.601f+.105f*strike;
        shaft({0,chest-.022f,-.482f},{0,chest-.019f,-.226f},.176f,.204f,fur,9);
        shaft({0,chest-.019f,-.226f},{0,chest+.011f,.317f},.187f,.274f,fur,9);
        shaft({0,chest,.209f},{0,h,.516f},.294f,.161f,hide,9);
        V tail{0,chest+.041f,-.417f};
        for(int j=1;j<=4;j++) {
            float t=j*.25f;
            V tip{(.153f+.066f*stride)*sinf(cycle*.41f-t*2)*t,
                  chest+.041f-.36f*sinf(t*2.4f)+stride*.25f*t,-.417f-t*.747f};
            shaft(tail,tip,j==1?.08f:.119f,j==4?.004f:.119f,j==4?pale:fur,7);
            tail=tip;
        }
        for(int i:{-1,1}) {
            // Mane, shoulder blades and ruff have separate taper and value.
            for(int j=0;j<5;j++) {
                float f=j*.25f;
                V root{(.115f+.096f*f)*i,h-.066f-f*.211f,.513f-.256f*f};
                V tip{(.25f+.071f*f)*i,root.y+.098f-.252f*f,root.z-.315f-.047f*f};
                shaft(root,tip,.124f,0,shade(fur,1.52f-.56f*f),5);
            }
            shaft({i*.046f,h-.124f,.573f},{i*.119f,chest-.291f,.456f},.095f,.008f,rgb(0xc2bfa9),6);
            for(int j:{-1,1}) {
                bool front=j>0;
                auto step=footStep(phase,i*j);
                V hip{i*.157f,chest+(front?.009f:-.045f),j*.348f};
                V toe{i*.166f,.071f+.94f*stride*step.lift,j*.403f+stride*step.forward/size};
                if(a.pose!=Fall && !a.flying) {
                    V pt=space(toe);
                    toe.y+=(heightAt(pt.x,pt.z)-space.at.y)/size;
                }
                V elbow=mix(hip,toe,.45f);
                elbow.z+=front?-.102f:.163f;
                V hock=mix(elbow,toe,.61f);
                hock.z-=front?.032f:.134f;
                shaft(hip,elbow,front?.123f:.146f,.082f,fur,7);
                shaft(elbow,hock,.082f,.044f,hide,6);
                shaft(hock,toe,.052f,.04f,pale,6);
                shaft({toe.x,toe.y-.062f,toe.z+.017f},{toe.x,toe.y+.034f,toe.z+.017f},
                      .087f,.072f,hide,7,Plain,1.42f);
                if(detail) for(int k:{-1,0,1}) {
                    V nail{toe.x+k*.039f,toe.y-.017f,toe.z+.078f};
                    shaft(nail,{nail.x,nail.y-.032f,nail.z+.053f},.022f,0,pale,4);
                }
            }
        }
    }
    shaft({0,h,z-.16f},{0,h,z+.08f},.177f,.149f,fur,8);
    float snout=a.bat?.186f:.302f;
    shaft({0,h-.042f,z+.066f},{0,h-.074f,z+snout},.121f,.065f,a.bat?hide:pale,7);
    shaft({0,h-.064f,z+snout-.037f},{0,h-.06f,z+snout+.032f},.067f,.04f,hide,6);
    shaft({0,h-.118f,z+.041f},{0,h-.132f-.081f*strike,z+snout-.028f},.097f,.043f,hide,6);
    for(int i:{-1,1}) {
        V ear{i*(a.bat?.251f:.145f),h+(a.bat?.308f:.264f),z-.124f};
        shaft({.101f*i,h+.076f,z-.04f},ear,.091f,0,hide,5);
        face({.06f*i,h+.1f,z+.031f},{.147f*i,h+.114f,z+.013f},ear,ear,rgb(0xac5961));
        shaft({i*.059f,h+.011f,z+.153f},{i*.136f,h+.047f,z+.091f},.022f,.013f,glow,5,Lit);
        shaft({i*.047f,h+.039f,z+.146f},{i*.145f,h+.081f,z+.062f},.026f,.027f,hide,5);
        shaft({i*.054f,h-.102f,z+snout-.048f},{i*.064f,h-.2f,z+snout-.066f},.025f,0,pale,5);
        if(!a.bat) shaft({i*.088f,h-.05f,z+.052f},{i*.263f,h-.117f,z-.129f},.098f,0,pale,6);
    }
}
void figure(const VisualActor& a,bool local) {
    const float turn=a.turn;
    const bool vamp=a.kind==Vampire, sylph=a.kind==Ousters;
    const bool monster=a.kind==Beast,npc=a.kind==Citizen;
    const bool rebecca=npc && a.style==255;
    const bool run=a.pose==Run,cast=a.pose==Cast || a.pose==Drain,shoot=a.pose==Shoot;
    const float stride=run?a.stride:0.f;
    // Gait is distance based. Wind, hovering and wingbeats use a continuous
    // clock so a phase wrap or a stop cannot jerk the upper body.
    const float cycle=clockTime*10.f+(a.id%31)*.51f;
    const float t=unit(a.progress),swing=run?stride*sinf(a.gait):0, pulse=sinf(t*PI);
    auto ease=[](float u){u=unit(u);return u*u*(3-2*u);};
    float windup=a.pose==Slash?ease(t/.28f)*(1-ease((t-.28f)/.24f)):0.f;
    float strike=a.pose==Slash?ease((t-.22f)/.31f)*(1-ease((t-.55f)/.45f)):0;
    float hit=a.pose==Stagger?ease(t/.19f)*(1-ease((t-.19f)/.81f)):0;
    float breathing=.013f*sinf(clockTime*2.27f+(a.id%31)*.51f);
    float bob=breathing*(1-stride)+stride*(.026f*cosf(2*cycle)-.018f);
    float y=heightAt(a.x,a.z);
    const Form form=creatureForm(a);
    const bool bone=form==Form::Bones, veil=form==Form::Veil, brute=form==Form::Ogre;
    const float size=actorScale(a,form);
    place();
    if((!actorDepth.id || distance2(a.x,a.z)>sq(8)) && !a.flying && daylight>.25f && !scene.dark && a.pose!=Fall) {
        shadow(a.x+.51f,a.z-.31f,.61f*size,.67f*size,-.69f*size);
    }
    shadow(a.x,a.z,.54f*size,.41f*size);
    Color light=rgb(vamp?0xff3049:sylph?0x5cffee:monster?0xff8a31:0xffdb82);
    if(a.element!=Neutral && (cast || shoot || strike>0)) light=elementColor(a.element);
    if(!depthPass && !outlinePass && (a.selected || (a.id==target && target)))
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
    if(npc && !rebecca) {
        static constexpr unsigned colors[]={0x243453,0x783233,0x24635b,0x734730,0x493758};
        cloth=rgb(colors[hash(a.style)%5]);
        accent=rgb(a.style%2?0xd7aa55:0xd0bd95);
        plate=shade(cloth,.78f);
        if(climate.w>.5f) {
            cloth=rgb(a.style%2?0x1c5153:0x453c69);
            plate=rgb(0x45695c);
        }
    }
    if(a.pose==Fall) {
        float phase=unit(t*1.27f);
        float angle=phase*phase*(3-2*phase)*1.56f;
        space.tilt=-sinf(angle);
        space.rise=cosf(angle);
        space.at.y+=.218f*phase;
    }
    if(a.wolf || a.bat) { animal(a,cycle,size,strike,light); return; }
    if(rebecca) {
        cloth=rgb(0x411532); accent=rgb(0x1d1424); plate=rgb(0x892744);
    }
    const bool undead=bone || form==Form::Shambler;
    if(monster) hideColors(form,skin,plate,cloth,accent);
    if(veil) bob+=.062f*sinf(cycle*.31f);
    float hips=.86f+bob-.11f*hit-.06f*strike-.049f*windup;
    float neck=hips+(form==Form::Shambler?.35f:brute || veil?.59f:monster?.44f:.55f);
    float lean=(bone?.246f:undead?.405f:veil || form==Form::Sentinel?.048f:monster?.22f:0)+.095f*stride+strike*.17f-hit*.23f-windup*.074f;
    V hip{0,hips,0},chest{0,neck-.11f,lean};
    bool clothed=!monster && !npc && (local || distance2(a.x,a.z)<sq(12)) &&
        garments[int(a.kind)].draw(hips,lean,swing,stride,cast?pulse:0,strike-.86f*windup,cycle,a.gait);
    if(!clothed && !bone) {
    shaft(hip,chest,.148f,brute?.345f:.248f,cloth,9,Plain,.74f);
    shaft(mix(hip,chest,.55f),chest,brute?.276f:.168f,brute?.368f:.251f,plate,8,Plain,.73f);
    shaft({0,hips-.04f,0},{0,hips+.049f,0},.197f,.195f,leather,9,Plain,.76f);
    box({0,hips,.149f},{.12f,.081f,.032f},gold);
    }
    shaft({0,neck-.14f,lean},{0,neck+.095f,lean},.093f,.081f,skin);
    shaft({0,neck-.115f,lean},{0,neck-.012f,lean},.25f,.154f,accent,9,Plain,.91f);
    if(npc) townDress(a,hips,neck,lean,swing,cycle,cloth,accent);
    if(veil) shroud(hips,neck,lean,cycle,cloth,accent);
    if(monster) {
        cryptVest(a,form,hips,neck,lean,swing);
        boneMantle(a,form,hips,neck,lean,cycle,cloth);
    }
    if(clothed) {
        shaft({0,neck-.049f,lean},{0,neck-.026f,lean},.204f,.191f,shade(accent,.63f),12,Plain,.91f);
        shaft({0,neck-.018f,lean},{0,neck-.005f,lean},.169f,.167f,gold,12,Plain,.91f);
        for(int i:{-1,1}) {
            V p{.144f*i,neck-.067f,lean+.132f};
            V q{0,neck-.13f,lean+.192f};
            shaft(p,q,.012f,.012f,gold,5);
            V tuck{.113f*i,neck-.125f,lean+.172f};
            face(p,q,tuck,tuck,shade(accent,.68f));
        }
    }
    // Layered cloak with contrasting piping and a split, wind-driven hem.
    if(!monster && !npc && !clothed) for(int dir : {-1,1}) {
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
    place(body({0,head,lean}),turn+.062f*swing,size*(clothed?1.13f:1.f));
    space.tilt=body.tilt;space.rise=body.rise;
    bool faceDrawn=monster && (form==Form::Demon || creatureHead(form,skin,plate,cloth,detailed));
    if(monster) cryptHead(a,form,detailed);
    if(!faceDrawn) faceDrawn=detailed && model(rebecca?Rebecca:monster?Ghoul:vamp?Nocturne:sylph || (npc && climate.w>.5f)?Verdant:a.female?Warden:Ranger);
    space=body;
    if(!faceDrawn) {
    shaft({0,head-.134f,lean+.025f},{0,head+.093f,lean},.104f,.167f,skin,9);
    shaft({0,head+.05f,lean},{0,head+.198f,lean-.02f},.18f,.102f,hair,10);
    shaft({0,head-.133f,lean-.091f},{0,head+.1f,lean-.056f},.114f,.149f,hair,8,Plain,.75f);
    }
    if(a.female && !monster && (!faceDrawn || !sylph)) {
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
        auto step=footStep(a.gait,i);
        float stance=clothed?.108f:.05f;
        V foot{(.128f+(clothed?.044f:0)*(1-stride))*i,.109f+step.lift*stride,
               step.forward*stride/size+(1-stride)*stance*i+.13f*strike*i};
        if(!a.flying && !a.bat && a.pose!=Fall) {
            V contact=body(foot);
            foot.y+=(heightAt(contact.x,contact.z)-y)/size;
        }
        if(a.flying && monster && a.pose!=Fall) {
            foot.y+=.185f+.073f*i;
            foot.z-=.22f+.064f*i;
        }
        if(brute) foot.x+=i*.075f;
        V k=knee(joint,foot);
        if(bone) {
            shaft(joint,k,.072f,.043f,skin,6);
            shaft(k,mix(k,foot,.14f),.072f,.058f,skin,6);
            for(float d:{-.024f,.024f})
                shaft({k.x+d,k.y,k.z},{foot.x+d,foot.y,foot.z},.028f,.023f,skin,5);
            shaft(foot,{foot.x,foot.y-.078f,foot.z+.16f},.074f,.051f,skin,5,Plain,.58f);
        } else if(!veil) {
            shaft(joint,k,.112f,.081f,cloth);
            shaft(k,foot,.097f,.064f,leather);
            shaft(k,mix(k,foot,.23f),.103f,.092f,plate);
            shaft(mix(k,foot,.24f),mix(k,foot,.33f),.091f,.086f,gold);
            if(!clothed) shaft({foot.x,foot.y-.097f,foot.z+.052f},{foot.x,foot.y+.008f,foot.z+.023f},.101f,.081f,leather,7,Plain,1.56f);
        }
        if(clothed) {
            shaft(mix(k,foot,.18f),mix(k,foot,.84f),.114f,.077f,plate,8);
            for(float t:{.4f,.75f}) shaft(mix(k,foot,t),mix(k,foot,t+.048f),.122f-.043f*t,.119f-.044f*t,gold,8);
            shaft({k.x,k.y+.019f,k.z+.066f},{k.x,k.y-.026f,k.z+.133f},.096f,.058f,gold,6);
            shaft({k.x,k.y+.008f,k.z+.098f},{k.x,k.y-.026f,k.z+.164f},.079f,0,plate,6);
            auto boot=[&](float h,float z){return V{foot.x+i*z*.16f,foot.y+h,foot.z+z};};
            shaft(boot(-.086f,.044f),boot(-.04f,.044f),.105f,.101f,leather,9,Plain,1.48f);
            shaft(boot(-.041f,.044f),boot(.029f,.019f),.102f,.081f,shade(plate,.58f),9,Plain,1.46f);
            shaft(boot(-.019f,.083f),boot(-.051f,.194f),.088f,.053f,plate,7,Plain,.58f);
            shaft(boot(-.011f,.096f),boot(-.017f,.115f),.091f,.085f,gold,7,Plain,.68f);
        }
        V shoulder{i*(brute?.316f:.234f),neck-.121f,lean};
        V elbow{i*.302f,neck-.402f,lean-.035f-i*.205f*swing};
        V fist{i*.285f,neck-.627f,lean+.145f-i*.31f*swing};
        if(clothed && !cast && !shoot) {
            elbow.x+=i*.064f;
            fist.x+=i*.038f;
            fist.y+=.038f+.023f*sinf(cycle*.27f+i);
            fist.z+=.043f;
        }
        if(a.pose==Fall) {
            elbow={i*.36f,neck-.32f,-.088f};
            fist={i*.45f,neck-.541f,-.11f};
        } else if(veil && a.pose==Rest) {
            elbow={i*.396f,neck-.29f,lean+.041f};
            fist={i*.443f,neck-.19f+.052f*sinf(cycle*.31f+i),lean+.286f};
        } else if(undead && !cast && !shoot && a.pose!=Slash && (!bone || i>0)) {
            float reach=.06f*swing*i;
            elbow={i*.27f,neck-.23f+reach,lean+.21f+reach};
            fist={i*.23f,neck-.15f+.052f*i*sinf(cycle*.51f)+reach,lean+.46f+reach};
        } else if(form==Form::Demon && (run || a.pose==Rest)) {
            elbow.x+=.097f*i;
            elbow.z-=.085f;
            fist={i*.39f,neck-.52f-.058f*i*swing,lean+.108f-.21f*i*swing};
        } else if(cast || shoot) {
            elbow={i*.34f,neck-.25f,lean+.24f};
            fist={i*(shoot?.095f:.27f),neck-.1f+(cast?.29f*pulse:0),lean+.49f};
        } else if(a.pose==Slash) {
            if(i>0) {
                // Load, sweep and return to the rest pose without snapping.
                elbow=mix(elbow,{.44f,neck+.037f,lean-.148f},windup);
                fist=mix(fist,{.407f,neck+.39f,lean-.015f},windup);
                float follow=ease((t-.37f)/.25f);
                elbow=mix(elbow,{.29f,neck-.133f-.19f*follow,lean+.156f},strike);
                fist=mix(fist,{.423f-.612f*follow,neck+.059f-.358f*follow,lean+.53f},strike);
            } else {
                elbow.z+=windup*.142f-strike*.13f;
                fist.y+=.259f*(windup+strike);
                fist.z+=windup*.154f-strike*.26f;
            }
        }
        if(brute) {
            elbow.x+=i*.164f;
            fist.x+=i*.092f;
        }
        if(bone) {
            shaft(shoulder,elbow,.064f,.041f,skin,5);
            for(float d:{-.025f,.025f})
                shaft({elbow.x+d,elbow.y,elbow.z},{fist.x+d,fist.y,fist.z},.028f,.017f,skin,5);
            shaft(shoulder,mix(shoulder,elbow,.336f),.102f,.085f,cloth,6);
        } else {
            shaft(shoulder,elbow,brute?.145f:.096f,brute?.119f:.072f,cloth);
            place(body(shoulder),turn,size);
            bool armor=clothed || (detailed && !monster && !npc && model(Mantle));
            space=body;
            if(!armor) {
                shaft(mix(shoulder,elbow,.49f),{shoulder.x,shoulder.y+.085f,lean},.151f,.086f,plate,8);
                shaft(mix(shoulder,elbow,.53f),mix(shoulder,elbow,.42f),.152f,.146f,gold);
            }
            shaft(elbow,fist,.088f,.063f,leather);
            shaft(mix(elbow,fist,.15f),mix(elbow,fist,.76f),brute?.147f:.094f,veil?.138f:brute?.124f:.074f,plate);
        }
        if(monster && detailed && (bone || form==Form::Demon || form==Form::Shambler)) {
            bool demon=form==Form::Demon;
            float width=bone?.068f:.101f;
            shaft(mix(elbow,fist,.68f),mix(elbow,fist,.87f),width,width*.89f,shade(plate,.62f),6);
            shaft(mix(elbow,fist,.82f),mix(elbow,fist,.89f),width*.99f,width*.97f,gold,6);
            for(int j=-1;j<=1;j++) {
                V p{fist.x+.042f*j,fist.y-.047f,fist.z+.071f};
                V q{p.x+.013f*j,p.y-(demon?.084f:.042f),p.z+.063f-.018f*j*j};
                shaft(p,q,.021f,.015f,skin,4);
                shaft(q,{q.x-.011f*i,q.y-.049f,q.z-.011f},.017f,0,rgb(0xf4ddb2),4);
            }
        }
        if(!clothed) shaft(fist,{fist.x,fist.y-.06f,fist.z+.065f},.076f,.065f,skin);
        else {
            for(float q:{.18f,.31f,.68f,.81f})
                shaft(mix(elbow,fist,q),mix(elbow,fist,q+.049f),.114f-q*.034f,.11f-q*.034f,gold,8);
            V wrist=mix(elbow,fist,.49f);
            shaft({wrist.x+i*.074f,wrist.y,wrist.z},{wrist.x+i*.136f,wrist.y+.109f,wrist.z-.042f},
                  .054f,0,plate,5);
            shaft(fist,{fist.x,fist.y-.093f,fist.z+.038f},.079f,.062f,leather,7);
            for(int j=0;j<4;j++) {
                V finger{fist.x+.025f*(j-1.5f),fist.y-.027f,fist.z+.069f};
                shaft(finger,{finger.x,finger.y-.067f,finger.z+.012f},.018f,.015f,vamp?skin:plate,5);
            }
        }
        if(monster) for(int j=-1;j<=1;j++) {
            V root{fist.x+j*.036f,fist.y-.04f,fist.z+.06f};
            shaft(root,{root.x,root.y-.12f,root.z+.11f},.024f,0,rgb(0xe1d5ae),4);
        }
        if(npc && a.pose!=Fall) {
            shaft(mix(elbow,fist,.49f),mix(elbow,fist,.84f),.103f,.115f,cloth,8);
            shaft(mix(elbow,fist,.84f),mix(elbow,fist,.91f),.119f,.119f,gold,8);
            if(i==1 && (rebecca || climate.w>.5f || a.style%3==0)) {
                V hat{fist.x+.047f,neck+.344f,fist.z};
                shaft({fist.x,.024f,fist.z},hat,.026f,.033f,rgb(0x62382a),6);
                shaft(hat,{hat.x,hat.y+.106f,hat.z},.091f,.037f,gold,7);
                for(int k:{-1,1})
                    shaft(hat,{hat.x+k*.111f,hat.y+.24f,hat.z},.044f,.009f,gold,5);
                shaft({hat.x,hat.y+.081f,hat.z},{hat.x,hat.y+.239f,hat.z},.073f,0,rgb(0x67efdc),5,Lit);
            }
        }
        if(cast && !depthPass && !outlinePass) magic(a,fist,light,pulse);
        if(i<0 || cast || monster || npc || a.pose==Fall) continue;
        if(shoot || (a.ranged && a.pose!=Slash)) {
            box({fist.x,fist.y+.04f,fist.z+.13f},{.084f,.096f,.59f},leather);
            if(!depthPass && !outlinePass && pulse>.65f) shaft({fist.x,fist.y+.04f,fist.z+.43f},{fist.x,fist.y+.04f,fist.z+.8f},.105f,0,light,5,Lit);
        } else if(sylph) {
            if(!depthPass && !outlinePass) band(fist.x,fist.z,fist.y,.25f,light,.046f);
        } else if(!vamp && (a.blade || a.pose==Slash)) {
            V tip{fist.x+.194f,fist.y+.81f-strike*.83f,fist.z+.23f+strike*.64f};
            shaft(fist,mix(fist,tip,.21f),.039f,.034f,leather);
            V guard=mix(fist,tip,.2f);
            box(guard,{.25f,.042f,.047f},gold);
            shaft(guard,tip,.071f,0,rgb(0xd3efff),4);
        }
    }

}
