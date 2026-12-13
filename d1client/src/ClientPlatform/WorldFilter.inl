// Resolve silhouettes before compositing text. Integrate across diagonal
// edges only when the corner contrast is high enough to produce stair steps.
const char* edgeShader=R"(#version 330
in vec2 fragTexCoord;
uniform sampler2D texture0;
uniform sampler2D heroMask;
out vec4 result;
float value(vec3 c) {return dot(c,vec3(.24,.64,.12));}
void main() {
    vec2 p=fragTexCoord,px=1./vec2(textureSize(texture0,0));
    vec3 center=texture(texture0,p).rgb;
    vec3 lt=texture(texture0,p-px*.75).rgb;
    vec3 rt=texture(texture0,p+vec2(px.x,-px.y)*.75).rgb;
    vec3 lb=texture(texture0,p+vec2(-px.x,px.y)*.75).rgb;
    vec3 rb=texture(texture0,p+px*.75).rgb;
    float a=value(lt),b=value(rt),c=value(lb),d=value(rb);
    float diff=max(max(a,b),max(c,d))-min(min(a,b),min(c,d));
    if(diff>.043) {
        vec2 axis=vec2(a+b-c-d,c+a-b-d);
        vec2 offset=axis*px/(max(abs(axis.x),abs(axis.y))+.029);
        vec3 along=.5*(texture(texture0,p-offset*.65).rgb+texture(texture0,p+offset*.65).rgb);
        vec3 smoothColor=mix(along,(lt+lb+rt+rb)*.25,.28);
        center=mix(center,smoothColor,smoothstep(.043,.24,diff)*.78);
    }
    float l=value(center);
    center=mix(vec3(l),center,1.075);
    center+=vec3(-.015,.006,.031)*(1.-smoothstep(.03,.47,l))*smoothstep(.005,.08,l);
    center*=1.055-.28*dot(p-.5,p-.5);
    // R marks the complete hero and G the hidden fragments. Test only
    // the outside silhouette, never the edge of a window or a wall.
    vec2 mask=texture(heroMask,p).rg;
    if(mask.g>.5) {
        float width=clamp(1./(px.y*310.),1.85,5.25);
        vec2 r=px*width;
        float coverage=0.,contrast=0.;
        for(int i=0;i<12;i++) {
            float phase=float(i)*.5235987756;
            vec2 q=vec2(cos(phase),sin(phase));
            coverage+=1.-texture(heroMask,p+q*r).r;
            contrast+=1.-texture(heroMask,p+q*r*1.55).r;
        }
        center=mix(center,vec3(.11,.054,.025),.88*smoothstep(.32,3.,contrast));
        center=mix(center,vec3(1.,.85,.42),smoothstep(.28,3.2,coverage));
    }
    result=vec4(center,1.);
})";
