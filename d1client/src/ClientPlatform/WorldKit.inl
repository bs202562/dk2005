// Blender exports Y-up glTF. Bake its flat material colours once. Static kit
// pieces then use the same fog, lighting and draw batches as the terrain.
// tools/heads.py writes one label per triangle into the first UV channel.
// The first five labels reconstruct the original NPC portrait. The others
// are alternate haircuts and the second vampire face within the same GLB.
enum class HeadRegion : unsigned char { Face, Skin, Jewel, Hair, Fixed, Crop, Tied, AltFace, AltSkin, AltFixed };
struct Facet { V a,b,c; Color tint; Finish finish; HeadRegion region; };
std::array<std::vector<Facet>,KitCount> kit;
std::array<bool,KitCount> layeredPortrait;
bool kitLoaded=false;
void loadKit() {
    if(kitLoaded) return;
    kitLoaded=true;
    layeredPortrait.fill(false);
    const char* names[]={"avenue_lamp","hydrant","pine","ember","ash","barricade","belfry","cloister",
        "warden","ranger","nocturne","verdant","ghoul","mantle","rebecca"};
    static_assert(sizeof(names)/sizeof(names[0])==KitCount,"Missing Blender model");
    std::array<unsigned char,256> srgb{};
    for(int i=0;i<256;i++) srgb[i]=(unsigned char)roundf(255.f*powf(i/255.f,1.f/2.2f));
    for(int i=0;i<KitCount;i++) {
        const char* path=TextFormat("Data/World3D/%s.glb",names[i]);
        if(!FileExists(path)) path=TextFormat("../assets/World3D/%s.glb",names[i]);
        if(!FileExists(path)) continue;
        Model asset=LoadModel(path);
        for(int j=0;j<asset.meshCount;j++) {
            Mesh& mesh=asset.meshes[j];
            if(!mesh.vertices || !asset.meshMaterial || !asset.materials) continue;
            Color c=asset.materials[asset.meshMaterial[j]].maps[MATERIAL_MAP_ALBEDO].color;
            Color albedo{srgb[c.r],srgb[c.g],srgb[c.b],255};
            auto vertex=[&](int k)->V {
                int index=(mesh.indices?mesh.indices[k]:k)*3;
                return {mesh.vertices[index],mesh.vertices[index+1],mesh.vertices[index+2]};
            };
            for(int k=0;k<mesh.triangleCount*3;k+=3) {
                HeadRegion region=HeadRegion::Face;
                if(i>=Warden && i<=Verdant && mesh.texcoords) {
                    int index=mesh.indices?mesh.indices[k]:k;
                    float tag=mesh.texcoords[2*index]*16.f;
                    if(tag>=0 && tag<=int(HeadRegion::AltFixed)) region=HeadRegion(int(tag+.5f));
                    if(region==HeadRegion::Hair) layeredPortrait[i]=true;
                }
                kit[i].push_back({vertex(k),vertex(k+1),vertex(k+2),albedo,c.r>240 && c.g>130?Lit:Plain,region});
            }
        }
        UnloadModel(asset);
    }
}
bool model(Kit type) {
    bool portrait=(type>=Warden && type<=Ghoul) || type==Rebecca;
    for(const auto& f:kit[type]) {
        if(f.region>HeadRegion::Fixed) continue;
        if(portrait && f.finish!=Lit) {
            U uv={-.3f,0};
            vert(space(f.a),uv,f.tint);vert(space(f.b),uv,f.tint);
            vert(space(f.c),uv,f.tint);vert(space(f.c),uv,f.tint);
        } else face(f.a,f.b,f.c,f.c,f.tint,f.finish);
    }
    return !kit[type].empty();
}
