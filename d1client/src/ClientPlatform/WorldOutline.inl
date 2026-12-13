// Use a sampleable depth attachment instead of the default renderbuffer.
// UnloadRenderTexture queries and releases either type on resize/shutdown.
RenderTexture2D depthScene(int w,int h) {
    RenderTexture2D target{};
    target.id=rlLoadFramebuffer();
    if(!target.id) return {};
    rlEnableFramebuffer(target.id);
    constexpr int fmt=PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
    target.texture={rlLoadTexture(nullptr,w,h,fmt,1),w,h,1,fmt};
    target.depth={rlLoadTextureDepth(w,h,false),w,h,1,0};
    rlFramebufferAttach(target.id,target.texture.id,RL_ATTACHMENT_COLOR_CHANNEL0,RL_ATTACHMENT_TEXTURE2D,0);
    rlFramebufferAttach(target.id,target.depth.id,RL_ATTACHMENT_DEPTH,RL_ATTACHMENT_TEXTURE2D,0);
    bool ready=target.texture.id && target.depth.id && rlFramebufferComplete(target.id);
    rlDisableFramebuffer();
    if(ready) return target;
    UnloadRenderTexture(target);
    return {};
}
const char* silhouetteSource=R"(#version 330
uniform sampler2D sceneDepth;
out vec4 color;
void main() {
    float depth=texelFetch(sceneDepth,ivec2(gl_FragCoord.xy),0).r;
    // Ignore minor contact intersections at the soles and the
    // animated accessories attached immediately in front of the body.
    float bias=max(.0000008,.017*(1.-gl_FragCoord.z));
    color=vec4(1.,float(gl_FragCoord.z>depth+bias),0.,1.);
})";

void renderHeroMask(const Actor& hero,float dt) {
    if(!heroMask.id) return;
    BeginTextureMode(heroMask);
    ClearBackground(BLACK);
    BeginMode3D(camera);
    BeginShaderMode(silhouetteShader);
    // rlgl clears the auxiliary samplers after each batch. A dedicated
    // slot also covers complex garments that span more than one batch.
    int slot=5;
    rlActiveTextureSlot(slot);
    rlEnableTexture(rawScene.depth.id);
    rlActiveTextureSlot(0);
    SetShaderValue(silhouetteShader,GetShaderLocation(silhouetteShader,"sceneDepth"),&slot,SHADER_UNIFORM_INT);
    rlDisableBackfaceCulling();
    outlinePass=actorBatch=true;
    rlBegin(RL_QUADS);
    auto it=facing.find(hero.id);
    drawLocal(hero,it==facing.end()?(hero.direction-2)*PI/4:it->second,dt);
    rlEnd();
    outlinePass=actorBatch=false;
    rlNormal3f(0,0,1);
    EndShaderMode();
    rlActiveTextureSlot(slot);
    rlDisableTexture();
    rlActiveTextureSlot(0);
    rlEnableBackfaceCulling();
    EndMode3D();
    EndTextureMode();
}
