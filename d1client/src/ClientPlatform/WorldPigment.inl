R"(
// World-space material layers. The original art supplies road boundaries,
// corner weights, markings and local hue, not the final texel density.
vec3 masonry(vec2 x,vec3 low,vec3 high,float rough) {
    float warp=brush(x*1.16);
    vec2 grid=x+rough*.115*vec2(warp,brush(x*.85+15.3));
    grid.x+=.5*mod(floor(grid.y),2.);
    vec2 block=floor(grid),v=fract(grid)-.5;
    float grain=brush(x*vec2(3.7,5.9)),wear=brush(block*3.12);
    v.x*=.97;
    vec2 q=abs(v)-vec2(.416,.402)+.036*(grain-.5);
    float dist=.076-length(max(q,0.))-min(max(q.x,q.y),0.);
    float aa=clamp(length(fwidth(x))*.52,.004,.14);
    float inside=smoothstep(.004-aa,.018+aa,dist);
    float rim=1.-smoothstep(.032,.096+aa,dist);
    float facing=dot(normalize(sign(v)*(max(q,0.)+.00001)),vec2(-.53,-.85));
    float crack=1.-smoothstep(.003,.018+aa,abs(v.x+.63*v.y+.32*(grain-.5)));
    float shade=.86+.18*warp+.16*(grain-.5)+.34*rim*facing;
    shade-=.23*crack*step(.74,wear);
    vec3 rock=mix(low,high,clamp(.15+.55*wear+.28*warp+.21*(grain-.5),0.,1.));
    return mix(low*.53,rock*shade,inside);
}
vec3 paintedGround(vec2 p,vec3 texel) {
    vec2 street=vec2(p.x+p.y,p.x-p.y)*.707107;
    float l=dot(texel,vec3(.27,.59,.14));
    float broad=brush(p*.39+4.),mid=brush(p*1.53+broad);
    if(region!=0 && painted!=0) return realmGround(p,street,texel,broad,mid);
    vec2 flow=p+vec2(mid,broad)*.23;
    float chip=brush(flow*vec2(6.8,10.5));
    float stroke=brush(flow*vec2(13.,26.)+chip*1.2);
    float grass=smoothstep(.19,.66,tint.g+.34*(broad-.5)+.36*(mid-.5)+.19*(chip-.5));
    float dirt=smoothstep(.18,.82,tint.b+.24*(mid-.5));
    float wet=smoothstep(.043,.175,min(texel.b,texel.g)-texel.r)*(1.-smoothstep(.43,.72,l));
    vec3 blades=mix(vec3(.072,.217,.163),vec3(.51,.603,.234),
        clamp(.49*broad+.31*mid+.24*chip+.22*(stroke-.5),0.,1.));
    blades*=.86+.22*mid+.107*(chip-.5)+.11*(stroke-.5);
    blades+=vec3(.085,.091,.035)*smoothstep(.67,.89,stroke)*smoothstep(.36,.72,mid);
    blades=mix(blades,blades*vec3(.81,1.04,1.31),climate.w);
    vec3 soil=mix(vec3(.264,.164,.105),vec3(.79,.554,.281),.4*broad+.42*mid+.15*chip);
    soil*=.84+.26*stroke+.19*(chip-.5);
    vec3 grey=mix(vec3(.17,.212,.264),vec3(.36,.409,.441),.41*broad+.39*mid+.2*chip);
    vec3 paving,fine;
    if(painted!=0) {
        vec2 uv=street*.183+vec2(mid,broad)*.021;
        paving=panel(heath,vec2(0.,1.),uv)*vec3(.88,.94,1.04);
        fine=panel(heath,vec2(1.),street*vec2(.29,.41))*.86;
        vec2 patch=flow*.254+vec2(chip,mid)*.011;
        vec3 sod=meadow(vec2(0.),patch);
        blades=mix(blades,sod*vec3(.84,.88,1.)+vec3(.017,.049,.113),.83);
        soil=mix(soil,meadow(vec2(1.,0.),flow*.196),.85);
        // Break the ochre expanse into cool worn patches and warm ridges.
        if(dirt>.2 && grass<.7) {
            float wear=smoothstep(.36,.74,.54*broad+.27*mid+.19*stroke);
            vec3 gravel=panel(lodge,vec2(0.,1.),flow*.31);
            soil=mix(soil,gravel*vec3(.75,.83,.94),.18+.61*wear);
            soil*=.94+.14*chip;
        }
    } else {
        paving=masonry(street*vec2(1.21,1.84),vec3(.231,.256,.32),vec3(.56,.553,.486),1.);
        fine=masonry(street*vec2(2.8,4.36),vec3(.304,.242,.207),vec3(.715,.578,.396),1.);
    }
    float pave=smoothstep(.32,.62,broad*.55+.42*mid+.18*chip);
    vec3 ground=mix(grey*(.88+.24*stroke),paving,.73+.24*pave);
    ground=mix(ground,mix(soil,fine,.15*pave),dirt);
    ground=mix(ground,blades,grass);
    ground=mix(ground,paving*vec3(.8,.91,1.03),.86*climate.x);
    ground=mix(ground,vec3(.67,.81,.88)*(.75+.38*mid+.24*stroke),climate.y*.86);
    ground=mix(ground,soil*vec3(1.29,1.28,1.08),climate.z*.69);
    float marking=smoothstep(.29,.63,l)*(1.-grass);
    ground=mix(ground,texel,.05+.12*(1.-grass)+marking*.48);
    ground*=.84+.44*min(l,.7)+.13*(broad-.5);
    float channel=tint.a+.17*(mid-.5);
    wet=max(wet,smoothstep(.32,.65,channel));
    if(wet>.01) {
        float rip=brush(p*vec2(1.6,5.3)+vec2(timeOfWave*.37,timeOfWave*.1));
        vec3 bay=mix(vec3(.032,.207,.32),vec3(.18,.73,.69),broad*.55+rip*.45);
        bay+=vec3(.51,.68,.61)*smoothstep(.77,.87,rip);
        float shore=1.-smoothstep(.03,.22,abs(channel-.51+.046*sin(timeOfWave*1.47+mid*8.)));
        float wave=brush(p*vec2(4.,14.)+vec2(broad-timeOfWave*.54,timeOfWave*.76));
        bay+=vec3(.26,.51,.48)*smoothstep(.58,.96,wave)*(.18+.76*shore);
        bay=mix(bay,vec3(.74,.9,.8),shore*(.23+.68*rip));
        ground=mix(ground,bay,wet);
    }
    return ground;
}
)"
