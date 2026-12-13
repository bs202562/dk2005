// Adult head forms in metres, +Y up, +Z forward. Faces are fitted to
// landmarks in the portrait sheet. Hair is independently authored geometry.
namespace GothicHeads {
enum Profile { Watchman, Watchwoman, Nightlord, Nightlady, Dryad };
bool feminine(int id) {return id==Watchwoman || id==Nightlady || id==Dryad;}
V offset(V p,V d,float t) {return Vector3Add(p,Vector3Scale(d,t));}
float ramp(float a,float b,float t) {float f=unit((t-a)/(b-a));return f*f*(3-2*f);}

// Pixel landmarks in visages.png. The projection follows the face
// down to the chin and ends in front of the ear. Hair and the back of
// the head never sample the edges of a neighbouring portrait.
struct Portrait {
    float centre,width,chin,mouth,nose,eye,top;
};
constexpr Portrait sheet[]={
    {261,146,449,349,298,196,4},
    {770,148,446,355,304,203,4},
    {1282,148,451,355,304,199,4},
    {260,149,967,873,818,715,514},
    {770,152,968,873,818,713,514}
};

// Horizontal sections in mm from the underside of the jaw to the crown.
// The lower rings recede into the neck well before the occiput begins.
struct Section { float y,rx,brow,back; };
constexpr Section skull[]={
    {-130,0,65,65},{-127,18,80,44},{-121,30,88,17},{-112,42,90,-4},
    {-103,51,89,-19},{-94,58,88,-31},{-87,62,91,-42},{-81,65,92,-48},
    {-75,68,90,-53},{-64,71,89,-61},{-54,74,89,-70},{-48,76,88,-75},
    {-41,78,87,-81},{-34,80,87,-88},{-26,82,88,-95},{-14,84,87,-102},
    {0,84,87,-106},{11,84,89,-109},{22,85,93,-110},{37,86,92,-107},
    {58,85,85,-100},{78,78,75,-91},{100,63,57,-76},{118,43,34,-55},
    {128,23,12,-34},{132,0,-11,-11}
};

struct HeadMesh {
    struct Point { V p; float u,v,value; };
    std::vector<Point> mask;
    std::vector<V> nape;
    void build(int id,bool fine) {
        const bool woman=feminine(id);
        const auto& uv=sheet[id];
        const int columns=fine?28:12;
        const int rear=fine?12:6;
        const int last=int(sizeof(skull)/sizeof(skull[0]))-1;
        std::vector<Point> row(columns+rear+1);
        for(int j=0;j<=last;j=std::min(last,j+(fine?1:2))) {
            const auto& r=skull[j];
            const float y=r.y;
            auto between=[&](float a,float b,float lo,float hi) {return lo+(hi-lo)*(y-a)/(b-a);};
            float v=y<-82?between(-130,-82,uv.chin,uv.mouth):
                    y<-54?between(-82,-54,uv.mouth,uv.nose):
                    y<0?between(-54,0,uv.nose,uv.eye):between(0,132,uv.eye,uv.top);
            float rx=r.rx*(woman?.977f:1.02f)*(1-(woman?.092f:.012f)*ramp(-25,-116,y));
            float middle=(r.brow+r.back)*.5f;
            Point prev{},old{};
            for(int i=0;i<=columns+rear;i++) {
                bool back=i>columns;
                float t=back?1+(i-columns)*2.f/rear:i*2.f/columns-1;
                // A little extra tessellation at the bridge of the nose.
                float angle=(back?t:t*(.72f+.28f*t*t))*tau*.25f;
                float x=rx*sinf(angle),c=cosf(angle);
                float z=middle+(r.brow-middle)*c;
                float ax=fabsf(x);
                if(!back && c>0) {
                    auto bump=[&](float dx,float dy,float w,float h) {
                        return expf(-sq((ax-dx)/w)-sq((y-dy)/h));
                    };
                    // Broad cheek planes, recessed sockets, projecting
                    // bridge and alae give a true three-quarter profile.
                    z+=c*(5*bump(51,-24,23,29)-4*bump(34,1,18,11)
                         +3*bump(36,19,25,13)+2*bump(14,-84,19,8)
                         +(woman?.81f:1.f)*(13*bump(0,-23,9,30)
                         +22*bump(0,-43,11,11)+7*bump(12,-48,7,7)));
                }
                // Ease the projection into the temples to keep the eyes
                // centred on the sockets and the 2D ears off the cheeks.
                float across=x/(woman?83.f:87.f);
                float u=uv.centre+across*uv.width*(1.10f-.1f*sq(across));
                Point now{{x*.001f,y*.001f,z*.001f},u/1536.f,v/1024.f,
                          (.81f+.19f*std::max(0.f,c))*(1-.28f*ramp(-107,-130,y))
                          *(1-.15f*ramp(34,71,y))};
                if(j && i) {
                    if(back) nape.insert(nape.end(),{old.p,row[i].p,now.p,prev.p});
                    else mask.insert(mask.end(),{old,row[i],now,prev});
                }
                old=row[i]; row[i]=prev=now;
            }
            if(j==last) break;
        }
    }
};

void visage(const VisualActor& a,int id,bool fine,Color skin) {
    static HeadMesh heads[5][2];
    auto& head=heads[id][fine];
    if(head.mask.empty()) head.build(id,fine);
    Color tint=a.skinTint?Tailor::blend(WHITE,rgb(a.skinTint),.35f):WHITE;
    for(auto& v:head.mask) portraitPoint(v.p,v.u,v.v,shade(tint,v.value));
    Color shadeSkin=shade(skin,.83f);
    for(V p:head.nape) vert(space(p),{-.3f,0},shadeSkin);
    // The rigid rim and recessed concha are independent of the portrait.
    // A longer, swept-back helix distinguishes the two immortal races.
    float reach=id==Dryad?.15f:id>=Nightlord?.118f:.101f;
    float high=id==Dryad?.049f:id>=Nightlord?.03f:.014f;
    auto skinQuad=[](V a,V b,V c,V d,Color color) {
        for(V p:{a,b,c,d}) vert(space(p),{-.3f,0},color);
    };
    for(int s:{-1,1}) {
        V rim[]={{s*.074f,-.043f,.008f},{s*.087f,-.049f,.009f},
                 {s*.095f,-.039f,.009f},{s*.1f,-.016f,.007f},
                 {s*reach,high,id==Dryad?-.057f:-.012f},
                 {s*.094f,.019f,-.007f},{s*.074f,.008f,.003f}};
        V centre{s*.084f,-.013f,.004f},back{s*.083f,-.014f,-.019f};
        for(int i=0;i<7;i++) {
            V p=rim[i],q=rim[(i+1)%7];
            V b=mix(p,centre,.29f),d=mix(q,centre,.29f);
            b.z+=.005f;d.z+=.005f;
            skinQuad(p,q,d,b,skin); skinQuad(b,d,centre,centre,shade(skin,.68f));
            skinQuad(q,p,back,back,shadeSkin);
        }
    }
}

// A sweep follows a series of comb guides, using Catmull-Rom tangents to
// meet the next section without a kink. Curl, width and highlight vary
// independently between locks, while the tips respond to motion.
struct Fiber {
    V point;
    float along,across,seed,light,loose;
};
struct HairMesh {
    std::vector<Fiber> vertices;
    std::vector<unsigned short> indices;
    unsigned serial=0;
    bool near=false;
    void stitch(int a,int b,int c,int d) {
        for(int j:{a,b,c,d}) indices.push_back((unsigned short)j);
    }
    void ribbon(const std::vector<V>& guide,float width,V facing,float brightness,bool wisp=false) {
        int n=int(guide.size())-1;
        int step=near?(wisp || n>10?2:3):1;
        int slices=near && !wisp?3:2;
        float seed=rand01(++serial*1301);
        auto sample=[&](float f) {
            int index=std::min(n-1,int(f*n));
            const V &a=guide[std::max(0,index-1)],&b=guide[index],&c=guide[index+1],
                    &d=guide[std::min(n,index+2)];
            float t=f*n-index;
            V left=offset(b,Vector3Subtract(c,a),t*(1-t)*(1-t)*.5f);
            V right=offset(c,Vector3Subtract(d,b),-t*t*(1-t)*.5f);
            V q=mix(b,c,t*t*(3-2*t));
            return Vector3Add(q,Vector3Add(Vector3Subtract(left,b),Vector3Subtract(right,c)));
        };
        V previous{};
        for(int i=0;i<=n*step;i++) {
            float t=float(i)/(n*step);
            V p=sample(t);
            V axis=Vector3Normalize(Vector3Subtract(sample(std::min(1.f,t+.007f)),sample(std::max(0.f,t-.007f))));
            V normal=facing;
            // Over the top of the skull the surface normal gradually rotates
            // towards the sky, then straightens out down the shoulders.
            normal.y+=ramp(.01f,.127f,p.y)*1.9f;
            V edge=Vector3Normalize(Vector3CrossProduct(axis,normal));
            if(Vector3DotProduct(previous,edge)<0) edge=Vector3Negate(edge);
            if(i) edge=Vector3Normalize(mix(previous,edge,.72f));
            normal=Vector3Normalize(Vector3CrossProduct(edge,axis));
            if(Vector3DotProduct(normal,facing)<0) normal=Vector3Negate(normal);
            previous=edge;
            float taper=std::max(.008f,1-ramp(wisp?.42f:n>18?.89f:.68f+seed*.11f,1,t));
            float r=width*((n>18?.82f:.34f)+(n>18?.18f:.66f)*ramp(0,.22f,t))*taper;
            float value=brightness*(.81f+.19f*ramp(.02f,.34f,t))*(1-.19f*t*t);
            float free=ramp(-.07f,-.38f,p.y)*ramp(.016f,-.104f,p.z);
            if(p.z>.03f) free+=.14f*(ramp(-.044f,-.16f,p.y)+ramp(-.29f,-.62f,p.y));
            int first=int(vertices.size());
            for(int j=0;j<=slices;j++) {
                float u=j/float(slices),x=2*u-1;
                V q=offset(offset(p,edge,r*x),normal,(1-x*x)*r*.317f);
                vertices.push_back({q,t,u,seed,value*(1-.116f*x*x),free});
                int k=first+j;
                if(i && j) stitch(k-slices-2,k-slices-1,k,k-1);
            }
        }
    }
    // Style guides and radii below are in millimetres. A lock keeps its
    // silhouette at both LODs. Thin flyaways are only added on close-ups.
    void lock(std::initializer_list<V> path,float radius,V direction,float tone,bool wisp=false) {
        if(wisp && !near) return;
        std::vector<V> line(path);
        for(auto& p:line) p=Vector3Scale(p,.001f);
        ribbon(line,.001f*radius,direction,tone,wisp);
    }
    void scalp(int id) {
        int n=near?32:18,rows=near?9:6;
        float width=feminine(id)?.087f:.091f;
        // Fill the gap under the lofted part without shifting the hairline.
        float loft=id==Nightlord?.019f:id==Watchwoman?.012f:.005f;
        for(int i=0;i<=n;i++) {
            float a=i*tau/n,c=cosf(a),s=sinf(a);
            float y=.009f+.066f*c-.05f*std::max(0.f,-c);
            y+=.005f*sinf(5*a)+.0021f*sinf(14*a);
            if(id==Nightlord || id==Nightlady) y-=.012f*powf(std::max(0.f,c),30.f);
            float end=acosf(y/.141f);
            for(int j=0;j<=rows;j++) {
                float t=j/float(rows),theta=end*t;
                float radius=sinf(theta)*(1.012f+.008f*cosf(a*13.f));
                V p{width*s*radius,.141f*cosf(theta)+loft*(1-ramp(0,.71f,theta)),
                    -.01f+.117f*radius*c};
                vertices.push_back({p,t,float(i%2),rand01(i),.68f,0});
                int k=int(vertices.size())-1;
                if(i && j) stitch(k-rows-2,k-rows-1,k,k-1);
            }
        }
    }
    void forelock(int id,int cut) {
        // Broken wave over the watchman's brow, travelling across the
        // part, then outward above the ear. Tips break the silhouette.
        V left{-.41f,.05f,1},right{.41f,.05f,1};
        if(id==Watchman && !cut) {
            lock({{28,78,79},{17,123,78},{-11,128,89},{-47,92,91},{-86,68,57},{-118,73,33}},24,left,1.15f);
            lock({{29,87,74},{-4,149,36},{-48,141,46},{-85,108,39},{-101,108,29}},18,left,1.19f);
            lock({{19,73,80},{7,100,94},{-18,77,101},{-33,40,92},{-65,18,76}},16,left,.85f);
            lock({{28,75,75},{6,113,83},{-12,94,110},{-14,55,111},{2,23,100},{-3,-9,98}},11,left,1.14f);
            lock({{12,112,83},{-1,100,119},{1,59,114},{17,31,100},{12,18,96}},2.3f,left,1.36f,true);
            lock({{-12,94,87},{-47,81,87},{-76,43,73},{-109,35,50},{-129,49,29}},17,left,1.23f);
            lock({{-56,72,59},{-74,36,64},{-74,1,52},{-53,-26,68}},12,left,.96f);
            lock({{20,69,76},{49,110,69},{73,101,55},{101,73,41},{112,48,20}},20,right,1.08f);
            lock({{19,70,78},{54,84,77},{66,56,75},{62,17,69},{49,-8,80}},11,right,.86f);
            lock({{31,85,72},{65,98,60},{85,53,58},{114,31,43},{122,43,12}},17,right,1.22f);
            lock({{14,135,38},{-10,161,14},{-40,161,-8},{-70,133,0}},5,left,1.25f);
            lock({{-8,126,64},{-46,142,60},{-95,112,60},{-105,88,34}},1.6f,left,1.54f,true);
            lock({{-10,113,109},{-15,91,118},{-31,44,110},{-52,21,89}},2.4f,left,1.48f,true);
            lock({{28,92,81},{44,123,76},{80,99,57},{101,58,52},{121,66,24}},3.2f,right,1.16f,true);
            lock({{-55,93,80},{-85,69,72},{-115,61,48},{-134,84,12}},2.7f,left,1.22f,true);
            return;
        }
        if(cut==1) {
            for(int i=-4;i<=4;++i) {
                float t=i*.25f,x=t*72;
                lock({{x*.78f-12,101,-56},{x-14,147-39*t*t,-7},{x,117-32*t*t,64-22*t*t},
                      {x+11,48-19*t*t+14*sinf(i*1.63f),99-58*t*t}},15,{t,.1f,1},1.1f+.21f*sinf(i*3.7f));
            }
            return;
        }
        // A low wave along one cheek and smaller curls by the other ear.
        bool silver=id==Nightlord,teal=id==Dryad;
        float reach=id==Nightlady?-176.f:silver?-146.f:teal?-114.f:-135.f;
        float split=teal?0:23;
        lock({{split,69,82},{-6,125,78},{-38,106,90},{-72,60,72},{-90,18,51}},17,left,1.15f);
        lock({{split,75,80},{-13,92,102},{-46,65,96},{-77,42,73},{-99,32,32}},12,left,.96f);
        lock({{split,76,88},{-6,75,102},{-48,47,95},{-75,24,68},{-93,1,36}},6,left,.88f);
        lock({{split,92,79},{-1,122,92},{-48,96,98},{-81,50,78},{-99,9,32}},2.3f,left,1.26f,true);
        if(silver) {
            lock({{35,93,56},{16,145,71},{-14,142,76},{-44,104,89},{-75,61,62}},21,left,.91f);
            lock({{34,92,39},{21,154,65},{-16,149,82},{-39,96,104},{-77,50,82},{-101,2,45}},19,left,1.04f);
            lock({{24,88,68},{15,135,84},{-13,110,99},{-28,54,109},{-59,-7,87},{-72,-81,75}},5,left,.97f);
            lock({{11,129,85},{-6,123,106},{-15,71,117},{-8,21,105},{-12,-8,102}},2,left,1.24f,true);
            lock({{21,141,54},{-12,159,65},{-47,134,104},{-70,77,99},{-102,61,61}},3,left,1.04f,true);
        } else if(id==Watchwoman) {
            lock({{29,90,75},{6,97,99},{-19,64,108},{-54,35,92},{-81,8,59}},9,left,1.23f);
            lock({{6,90,112},{-11,69,119},{-38,33,110},{-68,12,81},{-74,-18,56}},2,left,1.31f,true);
            lock({{21,92,76},{15,148,53},{-28,150,42},{-69,129,14},{-86,91,-17}},15,left,1.02f);
        } else if(id==Nightlady) {
            lock({{12,86,82},{-8,79,108},{-55,45,99},{-78,5,77},{-67,-37,58}},12,left,1.29f);
            lock({{15,97,91},{-1,119,98},{-54,84,100},{-101,48,46},{-106,-8,7}},4,left,1.16f,true);
        }
        lock({{-48,83,72},{-74,32,64},{-75,-20,56},{-89,-61,71},{-66,reach+34,88},{-84,reach,64}},
             id==Nightlady?11.f:7.f,left,1.14f);
        lock({{-51,76,72},{-78,31,69},{-84,-9,63},{-105,-53,63},{-98,-92,74}},1.8f,left,1.36f,true);
        lock({{split,71,80},{48,83,88},{65,61,80},{89,18,40},{68,-20,55}},14,right,1.04f);
        lock({{split,78,80},{47,117,65},{82,92,46},{98,44,15},{75,9,2}},13,right,1.14f);
        lock({{split,73,89},{52,62,93},{66,35,78},{84,16,57},{66,-29,62}},4,right,.86f);
        if(!silver && id!=Nightlady)
            lock({{60,88,48},{78,41,59},{73,4,65},{88,-58,61},{76,-90,64}},6,right,1.18f);
        lock({{61,78,63},{80,49,63},{80,12,59},{69,-16,67}},1.6f,right,1.35f,true);
    }
    void bun(bool high) {
        // Interleaved loops over the knot, swept backwards above the pins.
        float y=high?152.f:92.f,z=high?-86.f:-119.f;
        for(int i=0;i<12;i++) {
            float a=i*tau/12,x=cosf(a),v=sinf(a),s=cosf(a+.93f),t=sinf(a+.93f);
            lock({{x*19,y+v*13,z+39},{x*54,y+v*48,z+11},{x*50,y+v*49,z-23},
                  {s*32,y+t*34,z-51},{s*9,y+t*11,z-52},{-s*12,y-t*14,z-27}},
                 21,{x,v,-.6f},.86f+.36f*rand01(i*1217+59));
        }
    }
    void pony(bool low) {
        float y=low?-84.f:71.f,z=low?-115.f:-127.f;
        for(int i=0;i<13;i++) {
            float a=i*2.4f,x=cosf(a),v=sinf(a),lift=rand01(i*3343+87);
            float end=low?-504+122*lift:-387+111*lift;
            lock({{x*24,y+v*15,z+25},{x*16,y+v*14,z-4},
                  {x*42+4,y+(low?-28:39)+v*33,z-48},{x*45+14,y+(low?-85:-47)+v*33,-210+v*21},
                  {x*47-7,(end+y)*.5f,-230+v*33},{x*38-31,end+79,-221+v*32},
                  {x*32+24*lift,end,-260+v*39}},21,{x,.15f,v},.81f+lift*.42f);
        }
    }
    void braid() {
        // The dryad's plait passes in front of her left shoulder. The
        // three strands take turns passing over and under one another.
        for(int j=0;j<3;++j) {
            std::vector<V> line={{.028f,-.055f,-.087f},{.081f,-.1f,-.032f},
                                 {.133f,-.122f,.029f},{.151f,-.158f,.095f}};
            for(int i=0;i<=26;++i) {
                float t=i/26.f,phase=t*tau*3+j*tau/3;
                float width=1-.72f*t*t;
                line.push_back({.15f-.037f*t+.024f*width*cosf(phase),
                                -.19f-.408f*t,.161f+.037f*sinf(3.2f*t)+.013f*width*sinf(phase*2)});
            }
            line.push_back({.096f+.011f*j,-.675f+j*.012f,.155f});
            ribbon(line,.019f,{.66f,0,1},1.08f-.13f*j);
        }
        for(int i=-2;i<=2;i++) {
            float x=i*7.f;
            lock({{28,-46,-85},{83+x,-87,-59},{115+x,-120,4},{137+x,-137,78},{148+x,-154,121},{146,-206,167}},
                 21,{.81f,.26f,.75f},1.03f+x*.014f);
        }
    }
    void build(int id,int cut,bool high) {
        near=high;
        const bool crop=cut==1,low=id==Nightlord || (id==Watchwoman && cut==2);
        const bool tied=cut==2 || (!crop && id!=Watchman);
        const bool leaf=id==Dryad;
        unsigned seed=801+id*157+cut*4709;
        auto next=[&](){return rand01(++seed*1049);};
        scalp(id);
        // Dense nape and swept crown. Tie guides converge in the same
        // coordinate frame as the clasp. No ragged gap behind the ears.
        for(int i=-8;i<=8;i++) {
            float a=i*.198f,s=sinf(a),c=cosf(a),d=next();
            float lift=6*d,wave=12*sinf(i*2.1f);
            V direction{s,.07f,-c};
            V start{21*s,136,-17-28*c},crown{70*s+wave*.4f,112+lift,-19-64*c};
            V side{s*(92+lift),51+lift,-12-(109+lift)*c};
            V nape{s*86,-22,-12-111*c};
            if(tied && !low && !leaf) {
                V tie{14*s,82-16*c,-133};
                lock({{s*63,-59-23*c,-18-64*c},nape,side,crown,tie},18,direction,.85f+.3f*d);
            } else {
                V tip{low?15*s:leaf?71+23*s:93*s+wave,low?-93.f:leaf?-104.f:
                        (crop?(id==Watchwoman?-160.f:-86.f):-142.f)+56*fabsf(s)+wave,
                        leaf?-54:low?-118:-24-101*c};
                V bend{side.x+wave,side.y-27,side.z-6*c};
                lock({start,crown,bend,nape,tip},22,direction,.82f+.36f*d);
                if(!tied && !crop && i%2) {
                    V wind{nape.x-17+wave,-23+27*d,nape.z-7};
                    V flick{nape.x-37+wave,-62-19*d,nape.z-23};
                    lock({start,crown,side,wind,flick},16,direction,.86f+.43f*d);
                }
            }
        }
        for(int k:{-1,1}) {
            float s=float(k),part=leaf?0:21;
            for(int i=0;i<8;i++) {
                float t=i/7.f,d=next(),lift=d*9,wave=9*sinf(i*1.87f+s*.77f);
                V root{part*.8f,96+29*t,64-95*t};
                V arch{(44+19*t)*s,102+lift+wave+11*sinf(t*3.14f),73-125*t};
                V side{(86+lift)*s,72+wave,43-101*t};
                V lockEnd{(90+lift)*s,26+wave,34-96*t};
                V end{s*(85+8*d),-30-24*t,24-90*t};
                if(tied) {
                    lockEnd={s*(85+lift),40+wave,-50-35*t};
                    end={s*(low||leaf?77.f:19.f),low||leaf?-51.f:88.f,-117+wave};
                } else if(id==Watchwoman) end={s*(83+12*d),-151+wave,19-106*t};
                else if(!crop && i%2==0) end={s*(116+12*d),39+wave,-3-92*t};
                lock({root,arch,side,lockEnd,end},18,{s,.05f,.33f},.9f+.34f*d);
            }
            if(id!=Watchman) {
                lock({{part,83,81},{27*s,139,56},{53*s,136,-6},{79*s,92,-51},{56*s,52,-104}},
                     19,{s,.45f,.35f},1.09f);
                lock({{part,87,86},{23*s,147,52},{62*s,131,-9},{91*s,75,-63},{80*s,27,-91}},
                     2.5f,{s,.41f,.29f},1.32f,true);
            }
        }
        forelock(id,cut);
        if(leaf) braid();
        else if(id==Nightlady || (id==Watchman && cut==2)) bun(id==Nightlady);
        else if(tied) pony(low);
    }
    std::vector<V> posed;
    void draw(Color dye,float swing,float stride,float time) {
        posed.resize(vertices.size());
        for(size_t i=0;i<vertices.size();i++) {
            const Fiber& strand=vertices[i];
            V p=strand.point;
            if(strand.loose>0) {
                float t=time*3.75f+strand.along*4.1f+p.x*8.f;
                float f=strand.loose;
                p.x+=f*(.026f*swing+.009f*sinf(t));
                p.y+=f*stride*.025f;
                p.z-=f*(.083f*stride+.009f*cosf(t));
            }
            posed[i]=space(p);
        }
        for(auto i:indices) {
            const auto& h=vertices[i];
            rlNormal3f(h.seed,h.along,0);
            vert(posed[i],{-.38f,h.across},shade(dye,h.light));
        }
        rlNormal3f(0,0,1);
    }
};

void locks(const VisualActor& a,int id,int cut,bool fine,float swing,Color base) {
    if(id==Watchman) base=rgb(0x362329);
    if(id==Watchwoman) base=rgb(0x863c29);
    if(id==Nightlord) base=rgb(0xb7b4ca);
    if(id==Nightlady) base=rgb(0x2c2139);
    if(id==Dryad) base=rgb(0x174649);
    static HairMesh styles[5][3][2];
    HairMesh& hair=styles[id][cut][fine?1:0];
    if(hair.vertices.empty()) hair.build(id,cut,fine);
    unsigned dye=a.wear[WearHair].tint;
    hair.draw(dye?rgb(dye):base,swing,a.stride,clockTime+(a.id%23)*.121f);
}

} // namespace GothicHeads
