// Articulated forms keyed by the original Creature.inf sprite, in +Z facing
// actor space. Shared by the camera and light passes, including recoil.
namespace Menagerie {
const Color brass=rgb(0xce9551),night=rgb(0x1c1525),bone=rgb(0xe4c89a);
struct Action {
    const VisualActor& a;
    float hips,neck,lean,cycle,strike,wind,cast,swing,size;
    bool detail;
    V ankle(int i,float span,float length,float offset=0) const {
        auto step=footStep(a.gait,i);
        V p{span*i,.095f+a.stride*step.lift,offset+length*i*(1-a.stride)+step.forward*a.stride/size};
        if(a.pose!=Fall && !a.flying) {
            V ground=space(p);
            p.y+=(heightAt(ground.x,ground.z)-space.at.y)/size;
        } else if(a.flying) {
            p.y+=.144f+.078f*i;
            p.z-=.228f;
        }
        return p;
    }
    V hand(int side,V rest) const {
        rest.z-=.31f*side*swing;
        if(a.pose==Fall) return {side*.47f,hips-.021f,-.094f};
        if(a.pose==Cast || a.pose==Drain)
            return {side*.42f,neck-.15f+.31f*cast,lean+.39f};
        if(side<0) {
            rest.z-=.16f*strike;rest.y+=.112f*wind;
            return rest;
        }
        rest=mix(rest,{.48f,neck+.24f,lean-.174f},wind);
        return mix(rest,{-.174f,neck-.26f,lean+.67f},strike);
    }
};

// A solid with uneven beveled bands. Seams and the brightest face keep
// their orientation in object space when the camera circles the creature.
void shard(V p,V r,Color tint,int seed) {
    V rim[3][6];
    for(int i=0;i<6;i++) {
        float angle=tau*i/6+.38f*seed;
        float a=r.x*cosf(angle),b=r.z*sinf(angle);
        float d=.88f+.21f*rand01(17*seed+i);
        rim[0][i]={p.x+a*.72f,p.y-r.y*.88f,p.z+b*.72f};
        rim[1][i]={p.x+a*d,p.y+r.y*(.21f+.28f*sinf(angle*2)),p.z+b*d};
        rim[2][i]={p.x+a*.67f,p.y+r.y*(.92f+.08f*cosf(angle)),p.z+b*.67f};
    }
    V top{p.x,p.y+r.y,p.z},bottom{p.x,p.y-r.y,p.z};
    for(int i=0;i<6;i++) {
        int j=(i+1)%6;
        face(bottom,rim[0][i],rim[0][j],bottom,shade(tint,.56f));
        face(rim[0][i],rim[1][i],rim[1][j],rim[0][j],shade(tint,.79f+.21f*rand01(seed+i)));
        face(rim[1][i],rim[2][i],rim[2][j],rim[1][j],shade(tint,1.17f));
        face(top,rim[2][j],rim[2][i],top,shade(tint,1.31f));
    }
}
void seal(float h,float depth,float w,Color rim) {
    // The fourth tile is curved over a breastplate, with an actual rim.
    auto pt=[&](float x,float t) {return V{x*w*(1-.47f*t*t),h+w*(1-2*t+.23f*x*x),
        depth+w*(.14f-.27f*x*x-.11f*t)};};
    auto put=[&](float x,float t) {
        vert(space(pt(x,t)),{-24.f+.75f+.232f*x,.497f+.484f*t},WHITE);
    };
    for(int j=0;j<3;j++) for(int k=0;k<6;k++) {
        float l=(k-3)/3.f,r=(k-2)/3.f,t=j/3.f,b=(j+1)/3.f;
        if(sigils.id) {put(l,t);put(l,b);put(r,b);put(r,t);}
        else face(pt(l,t),pt(l,b),pt(r,b),pt(r,t),night);
        if(!j) shaft(pt(l,t),pt(r,t),.014f,.014f,rim,4);
        if(j==2) shaft(pt(l,b),pt(r,b),.014f,.014f,rim,4);
        if(!k) shaft(pt(l,t),pt(l,b),.018f,.014f,rim,4);
        if(k==5) shaft(pt(r,t),pt(r,b),.018f,.014f,rim,4);
    }
}
void colossus(const Action& m,bool puppet) {
    float h=m.hips-.077f,neck=m.neck-.08f,z=m.lean*.54f;
    Color rock=rgb(puppet?0xa15432:0x586779),cap=rgb(puppet?0x733c25:0x838279);
    Color accent=rgb(puppet?0xf96e2c:0x57edee),rim=puppet?brass:rgb(0x31404b);
    shaft({0,h-.14f,0},{0,neck,z},.136f,.237f,night,7);
    if(puppet) {
        shaft({0,h-.138f,0},{0,h+.288f,z},.179f,.274f,rock,9);
        for(float q:{.02f,.25f}) shaft({0,h+q,z*q*3},{0,h+q+.062f,z*(q+.062f)*3},
            .208f+q*.34f,.218f+q*.34f,rim,9);
        seal(h+.17f,z+.286f,.143f,brass);
        // Cords anchored to the crosspiece bow under arm movement.
        V rail{0,neck+.539f,z-.168f};
        shaft({-.726f,rail.y,rail.z},{.726f,rail.y,rail.z},.032f,.032f,rock,6);
        shaft({0,h,-.146f},rail,.031f,.026f,rim,5);
    } else {
        shard({0,h-.062f,0},{.319f,.16f,.222f},cap,4);
        shard({0,h+.139f,z*.6f},{.242f,.112f,.19f},rock,1);
        shard({0,neck-.083f,z},{.46f,.239f,.265f},rock,5);
        for(int i:{-1,1}) {
            V p{i*.064f,neck-.148f,z+.261f},q{i*.213f,neck-.006f,z+.218f};
            shaft(p,q,.02f,.007f,accent,4,Lit);
            shard({i*.166f,neck-.066f,z+.165f},{.192f,.131f,.101f},cap,i+1);
        }
        V heart{0,neck-.112f,z+.278f};
        shaft(heart,{0,heart.y+.064f,heart.z},.069f,0,accent,5,Lit);
        shaft(heart,{0,heart.y-.124f,heart.z},.069f,0,accent,5,Lit);
    }
    float head=neck+.197f;
    z+=puppet?.04f:.177f;
    shard({0,head,z},{.204f,.209f,.177f},puppet?bone:rock,3);
    shard({0,head-.115f,z+.071f},{.174f,.086f,.151f},cap,7);
    for(int i:{-1,1}) {
        shaft({.009f*i,head+.028f,z+.181f},{.185f*i,head+.089f,z+.092f},.052f,.061f,rim,5);
        shaft({.026f*i,head-.013f,z+.186f},{.152f*i,head+.025f,z+.146f},.021f,.017f,accent,5,Lit);
        if(puppet) {
            shaft({.17f*i,head,z},{.213f*i,head,z},.063f,.046f,rim);
            for(int j=0;j<3;j++)
                box({.042f*i*(j+.5f),head-.089f,z+.202f-.013f*j},{.015f,.054f,.026f},night);
        }
        V foot=m.ankle(i,puppet?.182f:.252f,.114f);
        V hip{i*.153f,h-.058f,0},k=mix(hip,foot,.5f);k.z+=.145f;
        V shoulder{(puppet?.312f:.441f)*i,neck-.046f,m.lean*.57f};
        V fist=m.hand(i,{(puppet?.375f:.542f)*i,h-.223f,m.lean+.132f});
        V elbow=mix(shoulder,fist,.48f);elbow.z-=.159f;elbow.x+=i*.079f;
        if(puppet) {
            shaft(hip,k,.107f,.075f,rock,8);
            shaft(k,foot,.107f,.069f,rock,8);
            shaft({k.x-.107f,k.y,k.z},{k.x+.107f,k.y,k.z},.086f,.086f,brass,8);
            shard({foot.x,foot.y,foot.z+.066f},{.126f,.094f,.186f},cap,2);
            shaft(shoulder,elbow,.097f,.063f,rock,7);
            shaft(elbow,fist,.089f,.071f,rock,7);
            for(auto p:{shoulder,elbow,fist}) {
                shaft({p.x-.097f,p.y,p.z},{p.x+.097f,p.y,p.z},.092f,.092f,rim,8);
                shaft({p.x,p.y,p.z+.072f},{p.x,p.y,p.z+.116f},.044f,.032f,night,7);
            }
            if(m.a.pose!=Fall) {
                shaft({i*.612f,neck+.539f,z-.208f},fist,.009f,.009f,bone,3);
                shaft({i*.282f,neck+.539f,z-.208f},shoulder,.008f,.008f,bone,3);
            }
        } else {
            shaft(hip,k,.135f,.145f,night,6);
            shaft(k,foot,.154f,.104f,night,6);
            shard(mix(hip,k,.37f),{.157f,.15f,.187f},rock,2);
            shard(mix(k,foot,.31f),{.193f,.195f,.194f},cap,4);
            shard({foot.x,foot.y+.024f,foot.z+.067f},{.204f,.131f,.273f},rock,7);
            shaft(shoulder,elbow,.101f,.122f,night,6);
            shaft(elbow,fist,.131f,.157f,night,6);
            shard(shoulder,{.245f,.223f,.263f},cap,6);
            shard(mix(shoulder,elbow,.63f),{.171f,.147f,.17f},rock,2);
            shard(mix(elbow,fist,.56f),{.207f,.229f,.211f},rock,4);
            shard(fist,{.194f,.123f,.198f},cap,5);
            for(int j=0;j<3;j++) {
                V p{shoulder.x+i*(.13f-.078f*j),shoulder.y+.116f,shoulder.z-.11f*j};
                V tip{p.x+i*.121f,p.y+.236f-j*.05f,p.z-.108f};
                shaft(p,tip,.092f,0,j==1?accent:shade(rock,1.41f),5);
            }
        }
        if(m.detail) for(int j=-1;j<=1;j++) {
            V p{fist.x+j*(puppet?.047f:.094f),fist.y-.023f,fist.z+(puppet?.062f:.133f)};
            shaft(p,{p.x,p.y-.136f,p.z+.032f},puppet?.027f:.052f,.026f,rock,5);
        }
    }
}
void coils(const Action& m,bool fallen) {
    // Arc length and lateral phase are continuous across all tapered rings.
    // A small loop at the base opens as the creature starts travelling.
    const float stride=fallen?0.f:m.a.stride;
    const float phase=fallen?0.f:m.a.gait;
    const float sway=fallen?0.f:.046f*sinf(m.cycle*.21f);
    const int count=m.detail?19:12;
    V last{0,fallen?.127f:m.hips-.014f,0};
    const Color scale=rgb(0x286551),belly=rgb(0xc2a967);
    float radius=.156f;
    for(int j=1;j<=count;++j) {
        float u=float(j)/count;
        float turn=2.27f*PI*u;
        float arc=.488f*sinf(turn)*sinf(u*PI);
        float x=arc*(1-stride)+.238f*sinf(phase-8*u)*sinf(PI*u)*stride+sway*u;
        float z=.311f*sinf(1.63f*turn)*(1-stride)-u*(.931f+.513f*stride);
        float r=.153f*(1-u*u)+.077f*sinf(PI*u);
        V p{x,fallen?.118f:r+.021f+(.66f+m.hips-.86f)*sq(unit(1-u*3.16f)),z};
        if(!fallen && !m.a.flying && m.a.pose!=Fall) {
            V point=space(p);
            p.y+=(heightAt(point.x,point.z)-space.at.y)/m.size;
        }
        shaft(last,p,radius,r,j%2?scale:shade(scale,1.16f),8);
        if(m.detail && j<count) {
            V fold=mix(last,p,.28f);
            if(j%4==2) shaft(last,fold,radius+.009f,radius+.008f,brass,8);
            V plate=last;plate.y+=radius*.93f;
            shaft(plate,{p.x,p.y+r+.044f,p.z-.046f},.057f*(1-u),0,belly,5);
        }
        last=p;radius=r;
    }
}
void gorgon(const Action& m) {
    coils(m,m.a.pose==Fall);
    const Color jade=rgb(0x299579),trim=rgb(0xf5c56a),hide=rgb(0x528563),iris=rgb(0xe5ff62);
    float fall=m.a.pose==Fall?unit(m.a.progress*1.36f):0.f;
    float h=m.hips-.673f*fall,n=m.neck-.954f*fall,z=m.lean*.7f+.288f*fall;
    shaft({0,h-.05f,0},{0,h+.18f,z*.34f},.179f,.136f,jade,9);
    shaft({0,h+.121f,z*.26f},{0,n-.105f,z},.134f,.254f,rgb(0x293955),9,Plain,.74f);
    for(int j=0;j<3;j++) {
        float t=j*.068f;
        shaft({0,h+t,z*t*1.7f},{0,h+t+.036f,z*t*1.7f},.194f-t*.31f,.185f-t*.31f,trim,10);
    }
    shaft({0,n-.118f,z},{0,n+.105f,z},.124f,.085f,hide,8);
    shaft({0,n-.153f,z},{0,n-.035f,z},.302f,.136f,trim,10,Plain,.81f);
    float y=n+.154f-.103f*fall;
    shaft({0,n+.008f,z+.062f},{0,y+.016f,z},.071f,.17f,rgb(0x9dc988),10);
    shaft({0,y,z},{0,y+.155f,z-.012f},.174f,.123f,jade,10);
    for(int i:{-1,1}) {
        shaft({i*.022f,y,z+.192f},{i*.125f,y+.034f,z+.129f},.027f,.015f,night,5);
        shaft({i*.047f,y+.01f,z+.206f},{i*.11f,y+.026f,z+.151f},.013f,.007f,iris,5,Lit);
        shaft({0,y+.029f,z+.192f},{i*.192f,y+.113f,z+.092f},.019f,.036f,trim,5);
        shaft({i*.137f,y+.032f,z+.033f},{i*.259f,y+.11f,z-.077f},.066f,0,hide,5);
        V shoulder{i*.22f,n-.11f,z},hand=m.hand(i,{i*.47f,n-.245f+.066f*sinf(m.cycle*.26f+i),z+.283f});
        V elbow=mix(shoulder,hand,.58f);elbow.y-=.186f;elbow.x+=.083f*i;
        shaft(shoulder,elbow,.092f,.055f,hide,7);
        shaft(elbow,hand,.068f,.043f,jade,7);
        for(float t:{.23f,.67f,.79f}) shaft(mix(elbow,hand,t),mix(elbow,hand,t+.08f),.079f-t*.021f,.074f-t*.021f,trim,7);
        for(int j=-1;j<=1;j++) {
            V p{hand.x+.029f*j,hand.y+.063f-.016f*j*j,hand.z+.097f};
            shaft(hand,p,.023f,.014f,hide,5);
            shaft(p,{p.x,p.y+.057f,p.z+.033f},.014f,0,bone,4);
        }
        for(int j=0;j<4;++j) {
            float angle=m.cycle*.24f+j*1.88f+i*.317f;
            V base{i*.091f,y+.097f,z-.066f};
            V joint{i*(.154f+j*.077f),y+.293f-j*.092f,z-.193f};
            V crown{joint.x+.088f*i+.048f*sinf(angle),joint.y+.142f+.054f*cosf(angle),z-.029f+j*.056f};
            V snout{crown.x+.035f*i,crown.y-.03f,crown.z+.166f};
            Color c=(j%2)?jade:rgb(0x286956);
            shaft(base,joint,.084f,.063f,c,6);
            shaft(joint,crown,.064f,.049f,c,6);
            shaft(mix(joint,crown,.62f),mix(joint,crown,.74f),.062f,.062f,trim,6);
            shaft(crown,snout,.069f,.036f,c,6,Plain,.72f);
            if(m.detail) for(int k:{-1,1}) {
                V eye{crown.x+.047f*k+.015f*i,crown.y+.005f,crown.z+.083f};
                shaft(eye,{eye.x,eye.y+.012f,eye.z+.023f},.014f,0,iris,4,Lit);
            }
        }
        for(int j=0;j<4;j++) {
            V p{i*(.115f+.035f*j),n-.087f,z+.12f-.028f*j};
            shaft(p,{p.x+.106f*i,p.y+.124f+.034f*j,p.z-.084f},.064f,0,j%2?trim:jade,5);
        }
    }
    shaft({0,y+.064f,z+.18f},{0,y+.361f,z-.014f},.056f,0,trim,6);
    shaft({0,n-.082f,z+.211f},{0,n-.275f,z+.191f},.073f,.002f,jade,6);
}

void carapace(const Action& m,bool gargoyle) {
    // Matched diagonal pairs ground the crawler. A gargoyle folds the rear
    // pair during flight and carries the same weight through the shoulders.
    Color chitin=rgb(gargoyle?0x756c80:0x384163),pale=rgb(gargoyle?0xa3928b:0x6597a0);
    Color glow=rgb(gargoyle?0xff7137:0x9ff244);
    float fall=m.a.pose==Fall?unit(m.a.progress*1.36f):0.f;
    float y=m.hips-(gargoyle?.079f:.312f)+m.strike*.09f;
    y+=(.217f-y)*fall;
    float neck=y+(gargoyle?.547f:.251f)-.058f*m.a.stride;
    neck+=(.167f-neck)*fall;
    float nose=(gargoyle?.354f:.62f)+.196f*m.strike;
    shaft({0,y,-.344f},{0,neck-.122f,nose-.206f},.204f,.286f,night,9);
    for(int j=0;j<5;j++) {
        float t=j*.21f;
        V back{0,y+t*(neck-y-.126f),-.345f+t*(nose+.105f)};
        V lip{0,back.y+.034f,back.z+.153f};
        shaft(back,lip,.208f+t*.112f,.176f+t*.123f,j%2?chitin:shade(chitin,1.17f),9);
        V base{0,lip.y+.143f+.094f*t,lip.z-.071f};
        shaft(base,{0,base.y+.189f,base.z-.134f},.08f,.003f,pale,6);
    }
    V tail{0,y,-.285f};
    for(int j=1;j<=7;++j) {
        float t=j/7.f;
        V p{t*.37f*sinf(.37f*m.cycle-4*t),y-(.306f-.219f*fall)*sinf(t*PI)+.152f*t*(1-fall),-.285f-t*(gargoyle?.716f:1.042f)};
        shaft(tail,p,.145f-.101f*t,j==7?0.f:.136f-.103f*t,j%2?chitin:pale,6);
        tail=p;
    }
    for(int i:{-1,1}) {
        V hip{i*.153f,y,-.229f},heel=m.ankle(i,.249f,0,-.299f);
        heel=mix(heel,{i*.43f,.073f,-.518f},fall);
        V knee=mix(hip,heel,.39f);knee.z+=.144f;knee.x+=.124f*i;
        V hock=mix(knee,heel,.59f);hock.z-=.172f;
        shaft(hip,knee,.147f,.098f,chitin);
        shaft(knee,hock,.106f,.072f,pale);
        shaft(hock,heel,.077f,.055f,chitin);
        V arm{i*.217f,neck-.128f,nose-.232f};
        V palm=m.ankle(-i,-.374f,0,.417f);
        if(gargoyle || m.a.pose==Slash) palm=m.hand(i,{i*.448f,y-.178f,nose+.143f});
        palm=mix(palm,{i*.411f,.112f,.567f},fall);
        V elbow=mix(arm,palm,.52f);elbow.z-=.181f;elbow.x+=i*.129f;
        shaft(arm,elbow,.123f,.087f,chitin);
        shaft(elbow,palm,.099f,.056f,pale);
        shaft(mix(arm,elbow,.61f),arm,.139f,.177f,chitin,6);
        shaft(elbow,{elbow.x+.094f*i,elbow.y+.158f,elbow.z-.236f},.091f,0,pale,5);
        for(auto root:{heel,palm}) for(int k=-1;k<=1;k++) {
            V q{root.x+.065f*k,root.y-.017f,root.z+.111f};
            shaft(root,q,.049f,.029f,night,5);
            shaft(q,{q.x+.023f*k,q.y-.066f,q.z+.061f},.033f,0,bone,5);
        }
        if(gargoyle) {
            float flap=sinf(m.cycle*.53f)*(1-fall)-fall;
            V pivot{i*.163f,neck-.176f,-.039f},wrist{i*.549f,neck+.312f+.189f*flap,-.227f};
            shaft(pivot,wrist,.091f,.061f,pale,6);
            V prev{i*.146f,y-.121f,-.269f};
            for(int j=0;j<5;j++) {
                float t=j*.25f;
                V p{i*(.435f+.599f*t),y-.236f+.892f*t*t+.37f*t*flap,-.441f+.33f*t};
                V curve=mix(prev,p,.56f);curve.y+=.115f;curve.x-=i*.051f;
                face(wrist,prev,curve,p,shade(chitin,.67f+t*.34f));
                shaft(wrist,p,.041f,.006f,pale,5);
                prev=p;
            }
            shaft(wrist,{wrist.x+i*.046f,wrist.y+.147f,wrist.z+.042f},.061f,0,bone,6);
            shaft({i*.132f,neck+.102f,nose-.046f},{i*.314f,neck+.398f,nose-.268f},.095f,0,pale,6);
        } else {
            V arch{i*.141f,neck-.061f,nose-.252f};
            V spur{i*.477f,neck+.369f,nose-.164f};
            shaft(arch,spur,.104f,.049f,chitin,6);
            shaft(spur,{i*.389f,neck+.18f,nose+.166f},.063f,0,pale,5);
        }
    }
    shaft({0,neck+.077f,nose-(gargoyle?.164f:.367f)},{0,neck+.031f,nose+.076f},.258f,.184f,chitin,9);
    shaft({0,neck-.129f,nose-.078f},{0,neck-.106f-.09f*m.strike,nose+.209f},.124f,.077f,pale,7);
    for(int i:{-1,1}) {
        shaft({i*.032f,neck+.074f,nose+.171f},{i*.227f,neck+.14f,nose-.038f},.06f,.083f,pale,5);
        shaft({i*.051f,neck+.009f,nose+.166f},{i*.159f,neck+.042f,nose+.075f},.034f,.017f,glow,6,Lit);
        V jaw{i*.13f,neck-.084f,nose+.068f},tip{i*.157f,neck-.061f,nose+.258f};
        shaft(jaw,tip,.061f,.031f,gargoyle?bone:pale,6);
        shaft(tip,{i*.072f,neck+.031f,nose+.281f},.036f,0,bone,5);
    }
}
// Low-cost static shapes for the loot phase. Local +X runs to the head.
// Match the item-space ranges used by the rotated hit test.
bool relic(Form form,Color skin,Color gear,Color cloth,float side) {
    if(form==Form::Idol || form==Form::Stonekin) {
        bool stone=form==Form::Stonekin;
        shard({.304f,.155f,.016f},{.169f,.129f,.139f},skin,3);
        shard({.041f,.143f,0},{.189f,.154f,.21f},cloth,1);
        for(int i:{-1,1}) {
            V elbow{.042f,.087f,.273f*i},knee{-.24f,.083f,.122f*i};
            shaft({.132f,.149f,.113f*i},elbow,.068f,.084f,gear,5);
            shaft(elbow,{-.147f,.069f,.296f*i},.088f,.057f,cloth,6);
            shaft({-.076f,.127f,.081f*i},knee,.076f,.071f,gear,6);
            shard({-.373f,.098f,.144f*i},{.16f,.103f,.086f},cloth,i+3);
            if(stone) shard(elbow,{.092f,.096f,.068f},skin,4);
        }
        if(!stone) shaft({.48f,.054f,-.236f},{.385f,.047f,.338f},.019f,.019f,gear,4);
        return true;
    }
    if(form==Form::Gorgon) {
        V last{.012f,.124f,0};
        for(int j=1;j<=10;++j) {
            float t=j*.1f;
            V p{-.526f*t,.127f-.092f*t*t,.187f*side*sinf(t*tau)};
            shaft(last,p,.137f-.101f*t*t,.131f-.131f*t*t,j%3?gear:brass,7);
            last=p;
        }
        shaft({0,.123f,0},{.239f,.132f,0},.084f,.151f,cloth,7);
        shard({.343f,.136f,0},{.107f,.124f,.116f},skin,3);
        for(int i:{-1,1}) {
            shaft({.161f,.117f,.093f*i},{.027f,.063f,.267f*i},.057f,.041f,skin,6);
            for(int j=0;j<3;j++) {
                V p{.493f-.053f*j,.149f+.044f*j,.105f*i};
                shaft({.321f,.135f,.063f*i},p,.056f,.036f,gear,5);
                shaft(p,{p.x-.073f,.061f,.213f*i},.04f,.027f,gear,5);
            }
        }
        return true;
    }
    if(form!=Form::Stalker && form!=Form::Gargoyle) return false;
    shaft({-.232f,.103f,0},{.181f,.141f,0},.149f,.171f,cloth,7);
    shaft({-.189f,.098f,0},{-.547f,.043f,side*.162f},.11f,0,gear,6);
    shard({.271f,.119f,0},{.162f,.116f,.148f},skin,7);
    for(int i:{-1,1}) {
        for(float x:{-.145f,.187f})
            shaft({x,.105f,i*.075f},{x+.119f,.053f,i*.273f},.067f,.021f,gear,6);
        V joint{.103f,.165f,.28f*i};
        if(form==Form::Gargoyle) {
            face({.163f,.196f,0},joint,{-.209f,.039f,.352f*i},{-.154f,.117f,.015f*i},gear);
            shaft(joint,{-.209f,.039f,.352f*i},.034f,.006f,skin,5);
        }
        shaft({.078f,.166f,.032f*i},joint,.057f,.017f,skin,6);
    }
    return true;
}
bool specialist(const Action& m,Form form) {
    switch(form) {
        case Form::Idol: case Form::Stonekin: colossus(m,form==Form::Idol);return true;
        case Form::Gorgon:gorgon(m);return true;
        case Form::Stalker: case Form::Gargoyle:carapace(m,form==Form::Gargoyle);return true;
        default:return false;
    }
}
void regalia(Form form,float neck,float z,float cycle) {
    if(form==Form::Sentinel) {
        seal(neck-.25f,z+.237f,.163f,brass);
        for(int i:{-1,1}) {
            V cap{.31f*i,neck-.053f,z+.071f};
            for(int j=0;j<3;j++) {
                V p{cap.x+.054f*i*j,cap.y-.072f*j,cap.z};
                V tip{p.x+i*.156f,p.y+.192f-j*.044f,p.z-.113f};
                shaft(p,tip,.079f,0,j?brass:bone,5);
            }
        }
    }
    if(form==Form::Oracle) {
        for(int i:{-1,1}) {
            V root{.17f*i,neck+.189f,z-.078f};
            V crown{.348f*i,neck+.436f,z-.092f};
            V tip{.269f*i,neck+.663f,z};
            shaft(root,crown,.092f,.051f,bone,6);
            shaft(crown,tip,.064f,0,brass,5);
            for(int j=0;j<3;j++) {
                V p=mix(root,crown,.16f+.29f*j);
                shaft(p,{p.x+i*.016f,p.y+.134f,p.z-.131f},.039f,0,bone,5);
                V end{p.x+.067f*sinf(cycle*.416f+i+j),p.y-.28f-j*.03f,p.z+.066f};
                shaft(p,end,.008f,.007f,brass,4);
                shaft(end,{end.x,end.y-.099f,end.z},.037f,0,rgb(0x69ffd8),5,Lit);
            }
        }
        seal(neck-.437f,z+.297f,.151f,brass);
    }
}
} // namespace Menagerie
