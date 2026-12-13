// Pose the six Blender joints in belt space with bind-relative transforms.
// Vertex positions are already in the bind coordinate system. Joint names,
// rather than exporter order, determine the deformation.
enum Joint { Belt,Spine,MantleFold,Hem,LeftWing,RightWing,JointCount };
struct TailoredVertex {
    V point;
    int a,b;
    float blend;
    U embroidery;
};
struct Garment {
    struct Triangle {int a,b,c; Color dye;};
    std::vector<TailoredVertex> vertices;
    std::vector<Triangle> facets;
    std::vector<V> posed;
    int paintedFaces=0;
    bool import(Model m) {
        if(!m.skeleton.bones || m.skeleton.boneCount!=JointCount) return false;
        const std::array<std::string,JointCount> names={"Belt","Spine","Mantle","Hem","Left","Right"};
        int channel[JointCount];
        for(int i=0;i<JointCount;i++) {
            auto it=std::find(names.begin(),names.end(),m.skeleton.bones[i].name);
            if(it==names.end()) return false;
            channel[i]=int(it-names.begin());
        }
        for(int j=0;j<m.meshCount;j++) {
            Mesh& mesh=m.meshes[j];
            if(!mesh.vertices || !mesh.boneIndices || !mesh.boneWeights || !m.meshMaterial) return false;
            Color c=m.materials[m.meshMaterial[j]].maps[MATERIAL_MAP_ALBEDO].color;
            auto tone=[](unsigned char v){return (unsigned char)roundf(powf(v/255.f,1/2.2f)*255);};
            Color dye{tone(c.r),tone(c.g),tone(c.b),255};
            int first=int(vertices.size());
            for(int i=0;i<mesh.vertexCount;i++) {
                int joints[2]={},count=0;
                float second=0;
                for(int k=0;k<4;k++) {
                    float weight=mesh.boneWeights[i*4+k];
                    if(weight<.00001f) continue;
                    int id=mesh.boneIndices[i*4+k];
                    if(count>=2 || id>=JointCount) return false;
                    if(count) second=weight;
                    joints[count++]=channel[id];
                }
                if(count==0) return false;
                float* p=mesh.vertices+i*3;
                U uv{};
                if(mesh.texcoords) uv={mesh.texcoords[i*2],mesh.texcoords[i*2+1]};
                vertices.push_back({{p[0],p[1],p[2]},joints[0],joints[1],second,uv});
            }
            auto index=[&](int k){ return first+(mesh.indices?mesh.indices[k]:k); };
            for(int i=0;i<mesh.triangleCount*3;i+=3) {
                int a=index(i),b=index(i+1),c=index(i+2);
                // UV zero is plain dye. Only a whole triangle can carry an
                // emblem, otherwise interpolation would cross material codes.
                int marks=(vertices[a].embroidery.x>0)+(vertices[b].embroidery.x>0)+(vertices[c].embroidery.x>0);
                if(marks && marks!=3) return false;
                paintedFaces+=marks==3;
                facets.push_back({a,b,c,dye});
            }
        }
        posed.resize(vertices.size());
        return !facets.empty();
    }
    bool draw(float hips,float lean,float swing,float stride,float cast,float attack,float cycle,float gait,unsigned tint) {
        if(facets.empty()) return false;
        float wind=sinf(clockTime*2.65f+cycle*.17f);
        float twist=swing*.14f+attack*.235f;
        float breathing=.055f*wind;
        float beat=.12f*wind+.27f*cast+.14f*stride*cosf(gait);
        auto transform=[](V anchor,V shift,V rotation) {
            Matrix m=MatrixRotateXYZ(rotation);
            V t=Vector3Subtract(Vector3Add(anchor,shift),Vector3Transform(anchor,m));
            m.m12=t.x;m.m13=t.y;m.m14=t.z;
            return m;
        };
        Matrix bones[JointCount];
        bones[Belt]=MatrixRotateY(-swing*.08f);
        bones[Spine]=transform({0,.13f,0},{0,0,lean*.31f},{lean*1.15f,twist,swing*.037f});
        bones[MantleFold]=transform({0,.44f,-.19f},{0,0,lean*.36f},
            {.07f+stride*.27f+breathing,twist*.57f,swing*.094f});
        bones[Hem]=transform({0,.44f,-.19f},{.043f*wind,0,0},
            {.087f+stride*.49f+.091f*wind+cast*.165f,-.064f*wind,swing*.1f});
        for(int i:{-1,1}) {
            Matrix flap=transform({i*.14f,.39f,-.29f},{},{.08f*cast,i*(beat+.14f),i*beat*.76f});
            bones[i<0?LeftWing:RightWing]=MatrixMultiply(flap,bones[Spine]);
        }
        for(size_t i=0;i<vertices.size();i++) {
            const auto& v=vertices[i];
            V p=Vector3Transform(v.point,bones[v.a]);
            if(v.blend>0) p=mix(p,Vector3Transform(v.point,bones[v.b]),v.blend);
            if(v.a==MantleFold || v.b==Hem || v.a==Hem || v.b==MantleFold) {
                // A travelling wave lags the shoulder motion. The same
                // rest coordinates animate the trim and the cloth beneath.
                float free=unit((.44f-v.point.y)*1.02f);
                float ripple=sinf(clockTime*4.f-4.8f*free+v.point.x*6.4f);
                p.z+=free*free*(.027f+stride*.054f)*ripple;
                p.x+=free*free*.026f*sinf(cycle*1.36f+v.point.y*4.f);
            }
            p.y+=hips;
            posed[i]=space(p);
        }
        for(const auto& t:facets) {
            Color pigment=t.dye;
            if(tint && std::max({pigment.r,pigment.g,pigment.b})<215) {
                float value=std::max({pigment.r,pigment.g,pigment.b})/170.f;
                Color dye=shade(rgb(tint),value);
                pigment=ColorLerp(pigment,dye,.81f);
            }
            const auto put=[&](int idx){
                auto& v=vertices[idx];
                float h=unit((v.point.y+.61f)*.791f);
                // This batch computes normals from derivatives. Reuse the
                // spare attribute for material strokes locked to the bind pose.
                rlNormal3f(v.point.x,v.point.y,v.point.z);
                auto uv=v.embroidery;
                if(sigils.id && uv.x>0) vert(posed[idx],{uv.x-24.f,uv.y},WHITE);
                else vert(posed[idx],{-.71f,h},pigment);
            };
            put(t.a);put(t.b);put(t.c);put(t.c);
        }
        rlNormal3f(0,0,1);
        return true;
    }
};
std::array<Garment,3> garments;
void loadGarments() {
    const char* names[]={"dawnwatch","vesper","iris"};
    for(int i=0;i<3;++i) {
        const char* file=TextFormat("Data/World3D/%s.glb",names[i]);
        if(!FileExists(file)) file=TextFormat("../assets/World3D/%s.glb",names[i]);
        if(!FileExists(file)) continue;
        Model m=LoadModel(file);
        if(!garments[i].import(m)) garments[i]={};
        UnloadModel(m);
    }
}
