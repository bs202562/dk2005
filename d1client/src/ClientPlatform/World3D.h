#pragma once
#include <cstdint>
#include <vector>
#include <string>

// No raylib or Windows headers cross this boundary. Positions are in sectors,
// with integer coordinates at the centres of the original map cells.
namespace World3D {
enum Kind { Slayer, Vampire, Ousters, Citizen, Beast, Loot, Remains };
enum Pose { Rest, Run, Slash, Shoot, Cast, Drain, Stagger, Fall };
enum Element { Neutral, Frost, Flame, Venom, Blood, Radiance };
struct Actor {
    std::string name;
    Element element = Neutral;
    unsigned id = 0, style = 0, skill = 0, sprite = 0;
    unsigned moveRatio = 1; // simulation ticks per sprite offset in Creature.inf
    bool wolf = false, bat = false, emptyCorpse = false;
    int hp = -1;
    Kind kind = Slayer;
    Pose pose = Rest;
    int direction = 0;
    float x = 0, z = 0, progress = 0, health = 1;
    bool female = false, flying = false, selected = false, ranged = false, blade = false;
};
struct Tile {
    unsigned short image = 65535;
    unsigned char block = 0;
    bool portal = false;
};
struct Marker {
    unsigned id;
    Kind kind;
    int x, top, bottom, halfWidth;
    float depth;
};

struct Spell {
    float x,z,lift;
    Element element;
    bool moving;
    unsigned id=0;
};
enum Kit { Lamp, Hydrant, Pine, Ember, Ash, Barricade, Belfry, Cloister, Warden, Ranger, Nocturne, Verdant, Ghoul, Mantle, Rebecca, KitCount };
// Pixel positions are the MAP's upper-left corners. A zero viewpoint is
// the independent ground overlay layer. Only 1 and 2 encode wall slopes.
struct MapObject {
    unsigned key, sprite, group;
    int left, top, view, wall;
};
struct MapEffect {
    int left, top, view, frame, blend;
};
struct LayoutStats {
    int surfaces=0, walls=0, models=0, empty=0, outside=0, missing=0;
};
struct Scene {
    std::vector<MapObject> objects;
    std::vector<MapEffect> effects;
    bool (*objectPixels)(unsigned, int&, int&, std::vector<unsigned short>&) = nullptr;
    LayoutStats layout;
    int zone = -1, width = 0, height = 0;
    std::vector<Tile> cells;
    std::vector<Actor> actors;  // local player first
    std::vector<Marker> markers;
    std::vector<Spell> spells;
    // Transient messages from the legacy information pass, in UI coordinates.
    struct NoticeArea { int x,y,w,h; };
    std::vector<NoticeArea> notices;
    unsigned cooldownMs=0, durationMs=0;
    Element selectedElement=Neutral;
    std::string selectedName;
    bool skillReady=false;
    float hour = 12;
    bool dark = false, rain = false, snow = false, autoRun=false;
    // Copies one original 48x24 RGB565 tile, if resident.
    bool (*tilePixels)(unsigned id, unsigned short* dest) = nullptr;
};
// Opt into native rendering. The frame is borrowed until the next draw.
struct Frame {
    unsigned texture=0;
    int width=0, height=0;
    const unsigned short* background=nullptr;
};
void ConfigureDisplay(int resolutionPercent, int hudPercent);
Frame ConsumeFrame(int canvasWidth,int canvasHeight);
// Sample the rendered surface without changing the sector or its collision.
float GroundHeight(float x,float z);
bool SurfacesLoaded();
// Borrowed, current frame only. R is the avatar footprint, G the hidden
// part, for verifying the composited outline without relying on art colors.
unsigned HeroMaskTexture();
bool GarmentLoaded(Kind race);
Scene& Current();
void SetTick(unsigned tick, float fraction);
bool Enabled();
void Toggle();
void Invalidate();
void Shutdown();
void Orbit(float dx, float dy);
void Zoom(int steps);
void Direction(int right, int forward, int& dx, int& dz);
bool Ground(int screenX, int screenY, int& x, int& z);
const Marker* Pick(int screenX, int screenY);
const Actor* NearestInteraction();
unsigned CycleTarget(bool reverse=false);
unsigned LockedTarget();
void SetTarget(unsigned id);
bool Draw(unsigned short* dest, int pitchBytes, int width, int height);
}
