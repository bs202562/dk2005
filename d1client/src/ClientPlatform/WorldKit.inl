// Blender exports Y-up glTF. Bake its flat material colours once. Static kit
// pieces then use the same fog, lighting and draw batches as the terrain.
struct Facet { V a,b,c; Color tint; Finish finish; };
std::array<std::vector<Facet>,KitCount> kit;
bool kitLoaded=false;
void loadKit() {
    if(kitLoaded) return;
    kitLoaded=true;
    loadGarments();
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
            for(int k=0;k<mesh.triangleCount*3;k+=3)
                kit[i].push_back({vertex(k),vertex(k+1),vertex(k+2),albedo,c.r>240 && c.g>130?Lit:Plain});
        }
        UnloadModel(asset);
    }
}
bool model(Kit type) {
    bool portrait=(type>=Warden && type<=Ghoul) || type==Rebecca;
    for(const auto& f:kit[type]) {
        if(portrait && f.finish!=Lit) {
            U uv={-.3f,0};
            vert(space(f.a),uv,f.tint);vert(space(f.b),uv,f.tint);
            vert(space(f.c),uv,f.tint);vert(space(f.c),uv,f.tint);
        } else face(f.a,f.b,f.c,f.c,f.tint,f.finish);
    }
    return !kit[type].empty();
}
