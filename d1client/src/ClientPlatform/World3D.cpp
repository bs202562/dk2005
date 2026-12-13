#include "World3D.h"
#include "WorldLabel.h"
#include "DisplayViewport.h"
#include "WalkMotion.h"
#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <array>
#include <unordered_map>

namespace World3D {
namespace {
using V = Vector3;
using U = Vector2;
using Id = unsigned;
constexpr int radius = 29, tileW = 48, tileH = 24, side = 64;
constexpr float tau = PI*2;
Scene scene;
Camera3D camera{};
RenderTexture2D output{}, sunMap{}, preview{};
DisplayViewport viewport;
int renderScale=0, hudScale=100, canvasWidth=0, canvasHeight=0;
std::vector<unsigned short> background;
bool pendingFrame=false;
U project(V point) {
    U pixel=GetWorldToScreenEx(point,camera,output.texture.width,output.texture.height);
    return {viewport.logicalX(pixel.x),viewport.logicalY(pixel.y)};
}
bool depthPass=false;
Shader lighting{};
Texture2D materials{}, pavement{};
bool enabled = true, ready = false;
float daylight=1, crowdLift=0;
float yaw = .65f, pitch = .46f, zoom = 7.35f, clockTime, previousTime;
int ox, oz;
Id target;
V player, focus;
WalkMotion motion;
unsigned tickId=0;
float tickAlpha=-1;
float yawGoal=yaw,pitchGoal=pitch,zoomGoal=zoom;
U sunCenter{},forward{};
float viewSlope=1;
bool visible(float x,float z,float margin) {
    if(depthPass) return true;
    float dx=x-camera.position.x,dz=z-camera.position.z;
    float depth=dx*forward.x+dz*forward.y;
    float lateral=fabsf(dx*forward.y-dz*forward.x);
    return depth>=-margin && lateral<viewSlope*std::max(0.f,depth)+margin+3.f;
}
std::vector<unsigned char> boundary;
std::array<int,side*side> atlas;
struct Soil { float moss=0,earth=0; };
std::array<Soil,side*side> soil;
std::unordered_map<unsigned, float> facing;
struct HitNumber { V at; float start; int change; };
std::vector<HitNumber> hits;
std::unordered_map<unsigned,int> previousHP;

float unit(float v) { return std::max(0.f, std::min(1.f,v)); }
float sq(float x) { return x*x; }
float distance2(float x,float z) { return sq(player.x-x)+sq(player.z-z); }
unsigned hash(unsigned n) {
    n ^= n >> 16; n *= 0x7feb352dU; n ^= n >> 15;
    n *= 0x846ca68bU; return n ^ (n >> 16);
}
float rand01(unsigned n) { return (hash(n)&65535)/65535.f; }
Color rgb(unsigned v, unsigned char a=255) {
    return { (unsigned char)(v>>16), (unsigned char)(v>>8), (unsigned char)v, a };
}
Color shade(Color c, float k) {
    const auto channel = [k](int v){return (unsigned char)std::min(255.f,v*k);};
    return {channel(c.r),channel(c.g),channel(c.b),c.a};
}
V mix(V a,V b,float t) { return Vector3Lerp(a,b,t); }
bool inside(int x,int z) { return x>=0 && z>=0 && x<scene.width && z<scene.height; }
const Tile& cell(int x,int z) { return scene.cells[z*scene.width+x]; }
// MAP has no elevation channel. Preserve a common datum for floor inlays,
// doors, wall sections, portal triggers, actor feet and mouse picking.
float heightAt(float,float) { return 0; }

const char* vs = R"(#version 330
in vec3 vertexPosition;
in vec2 vertexTexCoord;
in vec4 vertexColor;
uniform mat4 mvp;
uniform float pass;
uniform vec2 centre;
out vec3 pos;
out vec2 uv;
out vec4 tint;
void main() {
    pos=vertexPosition; uv=vertexTexCoord; tint=vertexColor;
    gl_Position=mvp*vec4(pos,1.);
    if(pass>0.) {
        vec2 ground=pos.xz+pos.y*vec2(.74,-.48);
        gl_Position=vec4((ground-centre)/14.,-pos.y/16.,1.);
    }
})";
const char* fs = R"(#version 330
in vec3 pos;
in vec2 uv;
in vec4 tint;
uniform sampler2D texture0;
uniform sampler2D heights;
uniform sampler2D portals;
uniform float mapGeometry;
uniform vec2 centre;
uniform float pass;
uniform vec2 lamps[8];
uniform vec3 eye;
uniform float night;
uniform vec4 climate;
uniform float timeOfWave;
uniform float daylight;
uniform vec3 player;
out vec4 color;
float brush(vec2 p) {
    vec2 f=fract(p),i=floor(p);
    f=f*f*(3.-2.*f);
    vec4 h=vec4(dot(i,vec2(1.,57.)))+vec4(0.,1.,57.,58.);
    vec4 n=fract(sin(h)*43758.54);
    return mix(mix(n.x,n.y,f.x),mix(n.z,n.w,f.x),f.y);
}
vec3 paintedGround(vec2 p,vec3 texel) {
    // Keep the source material boundaries, reduce high-frequency RGB565 noise.
    float broad=brush(p*.64), fleck=brush(p*vec2(4.6,7.1)+broad);
    float light=dot(texel,vec3(.27,.59,.14));
    float moss=smoothstep(.14,.8,tint.g+(broad-.5)*.57+(fleck-.5)*.13);
    float earth=smoothstep(.04,.83,tint.b+.14*(broad-.5));
    float water=smoothstep(.065,.21,min(texel.b,texel.g)-texel.r)*(1.-smoothstep(.47,.72,light));
    vec3 green=mix(vec3(.125,.315,.185),vec3(.65,.72,.31),broad*.78+fleck*.22);
    vec3 clay=mix(vec3(.48,.30,.19),vec3(.87,.68,.385),broad*.68+fleck*.32);
    vec3 grey=mix(vec3(.235,.286,.33),vec3(.63,.595,.49),light);
    // Staggered stone paving on the exposed roads. Break the courses into
    // worn patches so soil and grass remain legible along the edges.
    vec2 grid=p*vec2(1.73,2.62)+vec2(.1*fleck,.085*broad);
    grid.x+=.5*mod(floor(grid.y),2.);
    vec2 local=fract(grid);
    vec2 inset=min(local,1.-local)*vec2(1.,.69);
    float edge=min(inset.x,inset.y);
    float worn=brush(floor(grid)*1.39);
    float mortar=1.-smoothstep(.004,.036,edge);
    float bevel=smoothstep(.015,.045,edge)*(1.-smoothstep(.043,.089,edge));
    float pave=(1.-smoothstep(.11,.7,moss))*smoothstep(.24,.64,broad+.16*fleck+.24*worn)*(1.-smoothstep(7.,15.,length(p-eye.xz)));
    vec3 stone=mix(grey,clay,earth*.79);
    stone*=1.+pave*(.27*(worn-.5)-.4*mortar+.19*bevel);
    float indoors=climate.x;
    stone=mix(stone,vec3(.33,.37,.405)*(.81+.74*light+.16*worn-.23*mortar+.09*bevel),indoors*.83);
    stone=mix(stone,vec3(.59,.76,.81)*(.6+.64*light+.24*fleck),climate.y*.74);
    stone=mix(stone,clay,climate.z*.44);
    green=mix(green,vec3(.16,.56,.33)*(.73+.65*broad),climate.w*.72);
    vec3 ground=mix(stone,green,moss*(1.-indoors)*(1.-climate.y));
    if(water>.01) {
        float rip=brush(p*vec2(1.6,5.3)+vec2(timeOfWave*.37,timeOfWave*.1));
        vec3 bay=mix(vec3(.045,.32,.48),vec3(.125,.81,.73),broad*.55+rip*.45);
        bay+=vec3(.44,.56,.54)*smoothstep(.79,.87,rip);
        ground=mix(ground,bay,water);
    }
    ground*=.79+.36*light+.22*(fleck-.5)+.15*(broad-.5);
    // Restore dark joints, path borders and high contrast painted markings.
    float detail=abs(light-dot(ground,vec3(.27,.59,.14)));
    return mix(ground,texel,clamp(.22+light*.58+detail*.19,.22,.92));
}
void main() {
    // Compute derivatives for the complete fragment quad before alpha cutout.
    vec3 normal=cross(dFdx(pos),dFdy(pos));
    vec3 n=normal*inversesqrt(max(dot(normal,normal),1e-22));
    // The MAP image is sometimes a single strip across an entire arch.
    // Preserve its lintel and open only the actual MIP transfer cells.
    if(mapGeometry>.5 && pos.y>.03 && pos.y<2.65) {
        ivec2 cell=ivec2(floor(pos.xz+.5));
        if(all(greaterThanEqual(cell,ivec2(0))) && all(lessThan(cell,textureSize(portals,0))) &&
           texelFetch(portals,cell,0).r>.5) discard;
    }
    bool source=uv.x>3.5;
    bool facade=uv.x>5.5;
    vec4 art=vec4(1.);
    if(source) {
        art=texture(texture0,uv-vec2(facade?6.:4.,0.));
        if(art.a<.45) discard;
        art.rgb=clamp(art.rgb/art.a,0.,1.);
    }
    if(pass>0.) {
        float y=clamp((pos.y+2.)/18.,0.,1.)*255.;
        color=vec4(floor(y)/255.,fract(y),0.,1.);
        return;
    }
    vec3 view=eye-pos;
    float d=length(view);
    if(mapGeometry>.5 && pos.y>.1) {
        vec2 line=eye.xz-player.xz;
        float t=dot(pos.xz-player.xz,line)/max(.01,dot(line,line));
        if(t>-.035 && t<1.1 && pos.y>.13) {
            float lateral=length((pos.xz-player.xz)-t*line);
            if(lateral<.88+1.12*t) discard;
        }
    }
    float key=max(0.,dot(n,normalize(vec3(-.56,.78,.35))));
    float rim=pow(max(0.,1.-abs(dot(n,normalize(view)))),3.);
    vec2 shadowUV=(pos.xz+pos.y*vec2(.74,-.48)-centre)/28.+.5;
    float shade=0.;
    if(max(abs(shadowUV.x-.5),abs(shadowUV.y-.5))<.49) {
        for(int i=-1;i<=1;i++) for(int j=-1;j<=1;j++) {
            vec2 value=texture(heights,shadowUV+vec2(i,j)*.00088).rg;
            float blocker=18.*dot(value,vec2(1.,1./255.))-2.;
            shade+=smoothstep(.035,.115,blocker-pos.y)/9.;
        }
        shade*=1.-smoothstep(.39,.49,max(abs(shadowUV.x-.5),abs(shadowUV.y-.5)));
    }
    vec3 light=vec3(.55,.61,.72)+vec3(.75,.57,.34)*key*(1.-.81*shade)+.12*n.y;
    light*=mix(vec3(.48,.62,.93),vec3(1.),daylight);
    for(int i=0;i<8;i++) {
        vec2 delta=lamps[i]-pos.xz;
        float att=max(0.,1.-dot(delta,delta)*.072);
        light+=vec3(1.38,.78,.28)*att*att*(1.-.74*daylight)*max(.1,1.-.2*abs(pos.y-1.));
    }
    bool terrain=uv.x>1.5 && !source;
    vec3 texel=source?art.rgb:texture(texture0,terrain?uv-vec2(2.,0.):uv).rgb;
    if(source) {
        // Retain painted motifs in the stonework and signs. Lift dark
        // RGB565 values, tint highlights ochre and recesses blue slate.
        float l=dot(texel,vec3(.27,.59,.14));
        vec3 albedo=pow(texel,vec3(.69));
        float q=dot(albedo,vec3(.27,.59,.14));
        albedo=mix(vec3(q),albedo,1.46);
        vec3 pigment=mix(vec3(.14,.21,.26),vec3(.98,.74,.44),smoothstep(.06,.48,l));
        texel=mix(albedo,pigment,facade?.34:.19);
        if(facade && tint.b<.8) {
            float row=pos.y*2.62;
            vec2 grid=vec2((pos.x+sign(n.x*n.z)*-pos.z)*.84+.5*mod(floor(row),2.),row);
            vec2 edge=abs(fract(grid)-.5);
            float brick=brush(floor(grid)*2.8);
            float joint=smoothstep(.43,.5,max(edge.y,edge.x));
            vec3 block=mix(vec3(.265,.29,.345),vec3(.86,.56,.31),.32+brick*.52-.25*climate.x);
            block*=.85+.28*brick-.33*joint;
            texel=mix(texel,block,tint.r<.8?.79:.37);
        }
        texel*=.96+.08*brush(pos.xz*3.+pos.y);
    }
    if(terrain) texel=paintedGround(pos.xz,texel);
    vec3 base=texel*(source?vec3(1.):terrain?tint.rrr:tint.rgb);
    vec3 lit=base*light+rim*vec3(.095,.12,.16);
    if (uv.x < -1.5) lit=tint.rgb;
    float fog=smoothstep(7.,33.,d);
    vec3 mist=mix(vec3(.47,.625,.64),vec3(.95,.75,.52),smoothstep(1.,13.,pos.y));
    vec3 haze=mix(vec3(.102,.16,.29),vec3(.42,.53,.61),daylight);
    mist=mix(vec3(.102,.16,.29),mist,daylight);
    haze=mix(haze,vec3(.106,.143,.204),climate.x);
    mist=mix(mist,vec3(.21,.235,.31),climate.x);
    float vignette=smoothstep(9.,24.,d);
    float localLight=1.-smoothstep(0.,3.5,length(player.xz-pos.xz));
    lit+=vec3(.13,.115,.11)*(1.-daylight)*localLight;
    vec3 scene=mix(lit,mist,fog*.8);
    scene=mix(scene,vec3(.97,.75,.48),.085*daylight*vignette);
    scene=mix(scene,haze,smoothstep(19.,27.,d));
    float shadow=1.-smoothstep(2.,7.,length(pos.xz-player.xz))*night;
    color=vec4(scene*shadow,tint.a);
})";

// Procedural, seamless masonry, slate, timber and hammered metal swatches.
Texture2D makeMaterials() {
    constexpr int size=256;
    std::vector<Color> pixels(size*size*4);
    for (int y=0;y<size;y++) for (int x=0;x<size;x++) {
        int row=y/32, u=(x+32*(row%2))%64, v=y%32;
        float grit=(rand01(y*size+x)-.5f)*.16f;
        float stone=.76f+rand01(row*17+((x+32*(row%2))%256)/64)*.19f;
        int seam=std::min(std::min(u,63-u),std::min(v,31-v));
        int i=y*size*2+x;
        pixels[i]=shade(WHITE,grit+(seam<=1?.42f:seam==2?1.f:stone));
        pixels[i+size]=shade(WHITE,grit*.6f+(v<3||u<2?.34f:.64f+.31f*(v/31.f)));
        pixels[i+size*size*2]=shade(WHITE,.78f+grit+.09f*sinf(x*.86f+sinf(y*.074f)*2));
        pixels[i+size*size*2+size]=shade(WHITE,.94f+grit*.6f);
    }
    Image im{pixels.data(),512,512,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
    Texture2D tex=LoadTextureFromImage(im);
    GenTextureMipmaps(&tex);
    SetTextureFilter(tex,TEXTURE_FILTER_TRILINEAR);
    return tex;
}
enum Finish { Stone, Slate, Wood, Plain, Lit };
struct Space {
    V at{};
    float c=1,s=0,scale=1;
    V operator()(V p) const {
        return {at.x+(p.x*c+p.z*s)*scale,at.y+p.y*scale,at.z+(p.z*c-p.x*s)*scale};
    }
} space;
void place(V at={},float a=0,float scale=1) { space={at,cosf(a),sinf(a),scale}; }
void vert(V p,U uv,Color color) {
    rlColor4ub(color.r,color.g,color.b,color.a);
    rlTexCoord2f(uv.x,uv.y);
    rlVertex3f(p.x,p.y,p.z);
}
void face(V a,V b,V c,V d, Color col,Finish finish=Plain) {
    float u=finish==Lit?-2.f:(finish%2)*.5f+.002f, v=(finish/2)*.5f+.002f;
    vert(space(a),{u,v},col); vert(space(b),{u+.496f,v},col);
    vert(space(c),{u+.496f,v+.496f},col); vert(space(d),{u,v+.496f},col);
}
void box(V p,V size,Color col,Finish f=Plain) {
    float x=size.x*.5f,y=size.y*.5f,z=size.z*.5f;
    V a{p.x-x,p.y-y,p.z-z},b{p.x+x,a.y,a.z},c{b.x,a.y,p.z+z},d{a.x,a.y,c.z};
    V e{a.x,p.y+y,a.z},g{b.x,e.y,c.z},h{a.x,e.y,c.z},j{b.x,e.y,a.z};
    face(d,c,g,h,col,f);face(b,a,e,j,col,f);
    face(a,d,h,e,col,f);face(c,b,j,g,col,f);
    face(e,h,g,j,col,f);face(a,b,c,d,col,f);
}
// Tapered segments share a local basis, so bends preserve limb thickness.
void shaft(V a,V b,float r,float end,Color col,int sides=7,Finish f=Plain,float flat=1) {
    V axis=Vector3Normalize(Vector3Subtract(b,a));
    V right=Vector3Normalize(Vector3CrossProduct(axis,fabsf(axis.z)<.94f?V{0,0,1}:V{1,0,0}));
    V front=Vector3Scale(Vector3CrossProduct(axis,right),flat);
    V last{},cap{};
    for(int i=0;i<=sides;i++) {
        float t=tau*i/sides;
        V n=Vector3Add(Vector3Scale(right,cosf(t)),Vector3Scale(front,sinf(t)));
        V lo=Vector3Add(a,Vector3Scale(n,r)),hi=Vector3Add(b,Vector3Scale(n,end));
        if(i) {
            face(last,lo,hi,cap,col,f);
            if(end>0) face(cap,hi,b,b,col,f);
            if(r>0) face(a,a,lo,last,col,f);
        }
        last=lo;cap=hi;
    }
}
void band(float x,float z,float y,float r,Color c,float width=.04f,float span=tau,float start=0) {
    auto point=[&](float a,float radius)->V {return {x+sinf(a)*radius,y,z+cosf(a)*radius};};
    for(int i=0;i<36;i++) {
        float a=start+span*i/36,b=start+span*(i+1)/36;
        face(point(a,r),point(b,r),point(b,r-width),point(a,r-width),c,Lit);
    }
}
void shadow(float x,float z,float w,float d) {
    if(depthPass) return;
    const float h=heightAt(x,z);
    for(int j=1;j<=3;j++) {
        auto point=[&](float a)->V {
            float u=x+cosf(a)*w*(.4f+j*.2f),v=z+sinf(a)*d*(.4f+j*.2f);
            return {u,heightAt(u,v)+.014f+j*.004f,v};
        };
        for(int i=0;i<14;i++) {
            V center{x,h+.014f+j*.004f,z};
            face(center,point(i*tau/14),point((i+1)*tau/14),center,rgb(0x090b1c,58),Lit);
        }
    }
}
bool obscures(float x,float z,float w,float d);
#include "WorldGrove.inl"
#include "WorldKit.inl"
#include "WorldArchitecture.inl"
#include "WorldLayout.inl"
#include "WorldAtmosphere.inl"
#include "WorldActors.inl"
#include "WorldSpells.inl"

void drawGround() {
    // Toroidal cache: walking by one sector only uploads the leading strip.
    const int x0=std::max(0,ox-radius),z0=std::max(0,oz-radius);
    const int x1=std::min(scene.width,ox+radius+1),z1=std::min(scene.height,oz+radius+1);
    for(int z=z0;z<z1;z++) for(int x=x0;x<x1;x++) {
        int index=(z%side)*side+x%side,id=cell(x,z).image;
        if(atlas[index]==id) continue;
        std::array<unsigned short,tileW*tileH> pixels{};
        if(!scene.tilePixels || !scene.tilePixels(id,pixels.data()))
            pixels.fill(0x5328);
        int sr=0,sg=0,sb=0;
        for(int i=0;i<tileW*tileH;i+=7) {
            unsigned c=pixels[i];
            sr+=2*(c>>11); sg+=(c>>5)&63; sb+=2*(c&31);
        }
        const float sampleCount=(tileW*tileH+6)/7;
        soil[index]={unit(((sg-sr)/sampleCount-1.f)*.38f)*unit(((sg-sb)/sampleCount-.75f)*.42f),
                     unit((sr-sb)/sampleCount*.22f)};
        // Average small patches before upload. One pass per new cell.
        for(int j=0;j<tileH;j+=2) for(int i=0;i<tileW;i+=3) {
            int base=j*tileW+i,red=0,green=0,blue=0;
            for(int k:{0,1,2,tileW,tileW+1,tileW+2}) {
                unsigned c=pixels[base+k];
                red+=c>>11; green+=(c>>5)&63; blue+=c&31;
            }
            for(int k:{0,1,2,tileW,tileW+1,tileW+2}) {
                unsigned c=pixels[base+k];
                pixels[base+k]=(red+2*(c>>11)+4)/8<<11 |
                    (green+2*((c>>5)&63)+4)/8<<5 | (blue+2*(c&31)+4)/8;
            }
        }
        Rectangle dest{float(x%side*tileW),float(z%side*tileH),float(tileW),float(tileH)};
        UpdateTextureRec(pavement,dest,pixels.data());
        atlas[index]=id;
    }
    rlSetTexture(pavement.id);
    rlBegin(RL_QUADS);
    for(int z=z0;z<z1;z++) for(int x=x0;x<x1;x++) {
        if(!visible(x,z,2.f)) continue;
        bool voidTile=cell(x,z).image==65535 && (cell(x,z).block&2) && !scene.objects.empty();
        float l=x-.5f,t=z-.5f;
        float u=2.f+float(x%side)/side,v=float(z%side)/side;
        constexpr float du=1.f/side,px=.5f/(side*tileW),py=.5f/(side*tileH);
        auto corner=[&](float a,float b,float s,float q){
            int i=int(a+.5f),j=int(b+.5f);
            float ao=1,grass=0,dirt=0;
            for(int m=i-1;m<=i;m++) for(int n=j-1;n<=j;n++) {
                if(!inside(m,n)) continue;
                if(cell(m,n).block&2) ao-=.12f;
                const auto& material=soil[(n%side)*side+m%side];
                grass+=material.moss; dirt+=material.earth;
            }
            if(voidTile) {vert({a,0,b},{-2.f,0},rgb(0x141c2b));return;}
            vert({a,heightAt(a,b),b},{s,q},{(unsigned char)(255*ao),
                (unsigned char)(63*grass),(unsigned char)(63*dirt),255});
        };
        corner(l+1,t,u+du-px,v+py);corner(l,t,u+px,v+py);
        corner(l,t+1,u+px,v+du-py);corner(l+1,t+1,u+du-px,v+du-py);
    }
    rlEnd();
    rlSetTexture(0);
}
void drawActors(float dt) {
    scene.markers.clear();
    bool found=false;
    for(auto& a:scene.actors) {
        if(distance2(a.x,a.z)>sq(22)) continue;
        bool prop=a.kind>=Loot;
        V root{a.x,heightAt(a.x,a.z),a.z};
        float goal=(a.direction-2)*PI/4;
        auto it=facing.emplace(a.id,goal).first;
        float& turn=it->second;
        turn+=remainderf(goal-turn,tau)*(1-expf(-dt*18));
        if(prop) {
            place(root);
            if(a.kind==Loot) {
                box({0,.14f,0},{.41f,.29f,.28f},rgb(0x7a4a28),Wood);
                box({0,.19f,0},{.43f,.055f,.31f},rgb(0xffd267),Lit);
                shaft({0,.29f,0},{0,.74f,0},.025f,0,rgb(0xffedbb),4,Lit);
            } else {
                Color rag=rgb(0x643547), leather=rgb(0x382937), bone=rgb(0xbba48b);
                shaft({-.19f,.11f,0},{.29f,.16f,0},.12f,.18f,rag);
                shaft({-.11f,.12f,0},{-.04f,.12f,0},.137f,.14f,leather);
                shaft({.30f,.14f,0},{.54f,.13f,0},.125f,.10f,bone);
                for(int i:{-1,1}) {
                    shaft({-.16f,.10f,i*.056f},{-.51f,.09f,i*.13f},.076f,.052f,leather);
                    shaft({.22f,.14f,i*.13f},{-.06f,.08f,i*.26f},.075f,.046f,rag);
                    box({-.09f,.08f,i*.26f},{.088f,.09f,.09f},bone);
                    box({.425f,.252f,i*.049f},{.05f,.028f,.034f},leather);
                }
            }
        } else if(&a==&scene.actors.front()) {
            Actor visual=a;
            visual.x=player.x; visual.z=player.z;
            if(visual.pose==Run || visual.pose==Rest) visual.pose=motion.weight>.025f?Run:Rest;
            figure(visual,turn,dt,true);
        } else figure(a,turn,dt,false);
        if(depthPass || &a==&scene.actors.front()) continue;
        if(a.id==target && !prop && a.pose!=Fall) found=true;
        float depth=Vector3DotProduct(Vector3Subtract(root,camera.position),
            Vector3Normalize(Vector3Subtract(camera.target,camera.position)));
        if(depth<.2f) continue;
        auto foot=project(root);
        if(prop) {
            // Project the footprint too. At steep angles the vertical span
            // alone shrinks to a few pixels while the body remains wide.
            float x=a.kind==Loot?.25f:.56f, z=a.kind==Loot?.20f:.30f;
            float left=foot.x,right=left,top=foot.y,bottom=top;
            for(int i:{-1,1}) for(int j:{-1,1}) for(int k:{0,1}) {
                V p={root.x+i*x,root.y+k*(a.kind==Loot?.64f:.32f),root.z+j*z};
                auto s=project(p);
                left=std::min(left,s.x); right=std::max(right,s.x);
                top=std::min(top,s.y); bottom=std::max(bottom,s.y);
            }
            scene.markers.push_back({a.id,a.kind,int((left+right)*.5f),int(top),int(bottom),
                                     std::max(7,int((right-left)*.5f)+1),depth});
            continue;
        }
        root.y+=a.wolf?1.18f:a.bat?1.64f:1.83f+(a.flying?.5f:0);
        auto head=project(root);
        int w=std::max(7,int(foot.y-head.y)/4);
        if(head.x<viewport.logicalX(0)-w || head.x>viewport.logicalX(output.texture.width)+w ||
           foot.y<viewport.logicalY(0) || head.y>=viewport.logicalY(output.texture.height)) continue;
        scene.markers.push_back({a.id,a.kind,int(head.x),int(head.y),int(foot.y),w,depth});
    }
    if(!depthPass && !found) target=0;
    if(facing.size()>2048) facing.clear();
}
void drawSolids(float dt) {
    rlSetTexture(materials.id);
    rlBegin(RL_QUADS);
    const int r=depthPass?19:radius;
    for(int z=oz-r;z<=oz+r;z++) for(int x=ox-r;x<=ox+r;x++)
        if(inside(x,z) && visible(x,z,2.5f) && distance2(x,z)<sq(r)) scenery(x,z);
    rlEnd();
    rlDrawRenderBatchActive();
    int maskSlot=6;
    rlActiveTextureSlot(maskSlot);
    rlEnableTexture(portalMask.id);
    rlActiveTextureSlot(0);
    SetShaderValue(lighting,GetShaderLocation(lighting,"portals"),&maskSlot,SHADER_UNIFORM_INT);
    float on=1.f;
    SetShaderValue(lighting,GetShaderLocation(lighting,"mapGeometry"),&on,SHADER_UNIFORM_FLOAT);
    rlSetTexture(materials.id);
    rlBegin(RL_QUADS);
    drawLayout();
    rlEnd();
    rlDrawRenderBatchActive();
    on=0;
    SetShaderValue(lighting,GetShaderLocation(lighting,"mapGeometry"),&on,SHADER_UNIFORM_FLOAT);
    rlActiveTextureSlot(maskSlot);
    rlDisableTexture();
    rlActiveTextureSlot(0);
    if(!depthPass) {
        rlSetTexture(materials.id);
        rlBegin(RL_QUADS);
        drawActors(dt);
        particles();
        rlEnd();
    }
    rlSetTexture(0);
}
void renderLightMap() {
    // Cache the static world shadow in world space. Actors retain contact shadows.
    if(ready && sunMap.id && distance2(sunCenter.x,sunCenter.y)<9.f) return;
    if(!sunMap.id) sunMap=LoadRenderTexture(1024,1024);
    if(!sunMap.id) return;
    depthPass=true;
    BeginTextureMode(sunMap);
    ClearBackground(BLACK);
    BeginMode3D(camera);
    BeginShaderMode(lighting);
    float pass=1;
    sunCenter={float(ox),float(oz)};
    SetShaderValue(lighting,GetShaderLocation(lighting,"pass"),&pass,SHADER_UNIFORM_FLOAT);
    SetShaderValue(lighting,GetShaderLocation(lighting,"centre"),&sunCenter,SHADER_UNIFORM_VEC2);
    rlDisableBackfaceCulling();
    drawSolids(0);
    EndShaderMode();
    rlEnableBackfaceCulling();
    EndMode3D();
    EndTextureMode();
    depthPass=false;
}
std::unordered_map<std::string,Texture2D> labels;
void clearLabels() {
    for(const auto& pair:labels) if(pair.second.id) UnloadTexture(pair.second);
    labels.clear();
}
void nameplate(const std::string& text,float x,float y,float height,float limit,Color ink) {
    if(text.empty()) return;
    auto it=labels.try_emplace(text,Texture2D{});
    auto& tex=it.first->second;
    if(it.second) {
        int w,h;
        std::vector<unsigned char> mask;
        if(RasterizeName(text,w,h,mask)) {
            tex=LoadTextureFromImage({mask.data(),w,h,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8});
            SetTextureFilter(tex,TEXTURE_FILTER_BILINEAR);
        }
    }
    if(!tex.id) return;
    float width=std::min(limit,height*tex.width/tex.height);
    Rectangle src{0,0,float(tex.width),float(tex.height)};
    DrawTexturePro(tex,src,{x-width*.5f+1,y+1,width,height},{},0,BLACK);
    DrawTexturePro(tex,src,{x-width*.5f,y,width,height},{},0,ink);
}
void bars() {
    if(labels.size()>512) clearLabels();
    const int width=canvasWidth;
    std::unordered_map<unsigned,int> hp;
    for(const auto& a:scene.actors) {
        if(a.kind>=Loot || a.hp<0) continue;
        hp.emplace(a.id,a.hp);
        auto old=previousHP.find(a.id);
        if(old!=previousHP.end() && old->second!=a.hp && hits.size()<64)
            hits.push_back({{a.x,heightAt(a.x,a.z)+1.83f,a.z},clockTime,a.hp-old->second});
        if(!target || target!=a.id) continue;
        const int left=width/2-102;
        DrawRectangle(left,32,204,51,rgb(0x110e12,222));
        DrawRectangleLines(left,32,204,51,rgb(0xc79c63));
        nameplate(a.name,width*.5f,34,18,184,rgb(0xffdf9e));
        DrawRectangle(left+7,54,190,8,rgb(0x512728));
        DrawRectangleGradientV(left+7,54,int(190*unit(a.health)),8,rgb(0xde7246),rgb(0x9e2435));
        const char* label=TextFormat("%d HP    |    R   /   SPACE",a.hp);
        DrawText(label,width/2-MeasureText(label,10)/2,67,10,rgb(0xffdea1));
    }
    if(scene.autoRun) {
        const int x=width/2,y=canvasHeight-216;
        DrawRectangle(x-65,y,130,23,rgb(0x101620,212));
        // GBK, matching the original client string table.
        nameplate("\xd7\xd4\xb6\xaf\xc5\xdc\xb2\xbd  Esc",float(x),y+1.f,20,116,rgb(0xffdd94));
    }
    const Actor& hero=scene.actors.front();
    bool casting=hero.pose==Cast || hero.pose==Drain;
    if(casting || scene.cooldownMs || !scene.selectedName.empty()) {
        const int x=width/2-97,y=canvasHeight-167;
        Color hue=elementColor(casting?hero.element:scene.selectedElement);
        DrawRectangle(x,y,194,29,rgb(0x101620,219));
        DrawRectangleLines(x,y,194,29,rgb(0xa88554));
        float fill=casting?unit(hero.progress):scene.durationMs?
            1.f-unit(float(scene.cooldownMs)/scene.durationMs):1.f;
        if(!casting && !scene.cooldownMs && !scene.skillReady) {
            fill=0;
            nameplate("\xb2\xbb\xbf\xc9\xd3\xc3",x+167.f,y+3.f,15,40,rgb(0xff886f));
        }
        DrawRectangle(x+3,y+21,188,5,rgb(0x31262c));
        DrawRectangle(x+3,y+21,int(fill*188),5,hue);
        DrawText("SPACE",x+7,y+6,10,rgb(0xffdc9a));
        nameplate(scene.selectedName,width*.5f,y+1.f,19,94,rgb(0xffebc4));
        if(scene.cooldownMs) {
            const char* time=scene.cooldownMs>=600000?TextFormat("%um",(scene.cooldownMs+59999)/60000):
                TextFormat("%.1fs",std::ceil(scene.cooldownMs*.01f)*.1f);
            DrawText(time,x+188-MeasureText(time,10),y+6,10,WHITE);
        }
    }
    previousHP.swap(hp);
    hits.erase(std::remove_if(hits.begin(),hits.end(),[](const HitNumber& hit){
        return clockTime-hit.start>1.1f;
    }),hits.end());
    for(const auto& hit:hits) {
        auto p=project(hit.at);
        float t=clockTime-hit.start;
        const char* text=TextFormat("%+d",hit.change);
        int x=int(p.x)-MeasureText(text,20)/2,y=int(p.y-16-t*57);
        DrawText(text,x+1,y+1,20,BLACK);
        DrawText(text,x,y,20,hit.change>0?rgb(0x78efab):rgb(0xffcd61));
    }
    for(auto& mark:scene.markers) {
        auto it=std::find_if(scene.actors.begin(),scene.actors.end(),[&](const Actor& a){ return a.id==mark.id; });
        if(it==scene.actors.end() || it->pose==Fall) continue;
        if(mark.kind>=Loot) {
            nameplate(it->name,float(mark.x),mark.top-19.f,18,156,rgb(0xffda8c));
            continue;
        }
        bool locked=mark.id==target && target;
        nameplate(it->name,float(mark.x),mark.top-27.f,18,144,
            rgb(locked || mark.kind==Citizen?0xffdc86:0xfaf3df));
        if(locked) {
            float x=float(mark.x),y=float(mark.top)-29;
            DrawTriangle({x-6,y-8},{x,y},{x+6,y-8},rgb(0xffbd4a));
            DrawRectangleLines(mark.x-24,mark.top-9,48,9,rgb(0xffca72));
        }
        Color col=rgb(mark.kind==Beast?0xda5340:mark.kind==Citizen?0xf7cc72:0x42cca6);
        DrawRectangle(mark.x-22,mark.top-7,44,5,rgb(0x211a24));
        DrawRectangle(mark.x-21,mark.top-6,int(unit(it->health)*42),3,col);
    }
}
} // namespace

void ConfigureDisplay(int resolutionPercent,int hudPercent) {
    renderScale=resolutionPercent;
    hudScale=hudPercent;
}
Frame ConsumeFrame(int width,int height) {
    if(!pendingFrame) return {};
    pendingFrame=false;
    if(width!=canvasWidth || height!=canvasHeight) return {};
    return {output.texture.id,output.texture.width,output.texture.height,background.data()};
}
Scene& Current() { return scene; }
void SetTick(unsigned tick,float fraction) {
    tickId=tick;
    tickAlpha=unit(fraction);
}
bool Enabled() { return enabled; }
void Toggle() { enabled=!enabled; Invalidate(); }
void Invalidate() {
    pendingFrame=false;
    ready=false;
    scene=Scene{};
    target=0;
    crowdLift=0;
    atlas.fill(-1);
    releaseLayout();
    boundary.clear();
    facing.clear();
    missiles.clear();
    clearLabels();
    motion={};
    previousHP.clear(); hits.clear();
}
void Shutdown() {
    Invalidate();
    if(output.id) UnloadRenderTexture(output);
    if(sunMap.id) UnloadRenderTexture(sunMap);
    sunMap={};
    if(preview.id) UnloadRenderTexture(preview);
    preview={}; background.clear();
    if(pavement.id) UnloadTexture(pavement);
    if(materials.id) UnloadTexture(materials);
    if(lighting.id) UnloadShader(lighting);
    kitLoaded=false;
    for(auto& mesh:kit) mesh.clear();
    output={};pavement={};materials={};lighting={};
}
void Orbit(float dx,float dy) {
    yawGoal=remainderf(yawGoal-dx*.008f,tau);
    pitchGoal=std::min(1.29f,std::max(.07f,pitchGoal+dy*.007f));
}
void Zoom(int steps) { zoomGoal=std::min(14.f,std::max(3.15f,zoomGoal-steps*.74f)); }
void Direction(int right,int forward,int& dx,int& dz) {
    float len=sqrtf(float(right*right+forward*forward));
    dx=dz=0;
    if(len>0) {
        dx=int(roundf((right*cosf(yaw)-forward*sinf(yaw))/len));
        dz=int(roundf((-forward*cosf(yaw)-right*sinf(yaw))/len));
    }
}
bool Ground(int screenX,int screenY,int& x,int& z) {
    if(!ready) return false;
    auto ray=GetScreenToWorldRayEx({viewport.pixelX(screenX),viewport.pixelY(screenY)},camera,output.texture.width,output.texture.height);
    auto pos=[&](float t){return Vector3Add(ray.position,Vector3Scale(ray.direction,t));};
    for(float t=.1f;t<40;t+=.1f) {
        V p=pos(t);
        if(p.y>heightAt(p.x,p.z)) continue;
        float lo=t-.1f,hi=t;
        for(int i=0;i<9;i++) {
            float m=(hi+lo)*.5f;
            p=pos(m);
            if(p.y>heightAt(p.x,p.z)) lo=m; else hi=m;
        }
        x=int(roundf(p.x)); z=int(roundf(p.z));
        return inside(x,z) && distance2(x,z)<=sq(21);
    }
    return false;
}
const Marker* Pick(int x,int y) {
    const Marker* best=nullptr;
    for(auto& m:scene.markers)
        if(abs(m.x-x)<=m.halfWidth && y>=m.top-8 && y<=m.bottom+3 && (!best || m.depth<best->depth)) best=&m;
    return best;
}
const Actor* NearestInteraction() {
    const Actor* best=nullptr;
    float nearest=9.01f;
    for(const auto& a:scene.actors) {
        if(a.kind!=Citizen && a.kind!=Loot && a.kind!=Remains) continue;
        if(a.pose==Fall || a.emptyCorpse) continue;
        const auto& self=scene.actors.front();
        float d=sq(a.x-self.x)+sq(a.z-self.z);
        if(d>=nearest) continue;
        nearest=d;
        best=&a;
    }
    return best;
}
unsigned LockedTarget() { return target; }
void SetTarget(unsigned id) { target=id; }
unsigned CycleTarget(bool reverse) {
    std::vector<std::pair<float,unsigned>> list;
    for(auto& m:scene.markers) if(m.kind==Beast) {
        for(auto& a:scene.actors) if(a.id==m.id && a.pose!=Fall && a.health>0)
            list.emplace_back(distance2(a.x,a.z),a.id);
    }
    std::sort(list.begin(),list.end());
    if(reverse) std::reverse(list.begin(),list.end());
    auto it=std::find_if(list.begin(),list.end(),[](const std::pair<float,unsigned>& v){return v.second==target;});
    if(it==list.end() || ++it==list.end()) it=list.begin();
    return target=it==list.end()?0:it->second;
}
bool Draw(unsigned short* dest,int pitchBytes,int uiW,int uiH) {
    pendingFrame=false;
    if(!enabled || !dest || uiW<=0 || uiH<=0 || pitchBytes<uiW*2 ||
        scene.actors.empty() || scene.cells.size()!=size_t(scene.width)*scene.height || scene.cells.empty()) return false;
    canvasWidth=uiW; canvasHeight=uiH;
    int width=renderScale?GetScreenWidth()*renderScale/100:uiW;
    int height=renderScale?GetScreenHeight()*renderScale/100:uiH;
    if(width<1 || height<1) return false;
    viewport=DisplayViewport::fit(width,height,uiW,uiH,hudScale);
    if(!materials.id) {
        lighting=LoadShaderFromMemory(vs,fs);
        materials=makeMaterials();
        Image im{nullptr,side*tileW,side*tileH,1,PIXELFORMAT_UNCOMPRESSED_R5G6B5};
        pavement=LoadTextureFromImage(im);
        SetTextureFilter(pavement,TEXTURE_FILTER_BILINEAR);
        atlas.fill(-1);
    }
    if(output.texture.width!=width || output.texture.height!=height) {
        if(output.id) UnloadRenderTexture(output);
        output=LoadRenderTexture(width,height);
        if(output.id) SetTextureFilter(output.texture,TEXTURE_FILTER_BILINEAR);
    }
    if(!output.id || !pavement.id || !lighting.id) return false;
    loadKit();
    if(boundary.empty()) buildLayout();
    clockTime=float(GetTime());
    float dt=unit(clockTime-previousTime); previousTime=clockTime;
    const Actor& local=scene.actors.front();
    float follow=ready ? 1-expf(-dt*26.f) : 1.f;
    yaw=remainderf(yaw+remainderf(yawGoal-yaw,tau)*follow,tau);
    pitch+=(pitchGoal-pitch)*follow;
    zoom+=(zoomGoal-zoom)*follow;
    motion.update(local.x,local.z,dt,local.pose==Run || local.pose==Rest,tickId,tickAlpha);
    player={motion.x,heightAt(motion.x,motion.z),motion.z};
    ox=int(roundf(player.x));oz=int(roundf(player.z));
    focus=(!ready || Vector3DistanceSqr(focus,player)>4)?player:mix(focus,player,1-expf(-dt*9));
    focus.x=player.x; focus.z=player.z;
    camera.target={focus.x,focus.y+.53f,focus.z};
    // Raise the view gradually in melee so the avatar stays visible.
    int nearby=0;
    for(const auto& a:scene.actors)
        if(a.kind==Beast && a.pose!=Fall && distance2(a.x,a.z)<sq(2.3f)) ++nearby;
    float wanted=unit((nearby-1)*.5f);
    crowdLift+=(wanted-crowdLift)*(1-expf(-dt*(wanted>crowdLift?4.f:1.5f)));
    float angle=pitch+crowdLift*std::max(0.f,.92f-pitch);
    float range=zoom+crowdLift*std::max(0.f,7.5f-zoom);
    camera.position=Vector3Add(camera.target,{range*sinf(yaw)*cosf(angle),range*sinf(angle),range*cosf(yaw)*cosf(angle)});
    camera.up={0,1,0};camera.fovy=50;camera.projection=CAMERA_PERSPECTIVE;
    forward={-sinf(yaw),-cosf(yaw)};
    viewSlope=.48f*width/height/std::max(.22f,cosf(angle));
    daylight=unit(.5f+.36f*(6.f-fabsf(scene.hour-12.f)));
    daylight=daylight*daylight*(3-2*daylight);
    renderLightMap();
    BeginTextureMode(output);
    ClearBackground(scene.dark?BLACK:rgb(0x6b879c));
    if(!scene.dark) {
        if(climate.x>.5f) ClearBackground(rgb(0x1b2434));
        else sky(width,height);
    }
    BeginMode3D(camera);
    BeginShaderMode(lighting);
    float pass=0;
    SetShaderValue(lighting,GetShaderLocation(lighting,"pass"),&pass,SHADER_UNIFORM_FLOAT);
    // Slot 5 is outside rlgl's four auxiliary slots. It remains bound across
    // batch flushes on dense maps.
    int slot=5;
    rlActiveTextureSlot(slot);
    rlEnableTexture(sunMap.texture.id);
    rlActiveTextureSlot(0);
    SetShaderValue(lighting,GetShaderLocation(lighting,"heights"),&slot,SHADER_UNIFORM_INT);
    std::array<U,8> lamps;
    lamps.fill({-999,-999});
    // Choose nearest lights independent of object iteration order.
    std::array<float,8> distances;
    distances.fill(sq(16));
    auto lightAt=[&](float x,float z) {
        float d=distance2(x,z);
        if(d>=distances.back()) return;
        size_t i=distances.size()-1;
        while(i && d<distances[i-1]) {
            distances[i]=distances[i-1];lamps[i]=lamps[i-1];--i;
        }
        lamps[i]={x,z};distances[i]=d;
    };
    for(const auto& o:mapLights) lightAt(o.x,o.y);
    SetShaderValueV(lighting,GetShaderLocation(lighting,"lamps[0]"),lamps.data(),SHADER_UNIFORM_VEC2,8);
    SetShaderValue(lighting,GetShaderLocation(lighting,"timeOfWave"),&clockTime,SHADER_UNIFORM_FLOAT);
    SetShaderValue(lighting,GetShaderLocation(lighting,"climate"),&climate,SHADER_UNIFORM_VEC4);
    float night=scene.dark?1.f:0.f;
    SetShaderValue(lighting,GetShaderLocation(lighting,"player"),&player,SHADER_UNIFORM_VEC3);
    SetShaderValue(lighting,GetShaderLocation(lighting,"daylight"),&daylight,SHADER_UNIFORM_FLOAT);
    SetShaderValue(lighting,GetShaderLocation(lighting,"eye"),&camera.position,SHADER_UNIFORM_VEC3);
    SetShaderValue(lighting,GetShaderLocation(lighting,"night"),&night,SHADER_UNIFORM_FLOAT);
    rlDisableBackfaceCulling();
    drawGround();
    drawSolids(dt);
    EndShaderMode();
    rlActiveTextureSlot(slot);
    rlDisableTexture();
    rlActiveTextureSlot(0);
    drawSpellFX();
    rlEnableBackfaceCulling();
    EndMode3D();
    BeginMode2D({{viewport.x,viewport.y},{},0,viewport.scale});
    bars();
    EndMode2D();
    EndTextureMode();
    // Legacy panels blend directly into the 565 scene. Read just the central
    // canvas and keep its untouched pixels for the final GPU composite.
    Texture2D srcTexture=output.texture;
    if(renderScale) {
        if(preview.texture.width!=uiW || preview.texture.height!=uiH) {
            if(preview.id) UnloadRenderTexture(preview);
            preview=LoadRenderTexture(uiW,uiH);
        }
        if(!preview.id) return false;
        BeginTextureMode(preview);
        DrawTexturePro(output.texture,{viewport.x,viewport.y,uiW*viewport.scale,-uiH*viewport.scale},
                       {0,0,float(uiW),float(uiH)},{},0,WHITE);
        EndTextureMode();
        srcTexture=preview.texture;
        background.resize(size_t(uiW)*uiH);
    }
    auto pixels=static_cast<Color*>(rlReadTexturePixels(srcTexture.id,uiW,uiH,srcTexture.format));
    if(!pixels) return false;
    for(int y=0;y<uiH;y++) {
        auto row=dest+y*(pitchBytes/2);
        auto src=pixels+(uiH-1-y)*uiW;
        for(int x=0;x<uiW;x++) {
            Color c=src[x];
            row[x]=(c.r>>3)<<11 | (c.g>>2)<<5 | (c.b>>3);
        }
        if(renderScale) std::copy_n(row,uiW,background.data()+uiW*y);
    }
    MemFree(pixels);
    pendingFrame=renderScale!=0;
    // Optional local frame trace for movement tests. No names or account data.
    static FILE* trace=std::getenv("DK_WORLD_PROFILE")?
        std::fopen("../build/world-regression/walk.csv","w"):nullptr;
    if(trace) {
        static unsigned frames=0;
        std::fprintf(trace,"%.6f,%.3f,%.3f,%.4f,%.4f,%.3f,%d\n",
            clockTime,local.x,local.z,player.x,player.z,(GetTime()-clockTime)*1000,int(local.pose));
        if(++frames%60==0) std::fflush(trace);
    }
    return ready=true;
}
}
