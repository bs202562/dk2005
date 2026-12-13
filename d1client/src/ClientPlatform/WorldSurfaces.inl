// The painterly swatches are split at the centre of each sheet. Crossfade
// opposing edges in narrow bands to keep the brush direction. Supply
// gradients before wrapping so the mip level does not jump at the seams.
R"(
uniform sampler2D winter;
uniform sampler2D lodge;
uniform sampler2D tracery;
uniform sampler2D bower;
uniform sampler2D detailSheet;
uniform int region;
const int MINE=1, GROTTO=2, GLACIER=3, TUNDRA=4, CRYPT=5, HALL=6, DRILL=7, CINDER=8, CATACOMB=9, ROOF=10, DAIS=11;
uniform sampler2D escarpment;
uniform sampler2D heath;
uniform sampler2D canopy;
uniform sampler2D reliquary;
uniform int painted;
vec3 panel(sampler2D sheet, vec2 tile, vec2 p) {
    vec2 t=fract(p);
    vec2 f=smoothstep(vec2(.86),vec2(1.),t);
    vec2 a=tile*.5+vec2(.078)+t*.408;
    vec2 b=a-.408;
    vec2 dx=dFdx(p)*.408,dy=dFdy(p)*.408;
    vec3 c=textureGrad(sheet,a,dx,dy).rgb;
    if (f.x>0.) c=mix(c,textureGrad(sheet,vec2(b.x,a.y),dx,dy).rgb,f.x);
    if (f.y>0.) {
        vec3 other=textureGrad(sheet,vec2(a.x,b.y),dx,dy).rgb;
        if (f.x>0.) other=mix(other,textureGrad(sheet,b,dx,dy).rgb,f.x);
        c=mix(c,other,f.y);
    }
    return c;
}
vec3 meadow(vec2 tile,vec2 p) {
    vec2 offset=fract(p)-.5;
    vec2 island=abs(offset);
    float f=smoothstep(.22,.47,max(island.x,island.y));
    vec3 a=panel(heath,tile,p);
    vec3 b=panel(heath,tile,mat2(.8,-.6,.6,.8)*p*1.09+vec2(.14,.38));
    return mix(a,b,.08+.84*f);
}
vec2 wallUV(vec3 v,vec3 n) {
    if(abs(n.y)>.707) return v.xz;
    vec2 side=abs(n.x)>.95?vec2(0.,1.):abs(n.z)>.95?vec2(1.,0.):
        vec2(.707107,n.x*n.z<0.?.707107:-.707107);
    return vec2(dot(v.xz,side),-v.y);
}
vec3 finishPaint(float id,vec3 n,vec3 dye) {
    vec2 wall=wallUV(pos,n);
    if(id<4.5) {
        vec3 paint=panel(tracery,vec2(0.),wall*vec2(.31,.33));
        return paint*(vec3(.38,.38,.43)+dye*1.22);
    }
    if(id<5.5) {
        // Roof caps are horizontal. Project onto both ground axes instead
        // of sampling one fixed row of shingles across the entire cap.
        vec2 slate=abs(n.y)>.9?mat2(.707,.707,-.707,.707)*pos.xz:
            vec2(dot(pos.xz,normalize(vec2(n.z,-n.x))),-pos.y);
        vec3 paint=panel(tracery,vec2(1.,0.),slate*vec2(.37,.49));
        return paint*(vec3(.64,.77,.84)+dye*1.04);
    }
    if(id<6.5) {
        vec3 paint=panel(canopy,vec2(1.,0.),wall*vec2(.73,.38));
        return dye*(.53+1.25*paint.r)+paint*.11;
    }
    if(id>8.1 && id<8.4) {
        vec2 axis=pos.xz+pos.y*vec2(.58,-.39);
        float scale=brush(axis*7.);
        float oxide=smoothstep(.46,.76,brush(axis*2.1)*.66+scale*.26+.16*brush(axis*39.));
        vec3 bare=dye*vec3(.86,1.,1.14)*(.79+.51*scale);
        return mix(bare,vec3(.53,.283,.148),oxide*.69);
    }
    // Blended planar projections stay continuous over faceted silhouettes.
    vec3 w=n*n; w*=w;
    w/=max(.001,w.x+w.y+w.z);
    if(id>9.5 || (id>8.5 && region==GROTTO)) {
        vec3 p=pos*vec3(.234,.281,.234);
        if(region==GLACIER) {
            vec3 ice=panel(winter,vec2(0.,1.),vec2(p.z,-p.y))*w.x+
                     panel(winter,vec2(0.,1.),vec2(p.x,-p.y))*w.z+
                     panel(winter,vec2(0.),p.xz)*w.y;
            return mix(ice,vec3(.81,.93,1.),smoothstep(-.23,.04,pos.y)*.61);
        }
        vec3 rock=panel(escarpment,vec2(0.),vec2(p.z,-p.y))*w.x+
                  panel(escarpment,vec2(0.),vec2(p.x,-p.y))*w.z+
                  panel(lodge,vec2(0.,1.),p.xz)*w.y;
        return rock*vec3(1.11,.96,.87)*(.84+.25*brush(pos.xz*1.3));
    }
    if(id>8.5) {
        // Fracture planes run through the mesh. Lichen grows on flat lips.
        vec3 p=pos*vec3(.357,.435,.357);
        vec3 stone=panel(escarpment,vec2(0.),vec2(p.z,-p.y))*w.x+
                   panel(escarpment,vec2(0.),vec2(p.x,-p.y))*w.z+
                   panel(escarpment,vec2(0.),p.xz)*w.y;
        float clusters=brush(pos.xz*2.8)*.37+brush(pos.xz*.74)*.36;
        vec3 moss=panel(escarpment,vec2(1.,0.),pos.xz*.49);
        float green=smoothstep(.59,1.04,uv.y*.78+clusters+.25*n.y);
        return mix(stone*vec3(.82,.9,.98),moss*vec3(.61,.82,.84),green);
    }
    vec3 coord=pos*(id<7.5?.51:.63);
    vec2 tile=id<7.5?vec2(0.):vec2(1.);
    vec3 paint=panel(canopy,tile,coord.xz)*w.y+
        panel(canopy,tile,vec2(coord.x,-coord.y))*w.z+
        panel(canopy,tile,vec2(coord.z,-coord.y))*w.x;
    if(id<7.5) {
        vec3 leaves=dye*(.28+paint.g*1.64);
        return mix(leaves,paint*vec3(.91,1.,1.21),.32*step(dye.r,dye.g));
    }
    return mix(dye*(.45+paint.g*1.15),paint,.44);
}
)"
