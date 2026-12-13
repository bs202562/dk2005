#pragma once
#include "World3D.h"
#include "WalkMotion.h"
#include <unordered_map>

namespace World3D {
// A single presentation snapshot is shared by geometry, depth passes, spells,
// labels and picking. Nothing here writes into the authoritative scene.
struct VisualActor : Actor {
    float turn=0, gait=0, stride=0;
};
class ActorPresentation {
    struct Track {
        WalkMotion walk;
        unsigned style=0, tick=0, skill=0;
        unsigned stepTick=0,stepDuration=1;
        Kind kind=Slayer;
        Pose pose=Rest;
        float turn=0, from=0, to=0;
        bool present=false, self=false;
    };
    std::unordered_map<unsigned,Track> tracks;
    static bool locomotion(Pose p) {return p==Run || p==Rest;}
public:
    std::vector<VisualActor> list;
    void clear() { tracks.clear(); list.clear(); }

    void advance(const std::vector<Actor>& sources,float dt,unsigned tick,float fraction) {
        constexpr float pi=3.14159265359f;
        list.resize(sources.size());
        for(size_t i=0;i<sources.size();++i) {
            const auto& a=sources[i];
            auto& v=list[i];
            static_cast<Actor&>(v)=a;
            v.turn=(a.direction-2)*pi/4;
            v.stride=v.gait=0;
            if(a.kind>=Loot) continue;
            const bool local=i==0;
            auto& t=tracks[a.id];
            float dx=a.x-t.walk.endX,dz=a.z-t.walk.endZ;
            const bool reset=!t.walk.initialized || t.style!=a.style || t.kind!=a.kind ||
                local!=t.self || dt>.18f || (fraction>=0 && dx*dx+dz*dz>2.25f);
            if(reset) {
                t={};
                t.kind=a.kind;t.style=a.style;t.self=local;
                t.turn=v.turn;
            }
            t.present=true;
            t.turn+=std::remainder(v.turn-t.turn,2*pi)*(1-std::exp(-18.f*dt));
            v.turn=t.turn;
            if(!local && fraction<0) {
                // Still frames and model previews have no simulation timeline.
                t.walk.update(a.x,a.z,0,false);
                v.stride=a.pose==Run?1.f:0.f;
                t.walk.phase=std::fmod(t.walk.phase+dt*10*v.stride,2*pi);
                v.gait=t.walk.phase;
                continue;
            }
            auto& w=t.walk;
            if(local) w.update(a.x,a.z,dt,locomotion(a.pose),tick,fraction);
            else {
                // ActionMove deliberately repeats a pixel offset for MoveRatio
                // ticks. Hold the *segment* for those ticks, not the old pose.
                // Never extrapolate past an already received position.
                const bool changed=a.x!=w.endX || a.z!=w.endZ;
                if(reset || changed) {
                    if(!reset && tick-t.stepTick<t.stepDuration) {
                        // An earlier-than-expected correction or change of
                        // speed starts where the previous frame left off.
                        w.endX=w.x; w.endZ=w.z;
                    }
                    t.stepTick=tick;
                    t.stepDuration=a.pose==Run ? (std::max)(1u,a.moveRatio) : 1u;
                }
                float u=(std::min)(1.f,((tick-t.stepTick)+fraction)/t.stepDuration);
                // Advance WalkMotion only to the next distinct endpoint. Its
                // sample index is independent of repeated simulation ticks.
                w.update(a.x,a.z,dt,true,w.lastTick+unsigned(changed),u);
            }
            v.x=w.x; v.z=w.z;
            v.gait=w.phase;
            if(locomotion(a.pose)) {
                v.stride=w.weight;
                v.pose=w.weight>.025f?Run:Rest;
            }
            // Keep the first frame of a new attack, reaction or death. Only
            // interpolate consecutive samples of that same action instance.
            if(!local) {
                if(reset || a.pose!=t.pose || a.skill!=t.skill || a.progress<t.to || tick-t.tick>1)
                    t.from=t.to=a.progress;
                else if(tick!=t.tick) {
                    t.from=t.to; t.to=a.progress;
                }
                t.pose=a.pose;t.skill=a.skill;t.tick=tick;
                if(!locomotion(a.pose)) v.progress=t.from+(t.to-t.from)*fraction;
            }
        }
        // A hidden/despawned creature must never leave a ghost for the next
        // occupant of its object ID, even when the new position is close.
        for(auto it=tracks.begin();it!=tracks.end();) {
            if(!it->second.present) it=tracks.erase(it);
            else {it->second.present=false;++it;}
        }
    }
};
}
