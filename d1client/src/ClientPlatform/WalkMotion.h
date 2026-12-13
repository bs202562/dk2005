#pragma once
#include <cmath>
#include <algorithm>

namespace World3D {
// Smooth the legacy sprite offsets only for presentation. Never predict
// past the last simulated position or write back to the network actor.
constexpr float gaitRadiansPerCell=4.15f;
struct FootStep {
    float forward,lift;
};
// The planted ankle moves backwards at ground speed. During recovery a
// Hermite curve returns it to the front with the same endpoint velocity.
inline FootStep footStep(float phase,int side) {
    constexpr float pi=3.14159265f;
    float t=phase/pi+(side>0?1.5f:.5f);
    t-=2.f*std::floor(t*.5f);
    float length=pi/gaitRadiansPerCell;
    if(t<1.f) return {length*(.5f-t),0};
    float u=t-1.f;
    return {length*(-.5f-u+u*u*(6.f-4.f*u)),.205f*16.f*u*u*(1-u)*(1-u)};
}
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
        phase=std::fmod(phase+travel*gaitRadiansPerCell,6.2831853f);
        const float goal=(std::min)(1.f,travel/(dt*1.35f));
        weight+=(goal-weight)*(1-std::exp(-(goal>weight?26.f:18.f)*dt));
    }
};
}
