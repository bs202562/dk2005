#version 330
// Each fragment predicts one row of a 4x4 luminance patch. The auxiliary
// target packs four rows in a 2x2 RGBA square, one square per logical pixel.
in vec2 fragTexCoord;
uniform sampler2D texture0;
uniform vec4 k[352];
out vec4 finalColor;

float luma(ivec2 pos)
{
    return dot(texelFetch(texture0,clamp(pos,ivec2(0),textureSize(texture0,0)-1),0).rgb,
               vec3(.27,.61,.12));
}

void main()
{
    ivec2 xy=ivec2(fragTexCoord*vec2(textureSize(texture0,0))*2.);
    ivec2 p=xy/2;
    int phase=(xy.x&1)+2*(xy.y&1);
    float c=luma(p);
    vec4 a=vec4(luma(p+ivec2(-1,-1)),luma(p+ivec2(0,-1)),
                luma(p+ivec2(1,-1)),luma(p+ivec2(-1,0)))-c;
    vec4 b=vec4(luma(p+ivec2(1,0)),luma(p+ivec2(-1,1)),
                luma(p+ivec2(0,1)),luma(p+ivec2(1,1)))-c;
    vec4 h[8];
    for (int i=0;i<8;i++)
        for (int j=0;j<4;j++)
        {
            int t=8*i+2*j;
            h[i][j]=max(0.,dot(a,k[t])+dot(b,k[t+1]));
        }
    vec4 g[6];
    for (int i=0;i<6;i++)
        for (int j=0;j<4;j++)
        {
            float r=0.;
            for (int t=0;t<8;t++) r+=dot(h[t],k[64+32*i+8*j+t]);
            g[i][j]=max(0.,r);
        }
    for (int j=0;j<4;j++)
    {
        float r=0.;
        for (int i=0;i<6;i++) r+=dot(g[i],k[256+24*phase+6*j+i]);
        finalColor[j]=clamp(c+r,0.,1.);
    }
}
