#include "World3D.h"
#include "WearCatalog.h"
#include "WorldLabel.h"
#include "DisplayViewport.h"
#include "WorldPlates.h"
#include "ActorMotion.h"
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
#include "WorldFilter.inl"
RenderTexture2D output{}, sunMap{}, actorDepth{}, preview{}, rawScene{}, heroMask{};
Shader silhouetteShader{};
Shader edgeFilter{};
DisplayViewport viewport;
int renderScale=0, hudScale=100, canvasWidth=0, canvasHeight=0;
std::vector<unsigned short> background;
bool pendingFrame=false;
U project(V point) {
    U pixel=GetWorldToScreenEx(point,camera,output.texture.width,output.texture.height);
    return {viewport.logicalX(pixel.x),viewport.logicalY(pixel.y)};
}
bool depthPass=false, actorBatch=false, outlinePass=false;
Shader lighting{};
Texture2D materials{}, pavement{},heath{},canopy{},reliquary{},glimmer{},highlands{},escarpment{},winter{},lodge{};
Texture2D tracery{},bower{},sigils{},avenue{},brocade{},hems{},visages{},regalia{},crests{},textiles{};
Texture2D paintSheet(const char* name) {
    const char* path=TextFormat("Data/World3D/%s.png",name);
    if(!FileExists(path)) path=TextFormat("../assets/World3D/%s.png",name);
    if(!FileExists(path)) return {};
    Texture2D t=LoadTexture(path);
    if(t.id) {
        GenTextureMipmaps(&t);
        SetTextureFilter(t,TEXTURE_FILTER_TRILINEAR);
    }
    return t;
}
bool enabled = true, ready = false;
float daylight=1, crowdLift=0, wallLift=0;
float yaw = .65f, pitch = .693f, zoom = 7.95f, clockTime, previousTime;
int ox, oz;
Id target;
V player, focus;
ActorPresentation poses;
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
#include "WorldTerrain.inl"

const char* vs = R"(#version 330
in vec3 vertexPosition;
in vec2 vertexTexCoord;
in vec4 vertexColor;
in vec3 vertexNormal;
out vec3 bindPoint;
uniform mat4 mvp;
uniform float pass;
uniform vec2 centre;
out vec3 pos;
out vec2 uv;
out vec4 tint;
void main() {
    bindPoint=vertexNormal;
    pos=vertexPosition; uv=vertexTexCoord; tint=vertexColor;
    gl_Position=mvp*vec4(pos,1.);
    if(pass>0.) {
        vec2 ground=pos.xz+pos.y*vec2(.74,-.48);
        gl_Position=vec4((ground-centre)/14.,-pos.y/16.,1.);
    }
})";
const char* fs = R"(#version 330
in vec3 bindPoint;
in vec3 pos;
in vec2 uv;
in vec4 tint;
uniform sampler2D texture0;
uniform sampler2D heights;
uniform sampler2D silhouettes;
uniform float movingShade;
uniform sampler2D portals;
uniform sampler2D contactMap;
uniform sampler2D mountain;
uniform vec4 skyline;
uniform vec3 skyTint;
uniform vec2 extent;
uniform float mapGeometry;
uniform vec2 centre;
uniform float pass;
uniform vec2 lamps[8];
uniform int sparkCount;
uniform vec3 sparks[4];
uniform vec3 colors[4];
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
)"
#include "WorldSurfaces.inl"
#include "WorldRealms.inl"
#include "WorldPigment.inl"
R"(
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
    bool fabric=uv.x< -28.;
    bool street=!fabric && uv.x< -25.;
    bool crest=!street && !fabric && uv.x< -22.;
    bool plant=uv.x> -22. && uv.x< -19.5;
    vec4 spray=vec4(1.);
    if(plant) {
        spray=texture(bower,uv+vec2(21.,0.));
        if(spray.a<.45) discard;
    }
    if(pass>0.) {
        float y=clamp((pos.y+2.)/18.,0.,1.)*255.;
        color=vec4(floor(y)/255.,fract(y),0.,1.);
        return;
    }
    vec3 view=eye-pos;
    float d=length(view);
    bool terrain=uv.x>1.5 && !source;
    if(terrain && n.y<0.) n=-n;
    // Only the skinned islands carry interpolated world normals. Other meshes
    // use the same attribute for grain coordinates or strand parameters.
    bool skinNormal=abs(uv.x+.32)<.005 || abs(uv.x+.485)<.002 || abs(uv.x+.715)<.002;
    if((skinNormal || (fabric && (uv.x< -37. || uv.x> -31.))) && dot(bindPoint,bindPoint)>.01)
        n=normalize(bindPoint);
    float key=max(0.,dot(n,normalize(vec3(-.65,.8,.52))));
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
    // Animated silhouettes share the static projection. Only
    // ground and scenery receive this layer, so thin cloth cannot self-shadow.
    if(movingShade>0. && (terrain || source || (uv.x< -3.5 && !crest))) {
        vec2 a=(pos.xz+pos.y*vec2(.74,-.48)-centre)/28.+.5;
        float range=max(abs(a.x-.5),abs(a.y-.5));
        if(range<.43) {
            float cover=0.;
            for(int i=-1;i<=1;i++) for(int j=-1;j<=1;j++) {
                vec2 depth=texture(silhouettes,a+vec2(i,j)/512.).rg;
                float y=18.*dot(depth,vec2(1.,1./255.))-2.;
                cover+=smoothstep(.012,.085,y-pos.y)/9.;
            }
            shade=max(shade,cover*movingShade*(1.-smoothstep(.33,.43,range)));
        }
    }
    vec3 light=vec3(.55,.61,.72)+vec3(.75,.57,.34)*key*(1.-.81*shade)+.12*n.y;
    light*=mix(vec3(.48,.62,.93),vec3(1.),daylight);
    if(region==MINE || region==GROTTO || region==HALL || region==CRYPT)
        light*=region==HALL?vec3(.89,.85,.86):vec3(.68,.78,.94);
    if(region==CATACOMB) light*=vec3(.575,.689,.858);
    vec3 fireGlow=vec3(0.);
    for(int i=0;i<8;i++) {
        vec2 delta=lamps[i]-pos.xz;
        float att=max(0.,1.-dot(delta,delta)*(region==CATACOMB?.059:.072));
        if(region==CATACOMB && att>0.) {
            float flicker=sin(timeOfWave*6.3+lamps[i].x)+.47*sin(timeOfWave*9.72+lamps[i].y);
            vec3 toFlame=vec3(-delta.x,1.85-pos.y,-delta.y);
            float direct=clamp(dot(n,toFlame)*inversesqrt(.09+dot(toFlame,toFlame)),0.,1.);
            float falloff=1.-smoothstep(.5,3.47,abs(toFlame.y));
            float wrap=(.24+.76*direct)*falloff;
            fireGlow+=vec3(1.12,.506,.151)*(.97+.079*flicker)*att*att*wrap;
            continue;
        }
        light+=vec3(1.38,.78,.28)*att*att*(1.-(.74-.39*climate.x)*daylight)*max(.1,1.-.2*abs(pos.y-1.));
    }
    light+=fireGlow/(1.+.61*fireGlow.r);
    for(int i=0;i<sparkCount;i++) {
        vec3 delta=pos-sparks[i];
        float att=max(0.,1.-dot(delta,delta)*.27);
        light+=colors[i]*(att*att);
    }
    vec3 texel=art.rgb;
    if(!source && uv.x> -1.5) texel=texture(texture0,terrain?uv-vec2(2.,0.):uv).rgb;
    bool heraldry=uv.x< -10.5;
    bool surface=uv.x< -3.5 && !heraldry;
    if(surface && painted!=0) {
        texel=finishPaint(-uv.x,n,tint.rgb);
        if(uv.x< -9.5 && pos.y>-.42 && (region==GLACIER || region==MINE)) {
            vec3 top=paintedGround(pos.xz,vec3(.89,.94,.95));
            texel=mix(texel,.86*top,smoothstep(-.42,-.015,pos.y));
        }
    }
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
            if(painted!=0) {
                vec3 rock=panel(heath,vec2(1.),wallUV(pos,n)*vec2(.28,.43));
                block=rock*mix(vec3(.98,1.,1.04),vec3(.71,.85,1.04),climate.x);
            }
            texel=mix(texel,block,tint.r<.8?.86:.48);
        }
        texel*=.96+.08*brush(pos.xz*3.+pos.y);
        if(!facade && tint.r<.75 && region!=0) {
            texel=realmInlay(pos.xz,art.rgb,tint.r);
        } else if(!facade && tint.b<.95) {
            vec2 street=vec2(pos.x+pos.z,pos.x-pos.z)*.707107;
            vec3 paver=masonry(street*vec2(2.,3.85),vec3(.31,.252,.231),vec3(.698,.587,.448),.92);
            if(tint.b<.3) paver=masonry(street*vec2(1.,3.85),vec3(.38,.37,.355),vec3(.72,.687,.62),.28);
            if(painted!=0) paver=tint.b<.3 ?
                panel(heath,vec2(1.),street*vec2(.35,.56))*.88 :
                panel(heath,vec2(0.,1.),street*.21)*vec3(1.23,1.13,1.01);
            texel=mix(paver,texel,.14);
        }
    }
    if(terrain) texel=paintedGround(pos.xz,texel);
    vec3 base=texel*(source || (surface && painted!=0)?vec3(1.):terrain?tint.rrr:tint.rgb);
    vec3 lit=base*light+rim*vec3(.095,.12,.16);
    if(terrain) lit=base*light*(1.01-.13*shade)+vec3(.024,.029,.035)*rim;
    if(uv.x>-.145 && uv.x<-.055) {
        // Crystal facets retain their world orientation as the camera turns.
        vec3 v=normalize(view);
        vec3 h=normalize(v+vec3(-.56,.79,.34));
        float glint=pow(abs(dot(n,h)),23.);
        float reflectance=pow(1.-clamp(abs(dot(n,v)),0.,1.),2.);
        float frost=brush(pos.xz*14.+pos.y*7.);
        lit=tint.rgb*(.58+.57*key+.34*uv.y+.17*frost);
        lit+=vec3(.31,.64,.78)*(reflectance*.68+.81*glint+.13*uv.y);
    }
    if(uv.x<-.46 && uv.x>-.5) {
        // A wash below each ridge, small strokes along each local panel,
        // warm direct light and a cool rim on dark hides and layered cloth.
        vec2 grain=bindPoint.xy+bindPoint.z*vec2(.67,.51);
        float ridge=mix(.76,1.08,smoothstep(0.,1.,uv.y));
        float brushwork=.89+.17*brush(grain*vec2(18.,52.))+.085*brush(grain*92.);
        float sheen=pow(max(0.,dot(n,normalize(normalize(view)+vec3(-.47,.81,.31)))),12.);
        lit=tint.rgb*light*(ridge*brushwork+.081)+vec3(.14,.17,.23)*rim+vec3(.15,.12,.075)*sheen;
        // Reflected light below the silhouette keeps dark bodies distinct
        // from the ground even outside the player's moving pool of light.
        float bounce=max(climate.x*.82,1.-daylight);
        float fill=.14+.21*max(0.,dot(n,vec3(.34,.84,.42)));
        lit=lit*mix(.83,1.,daylight)+bounce*tint.rgb*fill*vec3(.93,.87,1.07);
        lit+=bounce*vec3(.064,.105,.139)*rim;
    }
    if(uv.x<-.5 && uv.x>-1.) {
        vec3 pigment=tint.rgb;
        vec3 halfDir=normalize(normalize(view)+vec3(-.47,.81,.31));
        float gloss=max(0.,dot(n,halfDir));
        float edge=pow(clamp(1.-abs(dot(n,normalize(view))),0.,1.),2.);
        float lightness=max(max(pigment.r,pigment.g),pigment.b);
        float jewel=step(.77,pigment.g)*step(.84,pigment.b);
        float gold=smoothstep(.59,.78,pigment.r)*step(.41,pigment.g);
        float plate=smoothstep(.22,.54,lightness)*(.45+.54*gold);
        float wear=brush(bindPoint.xy*112.+bindPoint.z*62.);
        float stroke=brush(bindPoint.xy*vec2(19.,42.)+bindPoint.z*24.);
        float cavity=.65+.31*uv.y+.129*wear+.17*stroke;
        vec3 direct=mix(vec3(.63,.7,.91),vec3(1.34,1.14,.91),key);
        vec3 dyed=pigment*cavity*direct*mix(vec3(.47,.59,.91),vec3(1.),daylight);
        vec3 spec=mix(vec3(.48,.77,.94),vec3(1.,.78,.34),gold);
        lit=dyed+spec*(.27*edge+plate*(.46*pow(gloss,9.)+.81*pow(gloss,48.)));
        lit+=jewel*pigment*(.27+.16*sin(3.*timeOfWave+bindPoint.y*14.));
        lit*=mix(.88,1.,1.-shade);
    }
    if(terrain || (source && !facade)) {
        float ao=texture(contactMap,(pos.xz+.5)/extent).r;
        lit*=mix(vec3(.38,.44,.51),vec3(1.),ao*ao);
    }
    if (uv.x < -1.5 && !surface) lit=tint.rgb;
    if(uv.x<-.15 && uv.x>-.45) {
        // Soft sky fill on portrait meshes preserves eye sockets and skin tones.
        lit=tint.rgb*mix(vec3(.46,.59,.84),vec3(1.),daylight)*
            (.82+.33*key+.084*n.y)+vec3(.073,.068,.083)*rim;
    }
)"
R"(
    if(abs(uv.x+.38)<.005) {
        float w=uv.y, t=bindPoint.y, seed=bindPoint.x;
        float strand=.063*sin(w*51.+seed*72.+t*3.)+.035*sin(w*114.+seed*28.);
        float gloss=exp(-90.*pow(abs(t-.37-.061*sin(seed*18.+w*2.)),2.));
        float centre=sin(3.14159*w);
        lit=tint.rgb*(.69+.47*key+strand+.16*centre+.12*t)*(.69+.31*daylight);
        lit+=vec3(.34,.36,.42)*(rim*.4+gloss*(.14+.22*key)*centre);
    }
    if(uv.x< -43.) {
        vec2 p=uv+vec2(45.,0.);
        vec3 cloth=texture(portals,p).rgb;
        float luma=dot(cloth,vec3(.3,.56,.14));
        vec3 dye=p.y>.5?mix(cloth,cloth*tint.rgb,.48):
            mix(cloth*.79,tint.rgb*(.41+2.82*luma),.7);
        lit=dye*(light*.67+vec3(.38,.35,.37))+.064*rim;
    } else if(uv.x< -37.) {
        bool reverse=uv.x< -40.;
        vec2 p=uv+vec2(reverse?42.:39.,0.);
        vec3 cloth=reverse?texture(escarpment,p).rgb:texture(winter,p).rgb;
        float gold=smoothstep(.06,.27,cloth.r-cloth.b)*smoothstep(.31,.69,cloth.g);
        float luma=dot(cloth,vec3(.29,.55,.16));
        float glint=pow(max(0.,dot(n,normalize(normalize(view)+vec3(-.51,.78,.36)))),19.);
        vec3 dyed=mix(cloth*1.14,tint.rgb*(.18+1.69*luma),.41*(1.-gold));
        lit=dyed*(light*.72+vec3(.36,.34,.36))+.073*rim+glint*(.04+gold*.17+luma*.14);
    } else if(uv.x< -34.) {
        vec3 portrait=texture(lodge,uv+vec2(36.,0.)).rgb*tint.rgb;
        lit=portrait*mix(vec3(.66,.72,.93),vec3(1.),daylight)*
            (.92+.145*key+.036*n.y)+vec3(.056,.053,.079)*rim;
    } else if(fabric) {
        // The actor pass reuses the leaf sampler after the scenery flush.
        // Dye the velvet and steel, preserving warm stitchwork and glints.
        bool hem=uv.x< -31.;
        vec2 p=uv+vec2(hem?33.:30.,0.);
        vec3 weave=hem?texture(tracery,p).rgb:texture(bower,p).rgb;
        float yarn=smoothstep(.055,.19,weave.r-weave.b);
        float value=dot(weave,vec3(.29,.55,.16));
        float reflectance=clamp(.18+step(.5,p.x)*.32,0.,1.);
        float bright=pow(max(0.,dot(n,normalize(normalize(view)+vec3(-.51,.78,.36)))),15.);
        vec3 dyed=mix(tint.rgb*(.19+(hem?1.49:1.84)*value),weave*1.14,yarn);
        lit=dyed*(light*.82+vec3(.27,.265,.29))+.086*rim+
            bright*(.07+yarn*.32+reflectance*value*.61);
    } else if(street) {
        vec2 p=uv+vec2(27.,0.);
        vec3 art=texture(detailSheet,p).rgb;
        if(p.y>.5) {
            // Muted notices and dust on the woven fabric.
            vec3 fleece=mix(art,vec3(dot(art,vec3(.3,.55,.15))),.38);
            lit=(p.x>.5?fleece*vec3(1.26,1.51,1.72):art)*tint.rgb*(.14+light*.82);
        } else if(p.x>.5) {
            lit=art*(1.27-.35*daylight)+vec3(.17,.1,.022)*(1.-daylight);
        } else {
            float warm=smoothstep(.11,.52,art.r-art.b);
            lit=art*(.21+.74*light+warm*(1.-daylight)*1.45)+rim*vec3(.08,.17,.23);
        }
    } else if(crest) {
        vec3 woven=texture(detailSheet,uv+vec2(24.,0.)).rgb;
        float raised=smoothstep(.31,.91,max(woven.r,max(woven.g,woven.b)));
        vec3 halfDir=normalize(normalize(view)+vec3(-.47,.81,.31));
        float glint=pow(max(0.,dot(n,halfDir)),14.)*raised;
        vec3 fill=mix(vec3(.23,.26,.4),vec3(.45,.47,.53),daylight);
        lit=woven*(fill+.72*light+raised*.1)+.18*glint*vec3(1.,.87,.67)+.06*rim;
    } else if(plant) {
        vec3 pigment=spray.rgb;
        if(tint.g<.65) {
            // Keep the oak's yellow edge highlights on copper autumn crowns.
            pigment=vec3(1.38,.98,.48)*dot(pigment,vec3(.32,.61,.07));
        }
        lit=pigment*tint.rgb*(light*.76+vec3(.29,.34,.23)*(.48+.52*daylight));
    } else if(uv.x< -16.5) {
        vec2 p=uv+vec2(18.,0.);
        vec3 art=texture(tracery,p).rgb;
        if(p.x<.5) {
            float glass=smoothstep(.2,.77,max(art.r,art.g));
            lit=art*(light*.61+vec3(.41,.36,.33)+glass*vec3(.77,.55,.31));
        } else {
            float rune=smoothstep(.06,.34,art.g-art.r);
            float pulse=.77+.23*sin(timeOfWave*2.5-length(p-.75)*29.);
            lit=art*(light*.72+.34)+rune*pulse*vec3(.17,.64,.58);
        }
    } else if(uv.x< -13. && painted!=0) {
        vec2 p=uv+vec2(15.,0.);
        vec3 marble=texture(escarpment,p).rgb;
        vec3 fill=light+.21;
        if(p.x>.5) fill+=vec3(.18,.11,.05)+vec3(.12,.39,.61)*smoothstep(.71,.96,marble.b);
        lit=marble*fill*tint.rgb;
        if(p.x<.5) lit*=mix(.61,1.,texture(contactMap,(pos.xz+.5)/extent).r);
    } else if (heraldry && painted!=0) {
        vec2 cloth=uv+vec2(12.,0.);
        vec3 art=texture(reliquary,cloth).rgb;
        vec3 shine=cloth.x<.5 && cloth.y<.5 ? vec3(1.3,1.15,1.) : light+vec3(.21,.18,.15);
        lit=art*shine*tint.rgb;
    }
    if (surface && abs(uv.x+7.)<.1) lit=base*(light*.76+vec3(.18,.25,.22)*daylight);
    if(surface && uv.x< -9.5) {
        vec3 deep=region==GLACIER?vec3(.056,.16,.26):vec3(.066,.072,.12);
        lit=mix(deep,lit,smoothstep(-3.9,.08,pos.y));
    } else if (mapGeometry>.5 && (facade || surface)) {
        lit*=mix(vec3(.55,.63,.76),vec3(1.),smoothstep(-.1,.53,pos.y));
    }
    if(region==CATACOMB && (terrain || (source && !facade))) {
        float lightPool=1.-smoothstep(.15,4.35,length(player.xz-pos.xz));
        float damp=smoothstep(.29,.78,brush(pos.xz*.63)+.21*brush(pos.xz*5.));
        lit+=vec3(.04,.065,.085)*lightPool;
        lit+=light*vec3(.041,.062,.084)*damp*(.44+.84*rim);
    }
    if(region==MINE || region==GROTTO || region==CRYPT)
        lit+=vec3(.14,.092,.037)*max(0.,1.-length(pos-player)*.31);
    // Zooming out should leave nearby buildings as legible as the player.
    float focus=smoothstep(6.,16.,length(pos.xz-player.xz));
    float fog=smoothstep(8.,25.,d)*mix(.27,1.,focus);
    vec3 mist=mix(vec3(.47,.625,.64),vec3(.95,.75,.52),smoothstep(1.,13.,pos.y));
    vec3 haze=mix(vec3(.102,.16,.29),vec3(.42,.53,.61),daylight);
    mist=mix(vec3(.102,.16,.29),mist,daylight);
    haze=mix(haze,vec3(.106,.143,.204),climate.x);
    mist=mix(mist,vec3(.21,.235,.31),climate.x);
    if(region==CATACOMB) {
        mist=vec3(.09,.155,.236);
        haze=vec3(.106,.143,.204);
    } else if(region==CINDER) {
        mist=vec3(.45,.215,.17);
        haze=vec3(.19,.096,.125);
    } else if(region==MINE || region==GROTTO) {
        mist=vec3(.12,.215,.29);
        haze=vec3(.055,.083,.156);
    }
    float vignette=smoothstep(9.,24.,d);
    float localLight=1.-smoothstep(0.,3.5,length(player.xz-pos.xz));
    lit+=vec3(.13,.115,.11)*(1.-daylight)*localLight;
    vec3 scene=mix(lit,mist,fog*.64);
    scene=mix(scene,vec3(.97,.75,.48),.085*daylight*vignette);
    if(d>16. && skyline.z>0.) {
        vec2 p=(gl_FragCoord.xy-skyline.xy)/skyline.zw;
        p.x=1.-abs(mod(p.x,2.)-1.);
        p.y=1.-p.y;
        if(p.y<1.) {
            vec3 mountains=textureLod(mountain,clamp(p,.001,.999),0.).rgb*skyTint;
            haze=mix(mountains,haze,smoothstep(.915,1.,p.y));
        }
    }
    float fade=(region==GLACIER || region==MINE)?smoothstep(13.,21.,d):smoothstep(16.,24.,d);
    scene=mix(scene,haze,fade*mix(.15,1.,focus));
    if((region==GLACIER || region==MINE || (region==0 && (uv.x< -9.5 || uv.x== -2.))) && pos.y<-.25) {
        // Mist drifts below the rim. Keep the far plane continuous with
        // the sky between the rocky spires at shallow camera angles.
        vec2 p=pos.xz*.22+vec2(timeOfWave*.034,.0);
        float folds=brush(p)+.42*brush(p*2.1-.043*timeOfWave);
        vec3 deep=region==GLACIER?vec3(.042,.143,.243):vec3(.053,.057,.107);
        vec3 dust=region==GLACIER?vec3(.19,.37,.48):vec3(.177,.113,.127);
        if(region==0) {
            deep=mix(vec3(.058,.065,.13),vec3(.118,.156,.211),daylight);
            dust=mix(vec3(.131,.149,.235),vec3(.334,.36,.409),daylight);
        }
        vec3 below=mix(deep,dust,.63*folds);
        scene=mix(scene,mix(below,haze,smoothstep(11.,21.,d)),1.-smoothstep(-4.18,-1.,pos.y));
    }
    float shadow=1.-smoothstep(2.,7.,length(pos.xz-player.xz))*night;
    color=vec4(scene*shadow,terrain?1.:tint.a);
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
enum Finish { Stone, Slate, Wood, Plain, Lit, Leaves, Rock, Iron };
struct Space {
    V at{};
    float c=1,s=0,scale=1,tilt=0,rise=1;
    V operator()(V p) const {
        float z=p.z*rise+p.y*tilt;
        return {at.x+(p.x*c+z*s)*scale,at.y+(p.y*rise-p.z*tilt)*scale,at.z+(z*c-p.x*s)*scale};
    }
} space;
void place(V at={},float a=0,float scale=1) { space={at,cosf(a),sinf(a),scale}; }
void vert(V p,U uv,Color color) {
    rlColor4ub(color.r,color.g,color.b,color.a);
    rlTexCoord2f(uv.x,uv.y);
    rlVertex3f(p.x,p.y,p.z);
}
void face(V a,V b,V c,V d, Color col,Finish finish=Plain) {
    if(actorBatch && finish==Plain && !depthPass) {
        auto put=[&](V p,float v) {
            rlNormal3f(p.x,p.y,p.z);
            vert(space(p),{-.48f,v},col);
        };
        put(a,0);put(b,0);put(c,1);put(d,1);
        return;
    }
    if(finish!=Plain && finish!=Lit) {
        float code=finish==Leaves?-7.f:finish==Rock?-8.f:finish==Iron?-8.25f:-4.f-int(finish);
        U uv{code,0};
        vert(space(a),uv,col); vert(space(b),uv,col); vert(space(c),uv,col); vert(space(d),uv,col);
        return;
    }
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
// A single feathered ellipse instead of stacked opaque discs. Its long axis
// follows the light and each perimeter point samples the actual terrain.
void shadow(float x,float z,float w,float d,float cast=0) {
    if(depthPass || outlinePass) return;
    float strength=cast!=0?.39f*daylight:w<.25f?.44f:.72f;
    Color core=rgb(0x080f1d,(unsigned char)(strength*255));
    Color edge=rgb(0x080f1d,0);
    // A contact decal must not get between the soles and the camera.
    // Its depth would turn the lower edge of both feet into a gold outline.
    float lift=actorBatch?.003f:.041f;
    auto point=[&](float a) {
        float u=x+cosf(a)*w+sinf(a)*cast,v=z+sinf(a)*d;
        return V{u,heightAt(u,v)+lift,v};
    };
    V center{x,heightAt(x,z)+lift+.001f,z};
    for(int i=0;i<14;i++) {
        vert(center,{-2,0},core);vert(point(i*tau/14),{-2,0},edge);
        vert(point((i+1)*tau/14),{-2,0},edge);vert(center,{-2,0},core);
    }
}
enum Ornament { Rose, OakDoor, Pennant, Lion };
void decorate(V p,Ornament kind,float u,float v,Color light=WHITE) {
    vert(space(p),{-12.f+(kind%2)*.5f+.009f+.482f*u,(kind/2)*.5f+.009f+.482f*v},light);
}
void relief(V a,V b,V c,V d,Ornament kind,Color light=WHITE) {
    decorate(a,kind,0,0,light);decorate(b,kind,1,0,light);
    decorate(c,kind,1,1,light);decorate(d,kind,0,1,light);
}
#include "WorldOrnaments.inl"
#include "WorldGrove.inl"
#include "WorldKit.inl"
#include "WorldArchitecture.inl"
#include "WorldLayout.inl"
// Detect only walls approaching the lens end of the orbit. A wall near the
// player still gets the usual silhouette. Measure against the requested
// orbit every frame so raising the camera cannot switch its own test off.
float clearWallTop(float angle,float range,float dt) {
    constexpr float ceiling=1.255f;
    const float dx=sinf(yaw)*range*cosf(angle),dz=cosf(yaw)*range*cosf(angle);
    const float dy=range*sinf(angle);
    const V centre=camera.target;
    float desired=0;
    for(const auto& p:layout) {
        if(p.shape!=Shape::Wall && p.shape!=Shape::Cellar && p.shape!=Shape::Gallery &&
           p.shape!=Shape::GalleryPier) continue;
        if(p.h<2 || distance2(p.x,p.z)>sq(range+p.w+2)) continue;
        float inv=1.f/sqrtf(1+p.slope*p.slope);
        float halfLength=.5f*p.w/inv;
        // Work in the wall's local axes. Three samples sweep across the
        // near quarter of the arm, including sloped diagonal MAP strips.
        for(float t:{.74f,.87f,1.f}) {
            float x=centre.x+t*dx-p.x,z=centre.z+t*dz-p.z;
            float along=std::max(0.f,fabsf(x+p.slope*z)*inv-halfLength);
            float across=std::max(0.f,fabsf(z-p.slope*x)*inv-p.depth*.5f);
            float rise=p.h+.18f-centre.y;
            float above=std::max(0.f,t*dy-rise);
            float d2=sq(along)+sq(across)+sq(above*.67f);
            if(d2>sq(1.55f)) continue;
            float weight=unit((1.55f-sqrtf(d2))/1.35f);
            float safe=atan2f(rise+.84f,std::max(.45f,t*range*cosf(angle)-1.15f));
            float extra=std::min(.51f,safe-angle);
            desired=std::max(desired,extra*weight*weight*(3-2*weight));
        }
    }
    float blend=ready?1.f-expf(-dt*(desired>wallLift?22.f:8.f)):1.f;
    wallLift+=(desired-wallLift)*blend;
    return angle+std::min(wallLift,std::max(0.f,ceiling-angle));
}
#include "WorldAtmosphere.inl"
#include "WorldBestiary.inl"
#include "WorldCostumes.inl"
#include "WorldCryptDress.inl"
#include "WorldBody.inl"
#include "WorldHeld.inl"
#include "WorldFittings.inl"
#include "WorldAttire.inl"
#include "WorldJewels.inl"
void portraitPoint(V local,float u,float v,Color tint=WHITE) {vert(space(local),{u-36.f,v},tint);}
#include "WorldHeadwear.inl"
#include "WorldActors.inl"
#include "WorldSpells.inl"

void drawGround() {
    if(region==Region::Roof) {roofDeck();return;}
    // Toroidal cache: walking by one sector only uploads the leading strip.
    const int x0=std::max(0,ox-radius),z0=std::max(0,oz-radius);
    const int x1=std::min(scene.width,ox+radius+1),z1=std::min(scene.height,oz+radius+1);
    for(int z=z0;z<z1;z++) for(int x=x0;x<x1;x++) {
        int index=(z%side)*side+x%side,id=cell(x,z).image;
        if(atlas[index]==id) continue;
        std::array<unsigned short,tileW*tileH> pixels{};
        if(id==65535 || !scene.tilePixels || !scene.tilePixels(id,pixels.data()))
            pixels.fill(0x5328);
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
        if(!visible(x,z,rimIndex.empty()?2.f:8.f)) continue;
        if(drawRift(x,z)) continue;
        bool voidTile=cell(x,z).image==65535 && (cell(x,z).block&2) && !scene.objects.empty();
        float l=x-.5f,t=z-.5f;
        float u=2.f+float(x%side)/side,v=float(z%side)/side;
        constexpr float du=1.f/side,px=.5f/(side*tileW),py=.5f/(side*tileH);
        auto corner=[&](float a,float b,float s,float q){
            int i=int(a+.5f),j=int(b+.5f);
            float ao=1,grass=0,dirt=0,water=0;
            for(int m=i-1;m<=i;m++) for(int n=j-1;n<=j;n++) {
                if(!inside(m,n)) continue;
                if(cell(m,n).block&2) ao-=rimIndex.empty()?.12f:.041f;
                const auto& material=samples[n*scene.width+m];
                grass+=material.grass; dirt+=material.earth; water+=material.water;
            }
            if(voidTile) {vert({a,0,b},{-2.f,0},rgb(0x141c2b));return;}
            if(region==Region::Hall) {
                // Keep the exact diagonal borders of the two carpet patterns.
                int id=cell(x,z).image;
                vert({a,0,b},{s,q},{(unsigned char)(255*ao),
                    (unsigned char)(id>=8541 && id<=8600?id-8540:0),0,255});
                return;
            }
            vert({a,heightAt(a,b),b},{s,q},{(unsigned char)(255*ao),
                (unsigned char)(63*grass),(unsigned char)(63*dirt),(unsigned char)(63*water)});
        };
        corner(l+1,t,u+du-px,v+py);corner(l,t,u+px,v+py);
        corner(l,t+1,u+px,v+du-py);corner(l+1,t+1,u+du-px,v+du-py);
    }
    rlEnd();
    rlSetTexture(0);
}
void drawActors() {
    actorBatch=true;
    if(!depthPass) scene.markers.clear();
    bool found=false;
    for(const auto& a:poses.list) {
        if(distance2(a.x,a.z)>sq(22) || !visible(a.x,a.z,2)) continue;
        // Limit the second geometry pass in a crowd. Distant actors retain
        // the inexpensive ground contact shadow.
        if(depthPass && (a.kind>=Loot || distance2(a.x,a.z)>sq(8))) continue;
        bool prop=a.kind>=Loot;
        V root{a.x,heightAt(a.x,a.z),a.z};
        if(prop) {
            place(root);
            if(a.kind==Loot) {
                box({0,.14f,0},{.41f,.29f,.28f},rgb(0x7a4a28),Wood);
                box({0,.19f,0},{.43f,.055f,.31f},rgb(0xffd267),Lit);
                shaft({0,.29f,0},{0,.74f,0},.025f,0,rgb(0xffedbb),4,Lit);
            } else fallenBody(a,root);
        } else figure(a,&a==&poses.list.front());
        if(depthPass || &a==&poses.list.front()) continue;
        if(a.id==target && !prop && a.pose!=Fall) found=true;
        float depth=Vector3DotProduct(Vector3Subtract(root,camera.position),
            Vector3Normalize(Vector3Subtract(camera.target,camera.position)));
        if(depth<.2f) continue;
        auto foot=project(root);
        if(prop) {
            // Project the footprint too. At steep angles the vertical span
            // alone shrinks to a few pixels while the body remains wide.
            float x=a.kind==Loot?.25f:.57f, z=a.kind==Loot?.20f:.37f;
            float left=foot.x,right=left,top=foot.y,bottom=top;
            for(int i:{-1,1}) for(int j:{-1,1}) for(int k:{0,1}) {
                V p=space({i*x,k*(a.kind==Loot?.64f:.32f),j*z});
                auto s=project(p);
                left=std::min(left,s.x); right=std::max(right,s.x);
                top=std::min(top,s.y); bottom=std::max(bottom,s.y);
            }
            scene.markers.push_back({a.id,a.kind,int((left+right)*.5f),int(top),int(bottom),
                                     std::max(7,int((right-left)*.5f)+1),depth});
            continue;
        }
        float height=1.83f,halfSpan=0;
        if(a.kind==Beast) {
            Form form=creatureForm(a);
            float top=form==Form::Veil?2.14f:form==Form::Sentinel?1.99f:form==Form::Shambler?1.61f:
                      form==Form::Ogre?2.02f:form==Form::Bones?1.72f:form==Form::Demon?1.975f:1.87f;
            // Keep the head label and clickable body over the actual rig.
            // Ignore flexible wing tips, the trailing tail and puppet strings.
            switch(form) {
                case Form::Stalker: top=1.19f;halfSpan=.55f;break;
                case Form::Stonekin: top=1.72f;halfSpan=.61f;break;
                case Form::Idol: top=1.81f;halfSpan=.42f;break;
                case Form::Gorgon: top=2.01f;halfSpan=.46f;break;
                case Form::Gargoyle: top=1.78f;halfSpan=.41f;break;
                case Form::Oracle: top=2.13f;break;
                default:break;
            }
            height=actorScale(a,form)*top;
            halfSpan*=actorScale(a,form);
        }
        root.y+=(a.wolf || a.bat?actorScale(a,Form::Other)*(a.wolf?1.18f:1.64f):height)+(a.flying?.5f:0);
        auto head=project(root);
        int w=std::max(7,int(foot.y-head.y)/4);
        if(halfSpan>0) {
            root.y-=height*.5f;
            auto edge=project({root.x+halfSpan*forward.y,root.y,root.z-halfSpan*forward.x});
            w=std::max(w,int(fabsf(edge.x-project(root).x)));
        }
        // Perspective pushes the head further out than the feet near the
        // edge. Keep a partly visible actor selectable over the whole body.
        if(std::max(head.x,foot.x)<viewport.logicalX(0)-w ||
           std::min(head.x,foot.x)>viewport.logicalX(output.texture.width)+w ||
           foot.y<viewport.logicalY(0) || head.y>=viewport.logicalY(output.texture.height)) continue;
        int center=int((head.x+foot.x)*.5f);
        scene.markers.push_back({a.id,a.kind,center,int(head.y),int(foot.y),
            w+int(ceilf(.5f*fabsf(head.x-foot.x))),depth});
    }
    actorBatch=false;
    rlNormal3f(0,0,1);
    if(!depthPass && !found) target=0;
}
void drawSolids() {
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
        // Layout was flushed above. The two detail atlases never overlap
        // in this pass, so share one unit on cards with a 16-sampler limit.
        rlActiveTextureSlot(2);
        rlEnableTexture(sigils.id?sigils.id:reliquary.id);
        if(brocade.id) {
            rlActiveTextureSlot(4);
            rlEnableTexture(brocade.id);
        }
        if(hems.id) {
            rlActiveTextureSlot(3);
            rlEnableTexture(hems.id);
        }
        // The terrain textures are no longer needed after the layout flush.
        // Reuse their slots within the GLSL 3.3 minimum of 16 fragment units.
        if(textiles.id) { rlActiveTextureSlot(maskSlot); rlEnableTexture(textiles.id); }
        if(crests.id) { rlActiveTextureSlot(13); rlEnableTexture(crests.id); }
        if(regalia.id) { rlActiveTextureSlot(14); rlEnableTexture(regalia.id); }
        if(visages.id) { rlActiveTextureSlot(15); rlEnableTexture(visages.id); }
        rlActiveTextureSlot(0);
        rlSetTexture(materials.id);
        rlBegin(RL_QUADS);
        drawActors();
        particles();
        rlEnd();
    }
    rlSetTexture(0);
}
#include "WorldOutline.inl"
void renderLightMap() {
    // The cached layer contains only static scenery.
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
    drawSolids();
    EndShaderMode();
    rlEnableBackfaceCulling();
    EndMode3D();
    EndTextureMode();
    depthPass=false;
}
float renderSilhouettes() {
    if(scene.dark || daylight<.05f || !sunMap.id) return 0;
    if(!actorDepth.id) {
        actorDepth=LoadRenderTexture(512,512);
        if(actorDepth.id) SetTextureFilter(actorDepth.texture,TEXTURE_FILTER_BILINEAR);
    }
    if(!actorDepth.id) return 0;
    depthPass=true;
    BeginTextureMode(actorDepth);
    ClearBackground(BLACK);
    BeginMode3D(camera);
    BeginShaderMode(lighting);
    float pass=1;
    SetShaderValue(lighting,GetShaderLocation(lighting,"pass"),&pass,SHADER_UNIFORM_FLOAT);
    rlDisableBackfaceCulling();
    rlSetTexture(materials.id);
    rlBegin(RL_QUADS);
    drawActors();
    rlEnd();
    rlSetTexture(0);
    EndShaderMode();
    rlEnableBackfaceCulling();
    EndMode3D();
    EndTextureMode();
    depthPass=false;
    return daylight*.91f;
}
std::unordered_map<std::string,Texture2D> labels;
void clearLabels() {
    for(const auto& pair:labels) if(pair.second.id) UnloadTexture(pair.second);
    labels.clear();
}
Texture2D nameTexture(const std::string& text) {
    if(text.empty()) return {};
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
    return tex;
}
#include "WorldPlates.inl"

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
float GroundHeight(float x,float z) { return heightAt(x,z); }
unsigned HeroMaskTexture() { return heroMask.texture.id; }
bool SurfacesLoaded() {
    // A texture that loaded successfully can still be unused if a sampler
    // was optimized out of a broken shader. Check both in visual regression.
    for(auto name:{"detailSheet","tracery","bower","winter","lodge","region","escarpment","silhouettes","heath","canopy","reliquary","contactMap","mountain","sparks[0]"})
        if(GetShaderLocation(lighting,name)<0) return false;
    return heroMask.id && rawScene.depth.id && silhouetteShader.id!=rlGetShaderIdDefault() &&
           GetShaderLocation(edgeFilter,"heroMask")>=0 && GetShaderLocation(silhouetteShader,"sceneDepth")>=0 &&
           avenue.id && sigils.id && brocade.id && hems.id && visages.id && regalia.id && crests.id && textiles.id && Tailor::complete() && tracery.id && bower.id && winter.id && lodge.id && escarpment.id && heath.id && canopy.id && reliquary.id && glimmer.id && highlands.id && contact.id && lighting.id!=rlGetShaderIdDefault() &&
           edgeFilter.id!=rlGetShaderIdDefault();
}
bool GarmentLoaded(Kind race) {
    if(race<Slayer || race>Ousters || !regalia.id || !crests.id) return false;
    const int first=2*int(race);
    return Tailor::bodies[first].span>0 && (race==Ousters || Tailor::bodies[first+1].span>0);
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
    crowdLift=wallLift=0;
    atlas.fill(-1);
    elevation.clear();samples.clear();
    releaseLayout();
    boundary.clear();
    poses.clear();
    missiles.clear();
    clearLabels();
    previousHP.clear(); hits.clear();
}
void Shutdown() {
    Invalidate();
    if(output.id) UnloadRenderTexture(output);
    if(sunMap.id) UnloadRenderTexture(sunMap);
    sunMap={};
    if(actorDepth.id) UnloadRenderTexture(actorDepth);
    actorDepth={};
    if(preview.id) UnloadRenderTexture(preview);
    if(rawScene.id) UnloadRenderTexture(rawScene);
    if(heroMask.id) UnloadRenderTexture(heroMask);
    if(silhouetteShader.id) UnloadShader(silhouetteShader);
    silhouetteShader={};heroMask={};
    if(edgeFilter.id) UnloadShader(edgeFilter);
    rawScene={};edgeFilter={};
    preview={}; background.clear();
    if(pavement.id) UnloadTexture(pavement);
    if(materials.id) UnloadTexture(materials);
    if(escarpment.id) UnloadTexture(escarpment);
    escarpment={};
    if(winter.id) UnloadTexture(winter);
    if(lodge.id) UnloadTexture(lodge);
    if(tracery.id) UnloadTexture(tracery);
    if(bower.id) UnloadTexture(bower);
    if(sigils.id) UnloadTexture(sigils);
    if(brocade.id) UnloadTexture(brocade);
    brocade={};
    for(auto* texture:{&visages,&regalia,&crests,&textiles}) {
        if(texture->id) UnloadTexture(*texture);
        *texture={};
    }
    if(hems.id) UnloadTexture(hems);
    hems={};
    Tailor::release();
    sigils={};
    if(avenue.id) UnloadTexture(avenue);
    avenue={};
    tracery={}; bower={};
    winter={}; lodge={};
    if(heath.id) UnloadTexture(heath);
    if(canopy.id) UnloadTexture(canopy);
    if(reliquary.id) UnloadTexture(reliquary);
    if(glimmer.id) UnloadTexture(glimmer);
    if(highlands.id) UnloadTexture(highlands);
    heath={};canopy={};reliquary={};glimmer={};highlands={};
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
        edgeFilter=LoadShaderFromMemory(nullptr,edgeShader);
        silhouetteShader=LoadShaderFromMemory(nullptr,silhouetteSource);
        materials=makeMaterials();
        escarpment=paintSheet("escarpment");
        winter=paintSheet("winter");
        lodge=paintSheet("lodge");
        tracery=paintSheet("tracery");
        bower=paintSheet("bower");
        sigils=paintSheet("sigils");
        brocade=paintSheet("brocade");
        visages=paintSheet("visages");
        regalia=paintSheet("regalia");
        crests=paintSheet("crests");
        textiles=paintSheet("textiles");
        hems=paintSheet("hems");
        Tailor::load();
        avenue=paintSheet("avenue");
        heath=paintSheet("heath");
        canopy=paintSheet("canopy");
        reliquary=paintSheet("reliquary");
        glimmer=paintSheet("glimmer");
        highlands=paintSheet("highlands");
        Image im{nullptr,side*tileW,side*tileH,1,PIXELFORMAT_UNCOMPRESSED_R5G6B5};
        pavement=LoadTextureFromImage(im);
        SetTextureFilter(pavement,TEXTURE_FILTER_BILINEAR);
        atlas.fill(-1);
    }
    if(output.texture.width!=width || output.texture.height!=height) {
        if(output.id) UnloadRenderTexture(output);
        output=LoadRenderTexture(width,height);
        if(rawScene.id) UnloadRenderTexture(rawScene);
        if(heroMask.id) UnloadRenderTexture(heroMask);
        rawScene=depthScene(width,height);
        heroMask=LoadRenderTexture(width,height);
        if(heroMask.id) SetTextureFilter(heroMask.texture,TEXTURE_FILTER_BILINEAR);
        if(rawScene.id) SetTextureFilter(rawScene.texture,TEXTURE_FILTER_BILINEAR);
        if(output.id) SetTextureFilter(output.texture,TEXTURE_FILTER_BILINEAR);
    }
    if(!output.id || !pavement.id || !lighting.id) return false;
    loadKit();
    if(boundary.empty()) buildLayout();
    clockTime=scene.previewSeconds>=0?scene.previewSeconds:float(GetTime());
    float dt=unit(clockTime-previousTime); previousTime=clockTime;
    const Actor& local=scene.actors.front();
    float follow=ready ? 1-expf(-dt*26.f) : 1.f;
    yaw=remainderf(yaw+remainderf(yawGoal-yaw,tau)*follow,tau);
    pitch+=(pitchGoal-pitch)*follow;
    zoom+=(zoomGoal-zoom)*follow;
    poses.advance(scene.actors,dt,tickId,tickAlpha);
    const auto& hero=poses.list.front();
    player={hero.x,heightAt(hero.x,hero.z),hero.z};
    ox=int(roundf(player.x));oz=int(roundf(player.z));
    focus=(!ready || Vector3DistanceSqr(focus,player)>4)?player:mix(focus,player,1-expf(-dt*9));
    focus.x=player.x; focus.z=player.z;
    camera.target={focus.x,focus.y+(scene.previewSeconds>=0 && scene.previewFocusY>0?scene.previewFocusY:.68f),focus.z};
    // Raise the view gradually in melee so the avatar stays visible.
    int nearby=0;
    for(const auto& a:poses.list)
        if(a.kind==Beast && a.pose!=Fall && distance2(a.x,a.z)<sq(2.3f)) ++nearby;
    float wanted=unit((nearby-1)*.5f);
    crowdLift+=(wanted-crowdLift)*(1-expf(-dt*(wanted>crowdLift?4.f:1.5f)));
    float angle=pitch+crowdLift*std::max(0.f,.92f-pitch);
    float range=zoom+crowdLift*std::max(0.f,7.5f-zoom);
    if(scene.previewSeconds>=0 && scene.previewRange>0) range=scene.previewRange;
    angle=clearWallTop(angle,range,dt);
    camera.position=Vector3Add(camera.target,{range*sinf(yaw)*cosf(angle),range*sinf(angle),range*cosf(yaw)*cosf(angle)});
    // Raise low orbit angles just enough to clear a convex hillside.
    for(int step=1;step<=12;step++) {
        float u=step/12.f;
        V p=mix(camera.target,camera.position,u);
        float delta=heightAt(p.x,p.z)+.17f-p.y;
        if(delta>0) camera.position.y+=delta/u;
    }
    camera.up={0,1,0};camera.fovy=50;camera.projection=CAMERA_PERSPECTIVE;
    forward={-sinf(yaw),-cosf(yaw)};
    viewSlope=.48f*width/height/std::max(.22f,cosf(angle));
    daylight=unit(.5f+.36f*(6.f-fabsf(scene.hour-12.f)));
    daylight=daylight*daylight*(3-2*daylight);
    renderLightMap();
    float movingShade=renderSilhouettes();
    const bool filter=edgeFilter.id && rawScene.id;
    BeginTextureMode(filter?rawScene:output);
    ClearBackground(scene.dark?BLACK:rgb(0x6b879c));
    skyline={};
    if(!scene.dark) {
        if(region==Region::Mine || region==Region::Grotto) ClearBackground(rgb(0x0e1528));
        else if(climate.x>.5f) ClearBackground(rgb(0x1b2434));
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
    int painted=heath.id && canopy.id && reliquary.id;
    SetShaderValue(lighting,GetShaderLocation(lighting,"painted"),&painted,SHADER_UNIFORM_INT);
    auto bind=[&](int unit,const char* name,Texture2D tex) {
        rlActiveTextureSlot(unit);
        rlEnableTexture(tex.id);
        rlActiveTextureSlot(0);
        SetShaderValue(lighting,GetShaderLocation(lighting,name),&unit,SHADER_UNIFORM_INT);
    };
    bind(2,"detailSheet",avenue.id?avenue:reliquary);
    bind(3,"tracery",tracery.id?tracery:heath);
    bind(4,"bower",bower.id?bower:canopy);
    bind(14,"winter",winter.id?winter:heath);
    bind(15,"lodge",lodge.id?lodge:heath);
    int activeRegion=int(region);
    SetShaderValue(lighting,GetShaderLocation(lighting,"region"),&activeRegion,SHADER_UNIFORM_INT);
    bind(13,"escarpment",escarpment.id?escarpment:canopy);
    bind(7,"heath",heath);
    bind(8,"canopy",canopy);
    bind(9,"reliquary",reliquary);
    bind(10,"contactMap",contact.id?contact:Texture2D{rlGetTextureIdDefault()});
    bind(11,"mountain",highlands);
    bind(12,"silhouettes",actorDepth.id?actorDepth.texture:sunMap.texture);
    SetShaderValue(lighting,GetShaderLocation(lighting,"movingShade"),&movingShade,SHADER_UNIFORM_FLOAT);
    SetShaderValue(lighting,GetShaderLocation(lighting,"skyline"),&skyline,SHADER_UNIFORM_VEC4);
    SetShaderValue(lighting,GetShaderLocation(lighting,"skyTint"),&skyTint,SHADER_UNIFORM_VEC3);
    U extent{float(scene.width),float(scene.height)};
    SetShaderValue(lighting,GetShaderLocation(lighting,"extent"),&extent,SHADER_UNIFORM_VEC2);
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
    // Bound the extra fragment work and prioritize spells near the camera.
    V sparks[4]{},colors[4]{};
    float reach[4]={256,256,256,256};
    for(const auto& e:scene.spells) {
        float dist=distance2(e.x,e.z);
        if(dist>=reach[3] || !visible(e.x,e.z,2)) continue;
        int k=3;
        while(k && dist<reach[k-1]) {
            colors[k]=colors[k-1];sparks[k]=sparks[k-1];reach[k]=reach[k-1];--k;
        }
        reach[k]=dist;
        Color c=elementColor(e.element);
        float f=(e.moving?.64f:1.35f)*(.91f+.09f*sinf(clockTime*7+e.x))/255.f;
        colors[k]={c.r*f,c.g*f,c.b*f};
        sparks[k]={e.x,heightAt(e.x,e.z)+std::max(e.lift,.46f),e.z};
    }
    int sparkCount=0;
    while(sparkCount<4 && reach[sparkCount]<256) ++sparkCount;
    SetShaderValue(lighting,GetShaderLocation(lighting,"sparkCount"),&sparkCount,SHADER_UNIFORM_INT);
    SetShaderValueV(lighting,GetShaderLocation(lighting,"sparks[0]"),sparks,SHADER_UNIFORM_VEC3,4);
    SetShaderValueV(lighting,GetShaderLocation(lighting,"colors[0]"),colors,SHADER_UNIFORM_VEC3,4);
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
    drawSolids();
    EndShaderMode();
    for(int u:{slot,2,3,4,6,7,8,9,10,11,12,13,14,15}) {
        rlActiveTextureSlot(u);
        rlDisableTexture();
    }
    rlActiveTextureSlot(0);
    drawSpellFX();
    rlEnableBackfaceCulling();
    EndMode3D();
    if(filter) {
        EndTextureMode();
        renderHeroMask(hero);
        BeginTextureMode(output);
        BeginShaderMode(edgeFilter);
        SetShaderValueTexture(edgeFilter,GetShaderLocation(edgeFilter,"heroMask"),heroMask.texture);
        DrawTextureRec(rawScene.texture,{0,0,float(width),-float(height)},{},WHITE);
        EndShaderMode();
    }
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
    // Optional short comparison on local monsters only. Sample the same
    // frame before and after presentation, not the interpolated result twice.
    static FILE* beasts=std::getenv("DK_BEAST_PROFILE")?
        std::fopen("../build/world-regression/monster-walk.csv","w"):nullptr;
    if(beasts) {
        // Keep real frame numbers for detecting gaps, but don't spend the
        // sample budget in town, on loading screens or between encounters.
        static unsigned frame=0,sampled=0;
        bool present=false;
        for(size_t i=1;i<poses.list.size();++i) {
            const auto& a=scene.actors[i];
            const auto& b=poses.list[i];
            if(a.kind!=Beast || distance2(a.x,a.z)>sq(12)) continue;
            present=true;
            std::fprintf(beasts,"%u,%.6f,%u,%.4f,%u,%u,%d,%.5f,%.5f,%.5f,%.5f,%.4f,%.4f\n",
                frame,clockTime,tickId,tickAlpha,a.id,a.sprite,int(a.pose),a.x,a.z,b.x,b.z,b.stride,b.gait);
        }
        ++frame;
        if(present && ++sampled%60==0) std::fflush(beasts);
        if(sampled==3600) {std::fclose(beasts);beasts=nullptr;}
    }
    return ready=true;
}
}
