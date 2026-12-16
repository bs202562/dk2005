#version 330
in vec2 fragTexCoord;
uniform sampler2D texture0;
uniform sampler2D prediction;
uniform sampler2D mask;
uniform sampler2D materials;
uniform sampler2D paintings;
uniform vec3 gain;
uniform vec3 bias;
out vec4 finalColor;

float luma(vec3 c) { return dot(c,vec3(.27,.61,.12)); }

// Atlas rectangles match Art4Renderer::load. Stay inside each individual
// portrait; the supplied sprite IDs define the order, including near duplicates.
vec3 painted(int id, ivec3 xyz, vec2 f)
{
    vec2 q=vec2(xyz.xy+256*ivec2(xyz.z&15,xyz.z>>4))/4096.;
    vec2 o,s;
    if (id>=133 && id<138)
    {
        int i=id-133;
        q+=f/vec2(52,53);
        return texture(paintings,(vec2(3672,3500)+vec2(i%3,i/3)*140.+2.+q*136.)/4096.).rgb;
    }
    if (id>=236)
    {
        int i=(id-236)%8;
        q+=f/vec2(144,44);
        vec2 coord=vec2(3272,3000)+.5*(vec2(414+(i/4)*797,150+(i%4)*219)
                         +(q-.5)*vec2(785,226));
        return texture(paintings,coord/4096.).rgb;
    }
    if (id<34)
    {
        o=vec2((id-32)*1448,0);
        s=vec2(1448,1086);
        q+=f/(id==32 ? vec2(800,600) : vec2(1024,768));
    }
    else if (id<43)
    {
        int i=id-34;
        s=vec2(360,456);
        o=vec2(2900,0)+s*vec2(i%3,i/3);
        q=(vec2(xyz.xy)+f)/vec2(xyz.z,xyz.z==30 ? 38 : xyz.z==110 ? 139 : 70);
    }
    else
    {
        int i=id-43,j=i/16;
        s=vec2(272,j==5 ? 440 : 336);
        o=vec2((j%3)*1088,1400+(j/3)*1344)+s*vec2(i%4,(i%16)/4);
        q+=f/(i>=72 && i<=77 ? vec2(110,150) : vec2(109,140));
    }
    vec2 inset=id<34 ? vec2(1) : vec2(5,6);
    return texture(paintings,(o+inset+q*(s-2.*inset))/4096.).rgb;
}

vec3 detail(int id,vec2 p,vec3 c)
{
    // Reflect at texture boundaries. The world coordinate wraps every 256
    // logical pixels, an integer number of periods even across tile caches.
    int i=id-1;
    vec2 tile=vec2((i/4)%2,i/8)*.5+vec2(i%2,(i/2)%2)*.25;
    vec2 period=id<=4 ? vec2(128,64) : id<=8 ? vec2(128) :
                id<=12 ? vec2(64) : vec2(128);
    if (id<=4)
    {
        // Periodic domain perturbation softens the reflected texture axes.
        p+=vec2(2.7,2.1)*sin(p.yx*.09817477)+4.*sin(p.yx*.02454369);
    }
    vec2 local=1.-abs(mod(p/period,2.)-1.);
    vec2 uv=tile+(.008+.984*local)*.25;
    vec3 raw=textureLod(materials,uv,0.).rgb;
    vec3 base=textureLod(materials,uv,4.).rgb;
    float light=luma(c);
    float relief=(luma(raw)-luma(base))/(luma(base)+.16);
    if (id>=13)
        return c+max(raw-.55*base,vec3(0.))*sqrt(light)*(.15+.35*c);
    float strength=id<=4 ? .77 : id<=8 ? .46 : .28;
    vec3 tint=(raw-luma(raw))*.12;
    return c+strength*(.07+c)*(clamp(relief,-.65,.9)+tint)*smoothstep(.005,.12,light);
}

// Directed by the animation pack. Project small details onto visible body
// and outfit pixels only. Keep the colour of equipped and dyed material.
vec3 character(ivec4 m,vec2 f,vec3 c,vec3 center)
{
    bool head=m.a<188;
    int n=(m.a-140)%48;
    int hero=n/8, d=n%8;
    int col=d>=5 ? 3 : min(d,4-d);
    vec2 pos=vec2(m.xy)-vec2(128.,0.)+f;
    if (d==3 || d==4 || d==5) pos.x=-pos.x;
    vec2 q;
    float opacity;
    if (head)
    {
        float w=hero>=4 ? .45 : .52;
        float h=hero>=4 ? .41 : .44;
        q=vec2(.5+w*pos.x/10.,.03+h*pos.y/11.);
        opacity=(1.-smoothstep(4.,6.,abs(pos.x)))*(1.-smoothstep(10.,13.,pos.y));
    }
    else
    {
        float top=hero>=4 ? .36 : .46;
        q=vec2(.5+pos.x/27.,mix(top,.93,(pos.y-10.)/25.));
        opacity=smoothstep(10.,14.,pos.y)*(1.-smoothstep(27.,35.,pos.y))
            *(1.-smoothstep(8.,13.,abs(pos.x)));
    }
    vec2 uv=(vec2(3272,1400)+(vec2(col,hero)+clamp(q,.012,.98))*vec2(200,266))/4096.;
    vec3 ink=textureLod(paintings,uv,0.).rgb;
    float light=clamp((luma(center)+.018)/(float(m.b)/255.+.018),.08,1.26);
    if (head)
    {
        vec3 face=ink*1.34*light;
        float amt=hero==1 || hero==2 ? .76 : .89;
        return mix(c,face,opacity*amt);
    }
    float cloth=luma(ink);
    vec3 brocade=(.09*light+c)*(.42+1.65*cloth)+ink*.12*light;
    return mix(c,brocade,opacity*.89);
}

void main()
{
    ivec2 size=textureSize(texture0,0);
    vec2 xy=fragTexCoord*vec2(size);
    ivec2 p=ivec2(xy);
    vec2 f=fract(xy);
    ivec4 m=ivec4(texelFetch(mask,p,0)*255.+.5);
    int id=m.a;
    if ((id>=32 && id<=137) || (id>=236 && id<=251))
    {
        vec3 paint=painted(id,m.rgb,f)*gain+bias;
        if (id>=236)
        {
            // The menu is normally centered over the 800x600 title painting.
            vec2 q=(xy-.5*(vec2(size)-vec2(800,600)))/vec2(800,600);
            vec3 back=id>=244 ? texture(paintings,(1.+q*vec2(1446,1084))/4096.).rgb
                              : vec3(.048,.029,.066);
            float coverage=smoothstep(.005,.078,max(paint.r,max(paint.g,paint.b)));
            paint=mix(back*gain+bias,paint,coverage);
        }
        if (id==33)
        {
            // Preserve the logo and action labels embedded in this edition.
            vec2 pos=vec2(m.xy+256*ivec2(m.z&15,m.z>>4))*vec2(.25,.1875);
            float logo=1.-smoothstep(0.,44.,max(pos.x-220.,pos.y-107.));
            float menu=1.-smoothstep(0.,48.,max(855.-pos.x,524.-pos.y));
            paint=mix(paint,texture(texture0,fragTexCoord).rgb,max(menu,logo));
        }
        finalColor=vec4(paint,1.);
        return;
    }
    ivec2 phase=ivec2(f*4.);
    ivec2 r=p*2+ivec2(phase.y&1,phase.y>>1);
    // Render textures have an inverted vertical axis in raylib.
    r.y=size.y*2-1-r.y;
    float estimate=texelFetch(prediction,r,0)[phase.x];
    vec3 center=texelFetch(texture0,p,0).rgb;
    vec3 smoothRGB=texture(texture0,fragTexCoord).rgb;
    float y=luma(smoothRGB);
    vec3 c=mix(smoothRGB,center,.16);
    // Reconstruct luminance after outfit dyeing, occlusion and night light.
    c+=(estimate-luma(c))*(.64+.36*c/(.08+luma(c)));
    if (id==18 || id==0) c=mix(c,center,.33);
    if (id>=1 && id<=16) c=detail(id,vec2(m.xy)+f,c);
    if (id>=140 && id<236) c=character(m,f,c,center);
    if (id==19)
    {
        // Retain the skill glyph and add engraved highlights to the icon.
        c=detail(12,vec2(m.xy)+f,c);
        c+=vec3(.14,.09,.02)*max(estimate-y,0.);
    }
    if (id>=24 && id<28)
    {
        vec2 q=(vec2(m.xy)+f)/36.;
        vec2 cell=vec2((id-24)%2,(id-24)/2);
        vec3 plate=texture(paintings,(vec2(3272,3500)+198.*cell+1.+q*196.)/4096.).rgb;
        float edge=max(abs(q.x-.5),abs(q.y-.5));
        // Use the original glyph's luminance and keep the familiar icon order.
        vec3 backing=mix(plate,vec3(1.),.2);
        vec3 glyph=backing*clamp(luma(c)*1.5,0.,1.)+c*.18;
        c=mix(glyph,plate,smoothstep(.433,.465,edge));
    }
    finalColor=vec4(c,1.);
}
