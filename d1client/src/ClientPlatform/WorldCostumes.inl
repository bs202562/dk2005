// Shapes share the character's local space so coat hems, clasps, ribs
// and belts stay attached on slopes and at different animation rates.
void townDress(const Actor& a,float hips,float neck,float lean,float swing,float cycle,Color cloth,Color trim) {
    bool noble=a.style==255;
    bool robe=noble || a.female || climate.w>.5f || a.style%3==0;
    Color hem=rgb(noble?0xffbf75:0xd3a35c);
    Color shadeColor=shade(cloth,.56f);
    float bottom=robe?.106f:hips-.28f;
    float radius=robe?.357f:.254f;
    auto skirt=[&](float angle,float f) {
        float fold=.025f*cosf(angle*9.f);
        float w=.185f+(radius+fold-.185f)*f;
        float y=hips-f*(hips-bottom)+f*(.039f*swing*sinf(angle)+.02f*sinf(cycle*.26f+angle*3));
        return V{w*sinf(angle),y,w*cosf(angle)*(.81f+.12f*f)-f*.027f};
    };
    for(int k=0;k<18;k++) {
        float u=tau*k/18,v=tau*(k+1)/18;
        auto strip=[&](float t,float b,Color color) {
            face(skirt(u,t),skirt(u,b),skirt(v,b),skirt(v,t),color);
        };
        strip(0,.89f,k==0 || k==17?trim:k%2?cloth:shade(cloth,.83f));
        strip(.89f,.921f,hem);strip(.921f,.975f,shadeColor);strip(.975f,1,trim);
    }
    for(int s:{-1,1}) {
        V tip{0,neck-.284f,lean*.7f+.178f};
        V collar{.184f*s,neck-.046f,lean+.126f};
        V back{.238f*s,neck-.136f,lean+.069f};
        face(collar,back,tip,tip,cloth);
        shaft(collar,tip,.019f,.012f,hem,4);
        shaft(back,{.11f*s,hips+.04f,.154f},.026f,.023f,shadeColor,4);
        if(!robe) {
            V pouch{.18f*s,hips-.057f,.073f};
            box(pouch,{.122f,.154f,.157f},rgb(0x6c3821));
            box({pouch.x,hips-.021f,.155f},{.135f,.059f,.035f},rgb(0xb87838));
        }
    }
    float z=lean*.7f+.192f;
    shaft({0,neck-.225f,z},{0,neck-.288f,z},.017f,.047f,hem,6);
    shaft({0,neck-.289f,z},{0,neck-.334f,z},.043f,0,rgb(noble?0xe6275c:0x28cab3),6,Lit);
}
void shroud(float hips,float neck,float lean,float cycle,Color cloth,Color trim) {
    // Hang the pleats from the ribcage. Each torn point has a different
    // length and phase, but neighbouring panels share their endpoints.
    auto ring=[&](int k,int level) {
        k=k%18;
        float angle=tau*k/18;
        float wave=sinf(cycle*.26f+k*2);
        float radius=level?(.347f+wave*.028f):.252f;
        float drop=level?(.53f+.15f*(k%2)+.078f*wave+.091f*rand01(k)):0;
        float reach=level?-.133f:lean;
        return V{radius*sinf(angle),level?hips-drop:neck-.142f,reach+radius*cosf(angle)*.85f};
    };
    for(int k=0;k<18;k++) {
        V p=ring(k,0),q=ring(k+1,0),r=ring(k+1,1),s=ring(k,1);
        V a=mix(p,s,.846f),b=mix(q,r,.846f),c=mix(q,r,.88f),d=mix(p,s,.88f);
        face(p,q,b,a,shade(cloth,k%2?1.27f:.86f));
        face(a,b,c,d,trim);
        face(d,c,r,s,shade(cloth,.72f));
        if(k%3==0) shaft(p,s,.011f,.004f,k%2?trim:rgb(0x4dcfc0),4);
    }
    for(int i:{-1,1}) {
        V neckTip{.384f*i,neck+.149f,lean-.142f};
        V clasp{0,neck-.21f,lean+.243f};
        face(neckTip,{.24f*i,neck-.185f,lean},clasp,{.128f*i,neck-.095f,lean+.153f},trim);
        shaft(neckTip,clasp,.028f,.013f,rgb(0xd19952),5);
    }
    shaft({0,neck-.164f,lean+.243f},{0,neck-.311f,lean+.249f},.058f,.003f,rgb(0x4dffdf),6,Lit);
}
void boneMantle(const Actor& a,Form form,float hips,float neck,float lean,float cycle,Color hide) {
    Color bone=rgb(0xc9b492),stain=rgb(0x755b47);
    if((form==Form::Veil || form==Form::Oracle) && !a.flying) return;
    if(form==Form::Bones || form==Form::Shambler) {
        // Threadbare vestments below the ribs. Stable cuts and dyes keep
        // different members of the same encounter readable while running.
        unsigned seed=hash(a.id);
        bool skeleton=form==Form::Bones;
        Color thread=rgb(skeleton?0xc99149:0x81694e);
        const unsigned worn[]={0x664350,0x6c2f2a,0x423854,0x29434c};
        Color cloth=skeleton?rgb(worn[seed%4]):shade(hide,.83f);
        shaft({0,hips-.04f,0},{0,hips+.039f,0},.163f,.157f,rgb(0x4c352c),9);
        if(!depthPass && distance2(a.x,a.z)<sq(12))
            box({0,hips,.155f},{.103f,.078f,.043f},thread);
        for(int j=0;j<8;j++) {
            float phi=j*tau/8;
            float tail=.12f+.206f*rand01(seed+j);
            auto edge=[&](float u,bool bottom) {
                float angle=phi+u;
                float r=bottom?.237f+.039f*sinf(cycle*1.3f+phi):.166f;
                return V{r*sinf(angle),hips-(bottom?tail+u*.123f:.024f),r*cosf(angle)};
            };
            V l=edge(-.39f,false),r=edge(.39f,false);
            V q=edge(-.297f,true),p=edge(.341f,true);
            face(l,r,p,q,shade(cloth,.8f+rand01(seed+j+9)*.31f));
            if(j%2==0 && !depthPass) face(q,p,mix(p,r,.09f),mix(q,l,.09f),thread);
        }
        float dir=seed%2?1.f:-1.f;
        V cap{dir*.241f,neck-.093f,lean};
        Color rust=rgb(skeleton?0x4a464b:0x58513e);
        shaft({cap.x,cap.y-.114f,cap.z},cap,.151f,.138f,rust,7);
        shaft(cap,{cap.x,cap.y+.047f,cap.z},.149f,.093f,thread,7);
        if(!depthPass && distance2(a.x,a.z)<sq(13)) {
            for(int k=-1;k<=1;k++) {
                V end{cap.x+.149f*dir,cap.y+.15f-.026f*k*k,cap.z+.112f*k};
                shaft({cap.x+.05f*dir,cap.y,cap.z+k*.069f},end,.041f,0,bone,5);
            }
        }
    }
    bool decayed=form==Form::Shambler || form==Form::Demon;
    bool iron=form==Form::Sentinel || a.sprite==4;
    for(int i:{-1,1}) {
        if(iron) {
            V cap={.268f*i,neck-.062f,lean};
            shaft({cap.x,neck-.192f,lean},cap,.193f,.12f,rgb(0x485367),8);
            shaft(cap,{cap.x+.088f*i,neck+.112f,lean},.079f,0,bone,6);
        } else {
            for(int j=0;j<4;j++) {
                float t=j*.21f;
                V p={.028f*i,neck-.123f-t*.292f,lean*(1-t)+.19f-.051f*t};
                V q={i*(.211f-.044f*t),p.y-.036f,p.z-.062f};
                V r={i*(.22f-.04f*t),q.y-.054f,q.z-.11f};
                if(!decayed || (i>0 && j%2)) shaft(p,q,.023f,.026f,shade(bone,1-.33f*t),5);
                shaft(q,r,.026f,.019f,decayed?stain:bone,5);
                if(!decayed && form!=Form::Bones && j<3) {
                    V base{.165f*i,neck-.11f-j*.07f,lean-.096f-j*.059f};
                    V tip{(.31f+j*.088f)*i,neck+.157f-j*.103f,lean-.24f-j*.114f};
                    shaft(base,tip,.066f,.005f,bone,5);
                }
            }
        }
        if(a.flying) {
            float f=sinf(cycle*.48f);
            V base{.082f*i,neck-.17f,lean-.125f};
            V joint{.46f*i,neck+.23f+f*.16f,lean-.24f};
            V tail{.14f*i,hips,-.14f};
            shaft(base,joint,.078f,.044f,stain,5);
            for(int j=0;j<4;j++) {
                float t=j/3.f;
                V wing{(.51f+t*.59f)*i,hips-.27f+.632f*t*t+.31f*f*t,-.55f+t*.3f};
                V notch=mix(tail,wing,.5f);notch.y+=.112f;
                face(joint,tail,notch,wing,shade(hide,.67f+.19f*j));
                shaft(joint,wing,.033f,.009f,stain,4);
                tail=wing;
            }
        }
        V hook{.11f*i,hips+.012f,.136f};
        shaft(hook,{.16f*i,hips-.174f,.18f},.043f,0,bone,5);
    }
    if(!iron) for(int j=0;j<5;++j) {
        float t=j*.2f;
        V base{0,hips+.09f+t*.251f,lean*(t+.17f)-.153f};
        shaft(base,{0,base.y+.035f,base.z-.06f-.051f*t},.064f,.031f,stain,5);
    }
}
