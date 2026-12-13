R"(
// Rectangular planks, tiles and brocade need their full repeat. Mirror about
// the joins and derive from unwrapped coordinates to avoid a seam in the mip.
vec3 fitted(vec2 tile,vec2 p) {
    vec2 f=1.-abs(mod(p,2.)-1.);
    return textureGrad(lodge,.5*tile+.003+.494*f,dFdx(p)*.494,dFdy(p)*.494).rgb;
}
vec3 hallFloor(vec2 p,vec2 street) {
    int tile=int(tint.g*255.+.5);
    if(tile==0) return fitted(vec2(1.),street*.286)*vec3(1.06,1.01,1.05);
    vec3 boards=fitted(vec2(0.),street*vec2(.182,.304))*vec3(.73,.72,.8);
    if(tile<=20) return boards;
    vec3 fabric=fitted(vec2(1.,0.),street*.237);
    vec3 green=vec3(.09,.156,.14)+fabric.rrg*vec3(.18,.41,.33);
    vec3 crimson=fabric*vec3(1.22,.97,.86)+vec3(.058,.03,.052);
    int unit=tile%10;
    if(unit==3 || unit==4) return tile<40?crimson:green;
    // The two triangles on either side of a carpet edge use successive
    // halves of a single diagonal. Preserve the original corner orientation.
    vec2 t=fract(p+.5);
    if(unit%2==0) t.x=1.-t.x;
    if(tile>40) t.y=1.-t.y;
    float edge=t.x+t.y-((tile<=30 || tile>50)?1.5:.5);
    bool inner=(unit==9 || unit==0 || unit==7 || unit==8);
    bool red=unit==1 || unit==2 || unit==9 || unit==0;
    vec3 fill=red?crimson:green;
    vec3 base=mix(inner?(red?green:crimson):boards,fill,smoothstep(-.04,.04,edge));
    float band=abs(edge);
    float aa=clamp(length(fwidth(p)),.008,.05);
    float thread=1.-smoothstep(.024,.024+aa,abs(band-.066));
    thread=max(thread,1.-smoothstep(.012,.012+aa,band));
    vec3 trim=mix(vec3(.22,.078,.024),vec3(.91,.596,.213),thread);
    return mix(trim,base,smoothstep(.103,.114+aa,band));
}
vec3 cavern(vec2 p,float broad,float grain) {
    vec3 sand=panel(lodge,vec2(0.,1.),p*.204+grain*.028);
    vec3 rock=panel(winter,vec2(1.),mat2(.83,-.56,.56,.83)*p*.24);
    float worn=smoothstep(.29,.83,broad*.63+grain*.32+.13*tint.r);
    return mix(rock*vec3(1.09,1.04,1.08),sand*vec3(.97,.98,.99),.18+.79*worn);
}
vec3 obsidian(vec2 p) {
    vec3 ice=panel(winter,vec2(1.,0.),p*.15);
    vec3 glass=panel(winter,vec2(1.),p*.26);
    float veins=smoothstep(.65,.87,ice.r);
    return glass.bgr*vec3(.34,.81,1.08)+vec3(.16,.60,.58)*veins*.7;
}
vec3 realmGround(vec2 p,vec2 street,vec3 source,float broad,float mid) {
    if(region==ROOF) {
        vec3 aggregate=panel(lodge,vec2(0.,1.),p*.21);
        vec3 tone=mix(vec3(.27,.294,.332),vec3(.512,.526,.52),.53*mid+.47*broad);
        vec2 seam=abs(fract(street*.25+.5)-.5)*4.;
        float line=smoothstep(.008,.029+length(fwidth(p)),min(seam.x,seam.y));
        return tone*(.72+.61*aggregate.g+.145*line);
    }
    if(region==DAIS) return panel(winter,vec2(1.),street*.17)*.58;
    if(region==HALL) return hallFloor(p,street)*(.91+.16*broad);
    if(region==CRYPT) return obsidian(p);
    if(region==CATACOMB) {
        // A fine brass fillet between the slabs. Studs anchor the corners.
        vec2 grid=street*.16667;
        vec3 slate=fitted(vec2(1.),grid);
        vec2 q=abs(fract(grid+.5)-.5)*6.;
        float dist=min(q.x,q.y);
        float aa=clamp(length(fwidth(p))*.72,.006,.072);
        float rim=1.-smoothstep(.083,.096+aa,dist);
        float band=1.-smoothstep(.011,.011+aa,abs(dist-.059));
        float stud=1.-smoothstep(.105,.105+aa,q.x+q.y);
        vec3 verdigris=mix(vec3(.168,.213,.212),vec3(.72,.45,.189),.51*mid+.49*broad);
        vec3 stone=slate*vec3(.89,.99,1.16)*(.79+.32*broad+.113*mid);
        vec3 line=mix(stone*.52,verdigris,max(band,stud));
        return mix(stone,line,max(stud,rim))*(.91+.36*source.r);
    }
    if(region==DRILL) {
        vec3 slab=fitted(vec2(1.),street*.183);
        vec3 sand=panel(lodge,vec2(0.,1.),p*.196);
        return mix(slab*vec3(1.14,1.07,1.),sand,.42*smoothstep(.52,.82,broad+.25*(mid-.5)));
    }
    if(region==MINE || region==GROTTO) return cavern(p,broad,mid);
    if(region==CINDER) {
        vec3 basalt=panel(winter,vec2(1.),p*.196+mid*.013);
        float heat=smoothstep(.22,.51,basalt.r-basalt.b);
        return basalt*vec3(1.14,.91,.94)+vec3(.78,.212,.041)*heat*(.74+.23*sin(2.*timeOfWave+broad*7.));
    }
    // Snow is near-neutral, ice is cyan, open water is substantially darker.
    float l=dot(source,vec3(.27,.59,.14));
    float frozen=smoothstep(.06,.16,source.b-source.r);
    float drift=smoothstep(.48,.83,l+.18*(broad-.5)+.12*(mid-.5));
    vec3 snow=panel(winter,vec2(0.),p*.118+vec2(mid,broad)*.016)*vec3(.72,.83,.94);
    vec3 ice=panel(winter,vec2(1.,0.),p*.136+mid*.009);
    ice*=mix(vec3(.64,.76,.92),vec3(.83,.85,.91),broad);
    float frost=smoothstep(.47,.78,broad*.61+mid*.25+drift*.24);
    vec3 ground=mix(ice,snow,max(drift,.56*frost));
    if(region==TUNDRA) {
        if(frozen<.9 && drift<.99) {
            vec3 soil=panel(lodge,vec2(0.,1.),p*.236)*vec3(.79,.9,1.05);
            ground=mix(soil,ground,max(frozen,drift));
        }
        float lake=(1.-smoothstep(.224,.36,l))*frozen;
        float ripple=brush(p*vec2(2.,7.)+vec2(timeOfWave*.07,timeOfWave*.15));
        vec3 pool=vec3(.045,.21,.31)+ice*vec3(.06,.12,.18)+vec3(.06,.11,.15)*ripple;
        ground=mix(ground,pool,lake);
    }
    float sparkle=smoothstep(.94,.99,brush(p*28.))*(.5+.5*sin(4.*timeOfWave+mid*37.));
    return ground*(.88+.18*broad+.10*(mid-.5))+sparkle*.23*drift;
}
vec3 realmInlay(vec2 p,vec3 art,float mask) {
    if(region==DAIS) {
        vec2 axis=vec2(p.x+p.y,p.x-p.y)*.707107;
        vec3 polish=panel(winter,vec2(1.),axis*.227);
        vec3 jewel=mask<.15?vec3(.94,.79,1.03):mask<.4?vec3(1.27,.63,.74):
            mask<.59?vec3(1.21,1.06,.71):vec3(.51,1.11,1.19);
        float boundary=min(abs(fract((p.x+p.y+4.)/6.)-.5),abs(fract((p.x-p.y+3.)/6.)-.5));
        float seam=1.-smoothstep(.001,.008+length(fwidth(p))*.069,boundary);
        return mix(polish*jewel*(.81+.29*brush(p*.48))+.031*art,vec3(.239,.166,.135),seam);
    }
    if(region==CATACOMB) {
        vec3 slab=fitted(vec2(1.),vec2(p.x+p.y,p.x-p.y)*.117851);
        float stain=brush(p*.9);
        return mix(slab*vec3(.68,.67,.77),vec3(.237,.022,.047)+art*vec3(.176,.12,.124),.52+.35*stain);
    }
    if(mask<.125) {
        float engraving=smoothstep(.11,.35,art.g);
        return obsidian(p)*(.86+.66*art.g)+vec3(.34,.63,.62)*engraving;
    }
    if(mask<.375) {
        vec3 moss=panel(escarpment,vec2(1.,0.),p*.427);
        vec3 gold=panel(lodge,vec2(0.,1.),p*.248);
        return mix(gold*vec3(1.23,1.16,.99),moss*.73,.49*brush(p*.91))*(.82+.57*art.r);
    }
    return panel(winter,vec2(1.),p*.25)*vec3(1.18,.92,.84);
}
)"
