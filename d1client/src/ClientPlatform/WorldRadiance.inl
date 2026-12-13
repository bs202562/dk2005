// Light masks use additive blending with depth testing. Ground seals follow
// the same triangular height surface as the actors, including road inlays.
void lightMask(V p,V right,V up,int icon,Color color,float turn=0) {
    float x=icon%2*.5f+.25f,y=icon<2?.239f:.729f;
    float size=icon<2?.235f:.231f;
    auto corner=[&](float u,float v) {
        float a=cosf(turn)*u-sinf(turn)*v,b=sinf(turn)*u+cosf(turn)*v;
        V q=Vector3Add(p,Vector3Add(Vector3Scale(right,a),Vector3Scale(up,b)));
        vert(q,{x+size*u,y-size*v},color);
    };
    corner(-1,1);corner(1,1);corner(1,-1);corner(-1,-1);
}
void imprint(V at,float radius,float angle,Color color) {
    float c=cosf(angle),s=sinf(angle);
    auto put=[&](float u,float v) {
        float x=at.x+radius*(u*c-v*s),z=at.z+radius*(v*c+u*s);
        vert({x,heightAt(x,z)+.068f,z},{.25f+.241f*u,.236f+.231f*v},color);
    };
    for(int i=0;i<6;i++) for(int j=0;j<6;j++) {
        float l=i/3.f-1,t=j/3.f-1,r=l+1.f/3,b=t+1.f/3;
        put(l,t);put(r,t);put(r,b);put(l,b);
    }
}
void illumination() {
    if(!glimmer.id) return;
    rlSetTexture(glimmer.id);
    rlBegin(RL_QUADS);
    V dir=Vector3Normalize(Vector3Subtract(camera.position,camera.target));
    V right=Vector3Normalize(Vector3CrossProduct(camera.up,dir)),up=Vector3CrossProduct(dir,right);
    auto halo=[&](V p,float r,int icon,Color c,float angle) {
        lightMask(p,Vector3Scale(right,r),Vector3Scale(up,r),icon,c,angle);
    };
    int count=0;
    for(const Spell& e:scene.spells) {
        if(distance2(e.x,e.z)>sq(19) || !visible(e.x,e.z,2)) continue;
        if(++count>48) break;
        V origin{e.x,heightAt(e.x,e.z)+std::max(0.f,e.lift),e.z};
        float t=clockTime+e.x*.47f+e.z*.85f;
        Color hue=elementColor(e.element);
        if(e.moving) {
            if(e.lift<=0) origin.y+=.9f;
            halo(origin,.264f,e.element==Frost?2:3,alpha(hue,.89f),t*6);
            continue;
        }
        if(e.lift<.12f) imprint(origin,1.06f,t*.32f,alpha(hue,e.element==Radiance?.55f:.21f));
        switch(e.element) {
        case Flame:
            for(int j=0;j<6;j++) {
                float p=fmodf(t*1.45f+j*.41f,1.f);
                float a=t+j*2.4f;
                V v=Vector3Add(origin,polar(a,.28f,.43f+p*.58f));
                Color c=alpha(j%3?rgb(0xff4814):rgb(0xffb737),sinf(p*PI)*.73f);
                lightMask(v,Vector3Scale(right,.33f+.13f*p),{.083f*cosf(t*3+j),.48f+.31f*p,0},1,c,.17f*sinf(a));
            }
            break;
        case Blood:
            for(int i=0;i<3;i++) {
                float y=.4f+i*.31f;
                V p=Vector3Add(origin,{0,y,0});
                lightMask(p,{.86f,0,0},{0,.22f,.86f},3,alpha(hue,.47f),i*2.4f-t*3);
            }
            break;
        case Venom:
            for(int j=0;j<4;j++) {
                float u=fmodf(t*.66f+j*.25f,1.f);
                V p=Vector3Add(origin,polar(j*2.4f+u,.32f,.14f+.8f*u));
                halo(p,.35f+.49f*u,1,alpha(hue,.43f*(1-u)),t*.33f+j);
            }
            break;
        case Frost:
            halo(Vector3Add(origin,{0,.81f,0}),.64f+.06f*cosf(t*3),2,alpha(hue,.46f),t*.81f);
            break;
        default:
            halo(Vector3Add(origin,{0,.91f,0}),.69f,0,alpha(hue,.55f),t);
            break;
        }
    }
    for(const auto& a:poses.list) {
        if(a.kind>=Loot || distance2(a.x,a.z)>sq(14) || !visible(a.x,a.z,2)) continue;
        float u=unit(a.progress),pulse=sinf(PI*u);
        bool self=&a==&poses.list.front();
        V p=self?player:V{a.x,heightAt(a.x,a.z),a.z};
        float angle=a.turn;
        Color hue=elementColor(a.pose==Drain?Blood:a.element);
        if(a.pose==Cast || a.pose==Drain) {
            imprint(p,.96f,clockTime*.58f,alpha(hue,.14f+.28f*pulse));
            V hand=Vector3Add(p,polar(angle,.59f,1.2f+.23f*pulse));
            halo(hand,.46f*pulse,0,alpha(hue,pulse),-clockTime*2.3f);
        }
        if(a.pose==Slash && pulse>.04f)
            lightMask(Vector3Add(p,{0,1.22f-u*.32f,0}),{1.38f,0,0},{0,.23f,1.38f},
                      3,alpha(a.element==Neutral?rgb(0xffc576):hue,pulse),2.f-angle-u*3.17f);
    }
    for(int j=oz-12;j<=oz+12;j++) for(int i=ox-12;i<=ox+12;i++) {
        if(!inside(i,j) || !visible(i,j,2)) continue;
        float r=gateRadius[j*scene.width+i];
        if(r<=0) continue;
        V p{float(i),heightAt(i,j)+.113f,float(j)};
        // Keep the star and brass channels legible under the moving glow.
        lightMask(p,{r,0,0},{0,0,r},0,rgb(0x69ffea,tracery.id?49:183),clockTime*.31f);
        for(int k=0;k<3;k++) {
            V q=Vector3Add(p,{0,.51f+.17f*sinf(clockTime*2+k),0});
            lightMask(q,{r*.79f,0,0},{0,.25f,r*.77f},3,rgb(0x41efd7,112),2.09f*k+clockTime*1.71f);
        }
    }
    rlEnd();
    rlSetTexture(rlGetTextureIdDefault());
}
void motes() {
    if(scene.dark || scene.rain || scene.snow) return;
    if(region==Region::Catacomb) {
        for(const U& v:mapLights) {
            if(distance2(v.x,v.y)>sq(15) || !visible(v.x,v.y,1.f)) continue;
            float wave=clockTime*6.3f+v.x;
            V light{v.x,1.79f+.027f*sinf(wave),v.y};
            flare(light,.974f,alpha(rgb(0xff8127),.36f+.066f*sinf(wave)));
            flare(light,.41f,alpha(rgb(0xffcf69),.5f));
            for(int k=0;k<4;k++) {
                float t=fmodf(clockTime*.7f+.25f*k+v.x,1.f);
                V p{v.x+.142f*sinf(wave*.49f+k),light.y+t*.87f,v.y+.086f*cosf(k*2.4f)};
                flare(p,.041f,alpha(rgb(0xffc64b),1.f-t));
            }
        }
    }
    if(daylight<.96f) for(const auto& p:layout) {
        if(p.shape!=Shape::LampPost || distance2(p.x,p.z)>sq(14) || !visible(p.x,p.z,2)) continue;
        for(int sign:{-1,1}) {
            float d=sign*p.h*.141f;
            V v{p.x+d,heightAt(p.x,p.z)+p.h*.835f,p.z-d};
            flare(v,.71f,alpha(rgb(0xffb554),.36f*(1-daylight)));
            flare(v,.24f,alpha(rgb(0xffe5a0),.43f*(1-daylight)));
        }
    }
    if(region==Region::Tundra || region==Region::Glacier || region==Region::Cinder ||
       region==Region::Mine || region==Region::Grotto) {
        const bool cold=climate.y>.5f,fire=region==Region::Cinder;
        Color c=rgb(cold?0xd6f7ff:fire?0xff8c2a:0x6ad6d9);
        for(int z=oz-10;z<=oz+10;z++) for(int x=ox-10;x<=ox+10;x++) {
            if(!inside(x,z) || !visible(float(x),float(z),1.f)) continue;
            unsigned k=hash(37+x+z*scene.width);
            if(k%(cold?3:6)) continue;
            float cycle=clockTime*(.11f+.135f*rand01(k+3))+rand01(k);
            float age=cycle-floorf(cycle);
            float a=age*tau+rand01(k+7)*tau;
            V point={x+.27f*sinf(a)+age*(cold?1.4f:.36f),
                     cold?3.6f-4.f*age:fire?.15f+2.1f*age:.87f+.41f*sinf(a),
                     z+.28f*cosf(a)};
            float light=sq(sinf(PI*age))*unit((10.f-sqrtf(distance2(point.x,point.z)))*.29f);
            if(!cold) flare(point,.149f,alpha(c,.22f*light));
            flare(point,.023f+.023f*rand01(k+2),alpha(c,.83f*light));
        }
        return;
    }
    if(climate.x>.5f || climate.y>.5f) return;
    for(int z=oz-8;z<=oz+8;++z) for(int x=ox-8;x<=ox+8;++x) {
        if(!inside(x,z) || !visible(x,z,1) || samples[z*scene.width+x].grass<.48f) continue;
        unsigned k=hash(z*scene.width+x);
        if(k%7) continue;
        float t=clockTime*.83f+rand01(k)*tau;
        V p{x+.41f*sinf(t),heightAt(x,z)+.86f+.59f*sinf(t*1.65f),z+.45f*cosf(t)};
        float f=sq(std::max(0.f,sinf(t*2)))*(1-daylight*.41f);
        flare(p,.15f,alpha(rgb(0xb9fc78),.36f*f));
        flare(p,.044f,alpha(rgb(0xffef94),f));
    }
}
