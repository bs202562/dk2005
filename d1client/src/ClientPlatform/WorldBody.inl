// The fourteen bind joints and independent material islands match
// tools/player_forms.py. Skins stay resident and are shared between actors.
// Draw only the visible islands. A removed item never leaves an invisible limb.
namespace Tailor {
enum Part { Neck, Linen, Drawers, UpperArm, Forearm, Thigh, Shin, Foot, Waistband,
    Jerkin, Cuirass, Sleeve, Cuff, Breeches, Chausses, Shank, Shoe, Sole,
    Gauntlet, Palm, Glove, Shoulder, KnitTrim, ShortTrim, Elbow, Knee, Beltline, PartCount };
enum Link { Root, Chest, ArmL,WristL,HandL,ThighL,CalfL,FootL,
                       ArmR,WristR,HandR,ThighR,CalfR,FootR, LinkCount };
struct Vertex {
    V bind,normal;
    U uv;
    unsigned char a,b;
    float weight;
};
struct Section {
    std::vector<Vertex> mesh;
    std::vector<unsigned short> index;
    std::vector<V> posed,normals;
};
struct FormMesh {
    Section layers[PartCount];
    float span=0;
    bool import(const Model& model) {
        static const std::array<std::string,LinkCount> names={"Root","Spine",
            "ArmL","WristL","HandL","ThighL","CalfL","FootL",
            "ArmR","WristR","HandR","ThighR","CalfR","FootR"};
        if(!model.skeleton.bones || model.skeleton.boneCount!=LinkCount) return false;
        unsigned char channel[LinkCount]={};
        for(int i=0;i<LinkCount;++i) {
            auto name=std::find(names.begin(),names.end(),model.skeleton.bones[i].name);
            if(name==names.end()) return false;
            channel[i]=(unsigned char)(name-names.begin());
        }
        for(int i=0;i<model.meshCount;++i) {
            const Mesh& m=model.meshes[i];
            if(!m.normals || !m.vertices || !m.texcoords || !m.boneIndices || !m.boneWeights ||
               m.vertexCount<=0 || m.triangleCount<=0) return false;
            int island=int(m.texcoords[0]);
            if(island<0 || island>=PartCount) return false;
            auto& s=layers[island];
            int first=int(s.mesh.size());
            if(m.vertexCount>65535-first) return false;
            for(int j=0;j<m.vertexCount;++j) {
                float u=m.texcoords[2*j]-island,v=m.texcoords[2*j+1];
                if(!(u>0 && u<1 && v>=0 && v<=1)) return false;
                const float* p=m.vertices+3*j;
                const float* n=m.normals+3*j;
                Vertex out{{p[0],p[1],p[2]},{n[0],n[1],n[2]},{u,v},0,0,0};
                float total=0;
                for(int k=0;k<4;++k) {
                    float w=m.boneWeights[j*4+k];
                    if(w<1e-6f) continue;
                    int b=m.boneIndices[j*4+k];
                    if(b>=LinkCount || out.weight>0) return false;
                    if(total>0) {out.b=channel[b];out.weight=w;}
                    else out.a=channel[b];
                    total+=w;
                }
                if(fabsf(total-1.f)>.002f) return false;
                s.mesh.push_back(out);
            }
            for(int j=0;j<m.triangleCount*3;++j) {
                int idx=m.indices?m.indices[j]:j;
                if(idx>=m.vertexCount) return false;
                s.index.push_back((unsigned short)(first+idx));
            }
            s.posed.resize(s.mesh.size());
            s.normals.resize(s.mesh.size());
        }
        for(const auto& s:layers) if(s.index.empty()) return false;
        // The shoulder cap is mirrored, symmetric and constant across cuts.
        float edge=0,inner=1;
        for(const auto& v:layers[Shoulder].mesh) {
            edge=std::max(edge,fabsf(v.bind.x));
            inner=std::min(inner,fabsf(v.bind.x));
        }
        span=(inner+edge)*.5f;
        return span>.143f && span<.235f;
    }
};
std::array<FormMesh,5> bodies;
void load() {
    const char* names[]={"watchman","watchwoman","nightlord","nightlady","dryad"};
    for(int i=0;i<5;i++) {
        const char* path=TextFormat("Data/World3D/%s.glb",names[i]);
        if(!FileExists(path)) path=TextFormat("../assets/World3D/%s.glb",names[i]);
        if(!FileExists(path)) continue;
        Model model=LoadModel(path);
        if(!bodies[i].import(model)) {
            TraceLog(LOG_WARNING,"Invalid body joints or garment sections in %s",names[i]);
            bodies[i]={};
        }
        UnloadModel(model);
    }
}
void release() { for(auto& b:bodies) b={}; }
bool complete() {
    for(const auto& b:bodies) if(b.span==0) return false;
    return true;
}
int bodyIndex(const Actor& a) {return a.kind==Ousters?4:2*int(a.kind)+int(a.female);}
Color blend(Color a,Color b,float t) {
    auto c=[&](int x,int y){return (unsigned char)(x+(y-x)*t+.5f);};
    return {c(a.r,b.r),c(a.g,b.g),c(a.b,b.b),255};
}
Color complexion(const Actor& a) {
    static const unsigned colors[]={0xe0a17e,0xf0b394,0xe2b7aa,0xe9c4bd,0xedaa82};
    Color skin=rgb(colors[bodyIndex(a)]);
    return a.skinTint?blend(skin,rgb(a.skinTint),.36f):skin;
}
// Independent dye, trim and accent for every equipped slot. A known addon
// frame is sufficient for the cut, even when the server omits its exact type.
struct Dye {
    int category=-1,type=-1,cut=0,tier=0,element=-1;
    Color cloth{},edge{},gem{},lining{};
    Dye(const Actor& a,int slot) {
        const auto& item=a.wear[slot];
        category=item.itemClass;
        if(category<0) return;
        auto e=WearCatalog::find(item);
        const unsigned colors[]={0x345a88,0x872543,0x198572};
        Color faction=rgb(colors[int(a.kind)]);
        cloth=faction;
        edge=rgb(a.kind==Vampire?0xd3c3ba:0xefbc65);
        gem=rgb(a.kind==Slayer?0x66cfff:a.kind==Vampire?0xf72758:0x58fdd3);
        if(e) {
            cut=e->cut;tier=e->tier;type=e->itemType;element=e->element;
            Color base=rgb(e->base);
            float weight=e->dyePercent>28?.19f:.07f;
            cloth=blend(base,faction,weight);
            edge=blend(rgb(e->trim),edge,.31f);
            gem=blend(rgb(e->accent),gem,.44f);
        }
        if(item.tint) cloth=blend(cloth,rgb(item.tint),.82f);
        edge=blend(edge,rgb(0xffebc7),.24f);
        lining=shade(cloth,.51f);
    }
    explicit operator bool() const {return category>=0;}
};
struct Ensemble {
    Dye coat,pants,boots,belt,gloves,main,off,shoulder,neck;
    bool vamp,leaf,parade,hard,shortSleeve;
    Color skin,linen,trousers;
    explicit Ensemble(const Actor& a):coat(a,WearCoat),pants(a,WearTrouser),boots(a,WearBoots),
        belt(a,WearBelt),gloves(a,WearGloves),main(a,WearRight),off(a,WearLeft),
        shoulder(a,WearShoulder),neck(a,WearNeck),vamp(a.kind==Vampire),leaf(a.kind==Ousters),
        // Keep the rare ceremonial cuts on the same articulated body.
        parade(coat && ((coat.category==11 && (coat.type==16 || coat.type==17)) ||
            (coat.category==33 && coat.type==18) || (coat.category==61 && coat.type==11))),
        hard(coat && (leaf?coat.cut==3:vamp?coat.cut==2 || coat.cut==4:coat.cut>=2 && coat.cut<=4)),
        shortSleeve(coat && ((leaf && !hard) || (vamp && coat.cut==1))),
        skin(complexion(a)),linen(rgb(leaf?0x1d564b:vamp?0x322237:0x343746)),
        trousers(rgb(leaf?0x23343d:vamp?0x251e2b:0x292731)) {}
};
struct Limb {
    V hip,knee,foot,shoulder,elbow,palm;
};
struct BodyPose {
    float hips,lean,twist;
    Limb side[2];
    Matrix joint[LinkCount];
    V chest(V p) const {return Vector3Transform(p,joint[Chest]);}
    static Matrix pivot(V p,V q,Matrix rotation) {
        V t=Vector3Subtract(q,Vector3Transform(p,rotation));
        rotation.m12=t.x;rotation.m13=t.y;rotation.m14=t.z;
        return rotation;
    }
    // Map bind endpoints onto the solved joints. Only the long axis stretches
    // for slopes and extreme action poses. Width and depth keep their volume.
    static Matrix bone(V bind,V start,V end,float length) {
        V axis=Vector3Subtract(start,end);
        float l=std::max(.001f,Vector3Length(axis));
        axis=Vector3Scale(axis,1/l);
        Matrix m=axis.y<-.9999f?MatrixRotateX(PI):
            QuaternionToMatrix(QuaternionFromVector3ToVector3({0,1,0},axis));
        m.m4*=l/length;m.m5*=l/length;m.m6*=l/length;
        return pivot(bind,start,m);
    }
    void solve(float span) {
        joint[Root]=MatrixTranslate(0,hips,0);
        joint[Chest]=pivot({0,.493f,0},{0,hips+.493f,lean},MatrixRotateXYZ({lean*1.28f,twist,0}));
        for(int k=0;k<2;++k) {
            auto& b=side[k];
            int i=k?1:-1,n=k?ArmR:ArmL;
            float x=i*span;
            joint[n]=bone({x,.493f,0},b.shoulder,b.elbow,.318f);
            joint[n+1]=bone({x,.175f,0},b.elbow,b.palm,.260f);
            V hand=Vector3Normalize(Vector3Subtract(b.palm,b.elbow));
            joint[n+2]=bone({x,-.085f,0},b.palm,Vector3Add(b.palm,Vector3Scale(hand,.11f)),.11f);
            x=.091f*i;
            joint[n+3]=bone({x,-.022f,0},b.hip,b.knee,.428f);
            joint[n+4]=bone({x,-.45f,0},b.knee,b.foot,.425f);
            joint[n+5]=pivot({x,-.875f,0},b.foot,MatrixRotateY(.128f*i));
        }
    }
    void surface(Section& s,Color c,int swatch=-1,bool metal=false,bool flesh=false) const {
        const bool lit=!depthPass && !outlinePass;
        const bool neutral=lit && swatch>=12 && textiles.id;
        const bool front=lit && swatch>=8 && swatch<12 && regalia.id && crests.id;
        const bool weave=lit && swatch>=0 && swatch<8 && (swatch<4?brocade.id:hems.id);
        for(size_t j=0;j<s.mesh.size();++j) {
            const auto& v=s.mesh[j];
            V p=Vector3Transform(v.bind,joint[v.a]);
            if(v.weight>0) p=mix(p,Vector3Transform(v.bind,joint[v.b]),v.weight);
            s.posed[j]=space(p);
            if(!lit) continue;
            auto normal=[&](const Matrix& m) {
                const V n=v.normal;
                return V{m.m0*n.x+m.m4*n.y+m.m8*n.z,
                         m.m1*n.x+m.m5*n.y+m.m9*n.z,
                         m.m2*n.x+m.m6*n.y+m.m10*n.z};
            };
            V n=normal(joint[v.a]);
            if(v.weight>0) n=mix(n,normal(joint[v.b]),v.weight);
            s.normals[j]=Vector3Subtract(space(n),space.at);
        }
        auto emit=[&](int idx,bool rear) {
            const auto& v=s.mesh[idx];
            U uv{flesh?-.32f:metal?-.715f:-.485f,1-v.uv.y};
            if(front || weave || neutral) {
                // A seam on each side lets the insignia wrap continuously
                // across the back, independent of the buttons on the front.
                float dx=(v.uv.x-.5f)/.96f;
                float u=front?.5f+.5f*sinf(dx*tau):.5f+asinf(sinf(dx*tau))/PI;
                float page=neutral?-45.f:front?(rear?-42.f:-39.f):swatch<4?-30.f:-33.f;
                float height=front?unit((v.uv.y-.022f)*1.13f):v.uv.y;
                int tile=neutral && rear?13:swatch;
                uv={page+.5f*(tile&1)+.008f+u*.484f,
                    .5f*((swatch/2)&1)+.008f+height*.484f};
            }
            const V n=s.normals[idx];
            rlNormal3f(n.x,n.y,n.z);
            vert(s.posed[idx],uv,c);
        };
        for(size_t t=0;t<s.index.size();t+=3) {
            auto idx=s.index.data()+t;
            bool rear=(front || neutral) && fabsf(s.mesh[idx[0]].uv.x+s.mesh[idx[1]].uv.x+
                                     s.mesh[idx[2]].uv.x-1.5f)>.72f;
            emit(idx[0],rear);emit(idx[1],rear);emit(idx[2],rear);emit(idx[2],rear);
        }
    }
    void draw(FormMesh& body,const Ensemble& e) const {
        auto put=[&](Part p,Color c,int paint=-1,bool metal=false,bool flesh=false){
            surface(body.layers[p],c,paint,metal,flesh);
        };
        auto skin=[&](Part p){put(p,e.skin,-1,false,true);};
        skin(Neck);
        if(!e.coat) {
            put(Linen,e.linen,12);put(KnitTrim,shade(e.linen,.47f));
        } else {
            int cut=e.coat.cut;
            bool officer=!e.vamp && !e.leaf && (cut==0 || cut==1 || cut==3);
            put(e.hard?Cuirass:Jerkin,e.coat.cloth,e.leaf?11:e.vamp?10:officer?8:9);
        }
        if((!e.coat && !e.vamp) || e.shortSleeve) {
            skin(UpperArm);skin(Shoulder);skin(Elbow);
            if(!e.gloves) skin(Forearm);
        } else {
            Color sleeve=e.coat?blend(e.coat.lining,e.coat.cloth,.42f):e.linen;
            put(Sleeve,sleeve,13);
            put(Shoulder,sleeve,13);
            if(!e.gloves) put(Cuff,e.coat?e.coat.cloth:e.linen,13);
            put(Elbow,sleeve);
        }
        if(e.gloves) {
            put(Gauntlet,e.gloves.cloth,-1,e.gloves.cut>=2);
            put(Glove,e.gloves.lining);
        } else skin(Palm);
        // Vampire coats are one-piece garments. The other inventories have
        // independent leg or boot slots. Keep the base under open skirts.
        if(e.pants || (e.vamp && e.coat)) {
            const auto& p=e.pants?e.pants:e.coat;
            Color breeches=blend(p.cloth,p.lining,e.vamp?.83f:.28f);
            put(Beltline,breeches,13);put(Breeches,breeches,p.cut==1?5:13);
            if(!e.boots) put(Chausses,p.cloth,-1,p.cut>=2);
            put(Knee,breeches,13);
        } else {
            put(Beltline,e.trousers,13);put(Breeches,e.trousers,13);
            put(Knee,e.trousers,13);
            if(!e.boots) put(Chausses,e.trousers,13);
        }
        if(e.boots) put(Shank,e.boots.cloth,-1,e.boots.cut>=2);
        put(Shoe,e.boots?e.boots.cloth:rgb(0x392a2a),-1,e.boots && e.boots.cut>=2);
        put(Sole,e.boots?e.boots.lining:rgb(0x18151c));
    }
};
} // namespace Tailor
