#pragma once
#include <cmath>
#include <algorithm>

namespace World3D {
// Smooth the legacy sprite offsets only for presentation. Never predict
// past the last simulated position or write back to the network actor.
struct WalkMotion {
    float x=0,z=0,vx=0,vz=0,phase=0,weight=0;
    float startX=0,startZ=0,endX=0,endZ=0;
    unsigned lastTick=0;
    bool initialized=false;

    void update(float tx,float tz,float dt,bool locomotion,unsigned tick=0,float alpha=-1) {
        float dx=tx-x,dz=tz-z;
        if(!initialized || dt>.18f || dx*dx+dz*dz>2.25f || !locomotion) {
            startX=endX=x=tx; startZ=endZ=z=tz; vx=vz=weight=0;
            lastTick=tick;
            initialized=true;
            return;
        }
        if(dt<=0) return;
        if(alpha>=0) {
            // Present the interval between the last two simulation samples.
            if(tick!=lastTick) {
                startX=tick-lastTick==1 ? endX : x;
                startZ=tick-lastTick==1 ? endZ : z;
                endX=tx; endZ=tz; lastTick=tick;
            }
            dx=startX+(endX-startX)*alpha-x;
            dz=startZ+(endZ-startZ)*alpha-z;
            x+=dx; z+=dz;
        } else {
            // Exact solution of a critically damped spring with a held goal.
            const float k=31.f, decay=std::exp(-k*dt);
            auto advance=[&](float gap,float& speed) {
                float c=speed-k*gap;
                float step=gap+(c*dt-gap)*decay;
                speed=(speed-c*k*dt)*decay;
                if(step*gap<0 || std::abs(step)>=std::abs(gap) || std::abs(gap)<.001f) {
                    speed=0; return gap;
                }
                return step;
            };
            dx=advance(dx,vx); dz=advance(dz,vz);
            x+=dx; z+=dz;
        }
        float travel=std::sqrt(dx*dx+dz*dz);
        phase=std::fmod(phase+travel*4.15f,6.2831853f);
        const float goal=(std::min)(1.f,travel/(dt*1.35f));
        weight+=(goal-weight)*(1-std::exp(-(goal>weight?26.f:18.f)*dt));
    }
};
}
