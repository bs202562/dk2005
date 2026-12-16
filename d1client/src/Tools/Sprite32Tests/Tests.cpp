#include <algorithm>
#include "ClientPlatform/RaylibWindow.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
#include "FrameLib/CFramePack.h"
#include "SpriteLib/CSpritePack.h"
#include "SpriteLib/CIndexSpritePack.h"
#include "SpriteLib/CShadowSprite.h"
#include "SpriteLib/Draw32.h"
#include "SpriteLib/CFilter.h"
#include "SpriteLib/Light32.h"
#include "Tools/ISpriteEditor/RaylibSpriteSource.h"

using namespace Sprite32;

bool checkWindow();
bool beginHD();
bool measureHD(const char*,const Pixel*,int,int,const Art4::Sample*);
static bool hd=false;
static void saveHD(const char* file,CPixelSurface& surface)
{
    if (!hd) return;
    if (!ClientPlatform::ExportHD(file,surface.Resolve32(),surface.GetWidth(),surface.GetHeight(),
                                  surface.MaterialData()))
    {
        std::fprintf(stderr,"Failed to render %s\n",file);
        std::exit(1);
    }
}
bool writeRgba(const char*, const Pixel*, int, int);

#define CHECK(condition) do { if (!(condition)) { std::fprintf(stderr, "Line %d failed: %s\n", __LINE__, #condition); std::exit(1); } } while (false)

static bool same(Pixel a, Pixel b) { return std::memcmp(&a,&b,sizeof(Pixel)) == 0; }

static void decoder()
{
    for (unsigned i = 0; i < 65536; ++i) CHECK(pack(expand(Word(i))) == i);
    CHECK(expand(0xffff).g == 255 && expand(0x20).g == 4);
    Word row[] = {1,1,3,0,0xf800,0xffff};
    Source src{Kind::Color,5,1,{{row,6}}};
    Frame out;
    CHECK(convert(src,out));
    CHECK(!out[0].a && out[1].a == 255 && !out[1].r && out[2].r == 255 && !out[4].a);
    src.rows[0].length = 5;
    CHECK(!convert(src,out));
    src.rows[0].length = 6;
    src.width = 2;
    CHECK(convert(src,out) && out.size() == 2 && out[1].a);
    Word alpha[] = {1,0,2,0x1010,0xffff,0x2000,0};
    CHECK(convert({Kind::Alpha,2,1,{{alpha,7}}},out));
    CHECK(out[0].a == 128 && out[1].a == 255);
    CHECK(same(blend(out[0],out[1]),{128,128,128,255}));
    Word dye[] = {1,0,1,0x0207,1,0x07e0};
    CHECK(convert({Kind::Indexed,2,1,{{dye,6}}},out));
    CHECK(out[0].r == 2 && out[0].g == 7 && out[0].b == Dye && out[1].g == 255);
    Frame rampPixels{expand(0x2104),expand(0x2104),expand(0x2925),{},expand(0xf800)};
    restoreGradients(rampPixels,5);
    CHECK(!same(rampPixels[1],expand(0x2104)) && !rampPixels[3].a && rampPixels[4].r == 255);
    std::vector<Byte> wrapped(259,12);
    wrapped[0] = 1; wrapped[1] = 20; wrapped[2] = 0;
    CHECK(convert({Kind::PalColor,281,1,{{wrapped.data(),259}}},out));
    CHECK(out[275].b == Pal && !out[276].b);
}

static void surfaces()
{
    CSpriteSurface src, dest;
    CHECK(src.InitOffsurface(7,3) && dest.InitOffsurface(9,4));
    src.FillSurface(0);
    dest.FillSurface(0xf800);
    src.SetTransparency(0);
    const Pixel color{109,13,122,255};
    src.Canvas32()[8] = color;
    auto* mirror = static_cast<WORD*>(src.GetSurfacePointer());
    mirror[src.GetSurfacePitch()/2 + 1] = pack(color);
    POINT offset{2,1};
    RECT area{0,0,7,3};
    dest.Blt(&offset,&src,&area);
    CHECK(same(dest.Resolve32()[21],color) && dest.Resolve32()[20].r == 255);
    mirror[src.GetSurfacePitch()/2 + 1] = 0x07e0;
    CHECK(same(src.Resolve32()[8],expand(0x07e0)));
    RECT moved{1,0,8,3};
    POINT position{0,1};
    dest.BltNoColorkey(&position,&dest,&moved);
    CHECK(same(dest.Resolve32()[29],color));
    RECT box{2,3,3,4};
    dest.BltColorAlpha(&box,0xffff,15);
    CHECK(same(dest.Resolve32()[29],blend({255,255,255,128},color)));
    dest.FillSurface(0);
    CHECK(same(dest.Resolve32()[29],{0,0,0,255}));
    CFilter grid;
    grid.Init(2,2);
    grid.SetFilter(0,0,0);
    grid.SetFilter(1,0,32);
    grid.SetFilter(0,1,32);
    grid.SetFilter(1,1,0);
    const int widths[]{4,5}, heights[]{2,2};
    dest.FillSurface(0xffff);
    illuminate(dest,grid,widths,heights);
    const auto light = dest.Resolve32();
    CHECK(light[0].r == 0 && light[8].r == 255 && light[27].r == 255 && light[35].r == 0);
    CHECK(light[4].r == 141 && light[4].r == light[4].g);
    CHECK(light[9].r == 64 && light[18].r == 191);
    RECT fade{4,0,5,1};
    dest.GammaBox565(&fade,16);
    CHECK(dest.Resolve32()[4].r == 71 && light[8].r == 255);
}

static void assets(const std::string& root)
{
    SpriteSource editor;
    for (const char* name : {"UI.spk","tile.spk","ImageObject.spk","Creature.ispk","Addon.ispk",
                             "Ousters.ispk","Creature.sspk","Effect.aspk","effectscreen.spk"})
    {
        CHECK(editor.Open((root+name).c_str()));
        int w=0,h=0;
        Frame pixels;
        CHECK(editor.Read(0,w,h,pixels) && int(pixels.size()) == w*h);
        CHECK(std::any_of(pixels.begin(),pixels.end(),[](Pixel c) { return c.a; }));
        std::printf("%s %d x %d, %d frames\n",name,w,h,editor.Count());
        if (std::strcmp(name,"effectscreen.spk")==0) CHECK(editor.Read(2659,w,h,pixels));
        if (std::strcmp(name,"Creature.ispk")==0)
        {
            Frame other;
            CHECK(editor.Read(0,w,h,other,30));
            bool changed = false;
            for (size_t i=0; i<pixels.size(); ++i)
            {
                CHECK(other[i].a == pixels[i].a);
                changed |= !same(other[i],pixels[i]);
            }
            CHECK(changed);
        }
    }
}

struct Layer
{
    CIndexSpritePack images;
    CCreatureFramePack frames;
    Layer(const std::string& base)
    {
        CHECK(images.LoadFromFileRunning((base+".ispk").c_str(),true));
        ivfstream input((base+".cfpk").c_str(),std::ios::binary);
        CHECK(input.is_open() && frames.LoadFromFile(input));
    }
    void draw(CSpriteSurface& scene, int type, int direction, POINT origin)
    {
        auto& pose = frames[type][0][BYTE(direction)][0];
        CHECK(pose.GetSpriteID() < images.GetSize());
        POINT pt{origin.x+pose.GetCX(),origin.y+pose.GetCY()};
        auto& sprite = images[pose.GetSpriteID()];
        scene.BltIndexSprite(&pt,&sprite);
        CHECK(sprite.image32.key);
    }
};

// Replay distinct frames rather than counting repeated timing holds as motion.
static void motion(Layer& vampire, Layer& gear, Layer& ousters)
{
    CSpriteSurface scene;
    CHECK(scene.InitOffsurface(8*74,4*108));
    scene.FillSurface(0x1083);
    const int types[]={6,7,1,1};
    for (int row=0;row<4;row++)
    {
        Layer& layer=row<2 ? vampire : row==2 ? ousters : gear;
        auto& actions=layer.frames[types[row]];
        const BYTE d=BYTE(row==0 ? 1 : row==2 ? 3 : 2);
        CHECK(actions.GetSize()>1 && actions[1].GetSize()>d);
        auto& move=actions[1][d];
        unsigned previous=~0u;
        int number=0;
        for (int f=0;f<move.GetSize() && number<8;f++)
        {
            const auto id=move[f].GetSpriteID();
            if (previous==id) continue;
            previous=id;
            auto draw=[&](int t) {
                auto& sequence=layer.frames[t][1][d];
                CHECK(f<sequence.GetSize());
                const auto& pose=sequence[f];
                CHECK(pose.GetSpriteID()<layer.images.GetSize());
                POINT p{number*74+13+pose.GetCX(),row*108+75+pose.GetCY()};
                scene.BltIndexSprite(&p,&layer.images[pose.GetSpriteID()]);
            };
            CIndexSprite::SetUsingColorSet(405,row%2 ? 750 : 120);
            if (row==3) draw(2);
            draw(types[row]);
            if (row==2) draw(0);
            if (row==3) draw(11);
            ++number;
        }
        CHECK(number==8);
    }
    const auto* m=scene.MaterialData();
    CHECK(m);
    int heads=0;
    for (int row=0;row<4;row++)
        for (int i=0;i<8;i++)
        {
            int count=0;
            for(int y=row*108;y<(row+1)*108;y++)
                for(int x=i*74;x<(i+1)*74;x++)
                {
                    const auto id=m[y*scene.GetWidth()+x].id;
                    if (id>=Art4::Head && id<Art4::Chest) ++count;
                }
            if (count>=12) ++heads;
        }
    std::printf("HD4 moving head coverage %d/32\n",heads);
    CHECK(heads>=28);
    saveHD("Motion4x.png",scene);
}

static void spells(const std::string& root)
{
    CTypePack<CAlphaSpritePal> frames;
    MPalettePack colors;
    CHECK(frames.LoadFromFileRunning((root+"Effect.aspk").c_str()));
    CHECK(colors.LoadFromFileRunning((root+"Effect.ppk").c_str()));
    CSpriteSurface scene;
    CHECK(scene.InitOffsurface(4*112,3*112));
    scene.FillSurface(0x1083);
    const WORD ids[]={38,750,2210,3755,5282,6017,7488,8397,9977,10538,12916,14417};
    const WORD palettes[]={316,425,444,475};
    for (int i=0;i<12;++i)
    {
        CHECK(ids[i]<frames.GetSize() && palettes[i%4]<colors.GetSize());
        auto& frame=frames[ids[i]];
        POINT p{i%4*112+(112-frame.GetWidth())/2,i/4*112+(112-frame.GetHeight())/2};
        scene.BltAlphaSpritePal(&p,&frame,colors[palettes[i%4]]);
    }
    const auto* m=scene.MaterialData();
    CHECK(m);
    int effects=0;
    for (int i=0;i<scene.GetWidth()*scene.GetHeight();++i)
        if (m[i].id>=Art4::Fire && m[i].id<=Art4::Arcane) ++effects;
    CHECK(effects>100);
    saveHD("Spells4x.png",scene);
}

static void layers(const std::string& root, bool verifyArchive)
{
    CSpriteSurface scene;
    const bool hasVampire = _access((root+"vampire.ispk").c_str(),0) == 0;
    CHECK(scene.InitOffsurface(8*96,(hasVampire ? 6 : 4)*104));
    scene.FillSurface(0x2126);
    Layer body(root+"Creature"), gear(root+"Addon"), ousters(root+"Ousters");
    std::unique_ptr<Layer> vampire;
    if (hasVampire) vampire.reset(new Layer(root+"vampire"));
    CShadowSpritePack shadows;
    CHECK(shadows.LoadFromFileRunning((root+"Creature.sspk").c_str()));
    CCreatureFramePack shadowFrames;
    ivfstream f((root+"CreatureShadow.cfpk").c_str(),std::ios::binary);
    CHECK(f.is_open() && shadowFrames.LoadFromFile(f));
    for (int d=0; d<8; ++d)
    {
        POINT origin{d*96+26,71};
        for (int i=0; i<scene.GetHeight()/104; ++i, origin.y+=104)
        {
            CIndexSprite::SetUsingColorSet(405, i == 2 ? 120 : 750);
            CIndexSprite::SetUsingColorSetOnly(2,390);
            auto& shadow = shadowFrames[0][0][BYTE(d)][0];
            POINT pt{origin.x+shadow.GetCX(),origin.y+shadow.GetCY()};
            if (i==0)
            {
                scene.BltShadowSpriteDarkness(&pt,&shadows[shadow.GetSpriteID()],1);
                body.draw(scene,0,d,origin);
            }
            else if (i==3)
            {
                CIndexSprite::SetUsingColorSet(375,675);
                CIndexSprite::SetUsingColorSetOnly(2,465);
                CIndexSprite::SetUsingColorSetOnly(3,750);
                ousters.draw(scene,1,d,origin);
                ousters.draw(scene,0,d,origin);
            }
            else if (i>=4)
            {
                CIndexSprite::SetUsingColorSet(405, i == 4 ? 120 : 750);
                vampire->draw(scene,i+2,d,origin);
            }
            else
            {
                gear.draw(scene,2,d,origin);
                gear.draw(scene,1,d,origin);
                CIndexSprite::SetUsingColorSet(375,375);
                gear.draw(scene,11,d,origin);
            }
        }
    }
    auto& first = body.images[0];
    if (verifyArchive)
    {
        Archive packFile;
        CHECK(packFile.open("Sprites.d32"));
        Frame record;
        CHECK(packFile.read(first.image32.key,first.GetWidth()*first.GetHeight(),record));
        CHECK(!packFile.read(first.image32.key,1,record));
        Source live{Kind::Indexed,first.GetWidth(),first.GetHeight()};
        for (WORD y=0; y<first.GetHeight(); ++y)
            live.rows.push_back({first.GetPixelLine(y),first.image32.lengths[y]});
        Frame direct;
        CHECK(convert(live,direct) && direct.size() == record.size());
        CHECK(!std::memcmp(direct.data(),record.data(),record.size()*sizeof(Pixel)));
        CIndexSpritePack items;
        CHECK(items.LoadFromFileRunning((root+"../Ui/spk/Item.ispk").c_str(),true));
        auto& last = items[WORD(items.GetSize()-1)];
        CHECK(preview(last,direct));
        CHECK(packFile.read(last.image32.key,last.GetWidth()*last.GetHeight(),record));
        if (vampire)
        {
            auto& pose = vampire->frames[6][0][0][0];
            auto& sprite = vampire->images[pose.GetSpriteID()];
            CHECK(packFile.read(sprite.image32.key,sprite.GetWidth()*sprite.GetHeight(),record));
        }
    }
    const auto pixels = scene.Resolve32();
    int precise = 0;
    for (int i=0;i<scene.GetWidth()*scene.GetHeight();++i)
        if (!same(pixels[i],expand(pack(pixels[i])))) ++precise;
    CHECK(precise > 1000);
    std::printf("Pixels beyond RGB565: %d\n",precise);
    CHECK(writeRgba("Sprite32Layers.png",pixels,scene.GetWidth(),scene.GetHeight()));
    CHECK(scene.SaveToBMP("Sprite32Layers.bmp"));
    saveHD("Layers4x.png",scene);
    if (hd) CHECK(measureHD("Heroes.png",pixels,scene.GetWidth(),scene.GetHeight(),scene.MaterialData()));

    if (hd && vampire) motion(*vampire,gear,ousters);
    CSpriteSurface clipped;
    CHECK(clipped.InitOffsurface(45,79));
    clipped.FillSurface(0xf81f);
    POINT p{-6,-1};
    RECT clip{4,3,17,49};
    clipped.SetClip(&clip);
    clipped.BltIndexSprite(&p,&first);
    Frame source;
    CHECK(preview(first,source));
    const auto actual=clipped.Resolve32();
    for (int y=0;y<79;++y)
        for (int x=0;x<45;++x)
        {
            auto expected=expand(0xf81f);
            if (x>=4 && x<17 && y>=3 && y<49)
            {
                const auto c=source[(y+1)*first.GetWidth()+x+6];
                if (c.a) expected = c;
            }
            CHECK(same(actual[y*45+x],expected));
        }
    // A wardrobe change must invalidate the dynamic color, not the shape.
    auto& dye = gear.images[gear.frames[1][0][2][0].GetSpriteID()];
    CIndexSprite::SetUsingColorSet(405,120);
    Frame red, blue;
    CHECK(preview(dye,red));
    CIndexSprite::SetUsingColorSet(405,750);
    CHECK(preview(dye,blue));
    CHECK(!std::equal(red.begin(),red.end(),blue.begin(),same));
    for (size_t i=0; i<red.size(); ++i) CHECK(red[i].a == blue[i].a);
}

// Regression fixture for the bundled vampire village map. Its object list
// contains static buildings and shadows only. Exercise real tile scrolling,
// split walls and view order, including sprites clipped by the viewport.
static void village(std::ifstream& map, const std::vector<WORD>& cells, CSpritePack& tiles,
                    const std::string& root)
{
    struct Object { int type,id,x,y,depth; };
    auto read=[&](int bytes) {
        int n=0;
        CHECK(map.read(reinterpret_cast<char*>(&n),bytes));
        return n;
    };
    int count=read(4);
    CHECK(count>=0 && count<=65535);
    std::vector<Object> objects;
    for (int i=0;i<count;i++)
    {
        int type=read(1);
        CHECK(type==3 || type==4);
        map.seekg(13,std::ios::cur);
        Object o{type,read(2),read(4),read(4),read(2)};
        read(2);
        int cellsUsed=read(2);
        map.seekg(cellsUsed*4,std::ios::cur);
        objects.push_back(o);
    }
    std::stable_sort(objects.begin(),objects.end(),[](Object a,Object b) {
        return a.depth<b.depth;
    });
    CSpritePack walls;
    CShadowSpritePack shadows;
    CHECK(walls.LoadFromFileRunning((root+"ImageObject.spk").c_str(),true));
    CHECK(shadows.LoadFromFileRunning((root+"ImageObject.sspk").c_str()));
    CSpriteSurface ground, scene;
    const int w=480,h=288, tx=56,ty=28;
    CSpritePack misc;
    CHECK(misc.LoadFromFileRunning((root+"Etc.spk").c_str(),true));
    CHECK(ground.InitOffsurface(w+48,h+24) && scene.InitOffsurface(w,h));
    for(int y=0;y<=h/24;++y)
        for(int x=0;x<=w/48;++x)
        {
            WORD id=cells[((ty+y)*128+tx+x)*2];
            CHECK(id==0xffff || id<tiles.GetSize());
            POINT p{x*48,y*24};
            ground.SetTerrainOrigin((tx+x)*48,(ty+y)*24);
            ground.BltSprite(&p,id==0xffff ? &misc[2] : &tiles[id]);
        }
    RECT src{8,4,w+8,h+4};
    POINT p{0,0};
    scene.BltNoColorkey(&p,&ground,&src);
    CHECK(ground.MaterialData() && scene.MaterialData());
    CHECK(!std::memcmp(scene.MaterialData(),ground.MaterialData()+4*(w+48)+8,w*sizeof(Art4::Sample)));
    for (auto o:objects)
    {
        POINT point{o.x-tx*48-8,o.y-ty*24-4};
        scene.SetTerrainOrigin(o.x,o.y);
        if (o.type==3 && o.id<walls.GetSize()) scene.BltSprite(&point,&walls[WORD(o.id)]);
        if (o.type==4 && o.id<shadows.GetSize()) scene.BltShadowSpriteDarkness(&point,&shadows[WORD(o.id)],1);
    }
    CHECK(writeRgba("Village.png",scene.Resolve32(),w,h));
    saveHD("Village4x.png",scene);
}

static void interfaceArt(const std::string& images)
{
    const auto root=images+"../Ui/spk/";
    CSpritePack title,buttons,hover,faces,npcs,skills,pets;
    auto open=[&](CSpritePack& p,const char* name) {
        CHECK(p.LoadFromFileRunning((root+name+".spk").c_str(),true));
    };
    open(title,"Title"); open(buttons,"TitleMenuDefault"); open(hover,"TitleMenuSelect");
    open(faces,"Face"); open(npcs,"NpcFace"); open(skills,"SkillIcon");
    open(pets,"PetFace");
    CSpriteSurface menu, portraits;
    CHECK(menu.InitOffsurface(800,600));
    POINT origin{};
    menu.BltSprite(&origin,&title[0]);
    CHECK(menu.MaterialData() && menu.MaterialData()[500].id==Art4::Title);
    for (int i=0;i<4;++i)
    {
        POINT p{327,310+i*52};
        menu.BltSprite(&p,i==0 ? &hover[0] : &buttons[WORD(i)]);
        CHECK(menu.MaterialData()[(p.y+22)*800+p.x+70].id==Art4::Button+8+(i==0?4:i));
    }
    saveHD("Title4x.png",menu);
    CHECK(measureHD("Menu.png",menu.Resolve32(),800,600,menu.MaterialData()));
    CHECK(portraits.InitOffsurface(366,324));
    portraits.FillSurface(0x1063);
    for(int i=0;i<9;++i)
    {
        POINT p{8+57*(i%3),8+72*(i/3)};
        portraits.BltSprite(&p,&faces[WORD(i)]);
        CHECK(portraits.MaterialData()[(p.y+35)*366+p.x+27].id==Art4::Party+i);
    }
    for(int i=1;i<=90;++i)
    {
        POINT p{190,8};
        portraits.BltSprite(&p,&npcs[WORD(i)]);
        CHECK(portraits.MaterialData()[78*366+244].id==Art4::Npc+i-1);
    }
    portraits.FillSurface(0x1063);
    for(int i=0;i<9;++i)
    {
        POINT p{8+57*(i%3),8+72*(i/3)};
        portraits.BltSprite(&p,&faces[WORD(i)]);
    }
    POINT npc{190,8};
    portraits.BltSprite(&npc,&npcs[WORD(37)]);
    for(int i=0;i<2;++i)
    {
        POINT pet{305,22+58*i};
        portraits.BltSprite(&pet,&pets[WORD(i*4)]);
        CHECK(portraits.MaterialData()[(pet.y+26)*366+pet.x+26].id==133+i*4);
    }
    for(int i=0;i<4;++i)
        for(int j=0;j<4;++j)
        {
            POINT p{194+i*41,156+j*41};
            portraits.BltSprite(&p,&skills[WORD(i*96+j)]);
        }
    for(int i=0;i<2;++i)
    {
        POINT p{18,226+i*44};
        portraits.BltSprite(&p,i==0 ? &buttons[WORD(2)] : &hover[WORD(0)]);
    }
    saveHD("Interface4x.png",portraits);
}

// Compare the original blitters and block lighting with the new renderer
// using the same map cells, sprite IDs, palette choices and light samples.
static void night(const std::string& root)
{
    std::ifstream map(root+"../Map/vampire_village.map",std::ios::binary);
    CHECK(map);
    for (int fixedBytes : {4,2,8})
    {
        unsigned n=0;
        map.read(reinterpret_cast<char*>(&n),4);
        CHECK(n < 4096);
        map.seekg(n+fixedBytes,std::ios::cur);
    }
    WORD size[2]{};
    map.read(reinterpret_cast<char*>(size),4);
    CHECK(size[0]==128 && size[1]==128);
    std::vector<WORD> cells(size[0]*size[1]*2);
    CHECK(map.read(reinterpret_cast<char*>(cells.data()),cells.size()*2));

    constexpr int w=384, h=240;
    CSpriteSurface scene;
    CHECK(scene.InitOffsurface(w,h));
    std::vector<WORD> original(w*h);
    CSpritePack tiles;
    CHECK(tiles.LoadFromFileRunning((root+"tile.spk").c_str(),true));
    for (int y=0; y<10; ++y)
        for (int x=0; x<8; ++x)
        {
            const WORD id=cells[((35+y)*size[0]+61+x)*2];
            CHECK(id < tiles.GetSize());
            auto& tile=tiles[id];
            CHECK(tile.GetWidth()==48 && tile.GetHeight()==24);
            POINT pos{x*48,y*24};
            tile.Blt(&original[pos.y*w+pos.x],w*2);
            scene.SetTerrainOrigin((61+x)*48,(35+y)*24);
            scene.BltSprite(&pos,&tile);
        }

    const bool hasVampire = _access((root+"vampire.ispk").c_str(),0) == 0;
    Layer body(root+(hasVampire ? "vampire" : "Creature"));
    Layer gear(root+"Addon"), ousters(root+"Ousters");
    auto paint = [&](Layer& layer,int kind,int d,int x,int y) {
        const auto& pose=layer.frames[kind][0][BYTE(d)][0];
        auto& image=layer.images[pose.GetSpriteID()];
        x+=pose.GetCX(); y+=pose.GetCY();
        CHECK(x>=0 && y>=0 && x+image.GetWidth()<=w && y+image.GetHeight()<=h);
        image.Blt(&original[y*w+x],w*2);
        POINT pos{x,y};
        scene.BltIndexSprite(&pos,&image);
    };
    CIndexSprite::SetUsingColorSet(405,120);
    CIndexSprite::SetUsingColorSetOnly(2,390);
    paint(body,hasVampire ? 6 : 0,2,166,132);
    CIndexSprite::SetUsingColorSet(405,750);
    paint(gear,2,5,70,153);
    paint(gear,1,5,70,153);
    CIndexSprite::SetUsingColorSet(375,375);
    paint(gear,11,5,70,153);
    CIndexSprite::SetUsingColorSet(375,675);
    CIndexSprite::SetUsingColorSetOnly(2,465);
    CIndexSprite::SetUsingColorSetOnly(3,750);
    paint(ousters,1,7,251,161);
    paint(ousters,0,7,251,161);

    CFilter grid;
    grid.Init(w/12,h/10);
    std::vector<int> widths(w/12,12), heights(h/10,10);
    for (int y=0; y<h/10; ++y)
        for (int x=0; x<w/12; ++x)
        {
            const int dx=x*12+6-w/2, dy=y*10+5-h/2;
            const int light=3 + 29*6500/(6500+dx*dx+dy*dy);
            grid.SetFilter(WORD(x),WORD(y),BYTE(light));
            for (int j=0; j<10; ++j)
                CPixelSurface::Gamma4Pixel565(&original[(y*10+j)*w+x*12],12,light);
        }
    illuminate(scene,grid,widths.data(),heights.data());
    const auto* rgba=scene.Resolve32();
    Frame comparison((w*2+4)*h,Pixel{14,14,16,255});
    for (int y=0; y<h; ++y)
    {
        auto* line=comparison.data()+y*(w*2+4);
        std::transform(original.begin()+y*w,original.begin()+(y+1)*w,line,expand);
        std::copy_n(rgba+y*w,w,line+w+4);
    }
    saveHD("Night4x.png",scene);
    if (hd) village(map,cells,tiles,root);
    CHECK(writeRgba("Sprite32Night.png",comparison.data(),w*2+4,h));
}

// Check the installed expansion if present. A different, complete build of
// this pack needs no correction and is not expected to contain any gaps.
static void expansion(const std::string& root)
{
    const auto file = root+"Creature2.ispk";
    if (_access(file.c_str(),0)) return;
    CIndexSpritePack bodies;
    CShadowSpritePack shadows;
    CHECK(bodies.LoadFromFileRunning(file.c_str()));
    CHECK(shadows.LoadFromFileRunning((root+"Creature2.sspk").c_str()));
    Archive disk;
    CHECK(disk.open("Sprites.d32"));
    auto checkGap = [&](auto& pack, unsigned first, unsigned count) {
        if (pack.GetSize()!=count || pack[WORD(first)].IsInit()) return;
        CHECK(pack[WORD(first-1)].IsInit());
        for (unsigned i=first; i<first+64; ++i) CHECK(pack[WORD(i)].IsNotInit());
        Frame visible,stored;
        for (unsigned i=first+64; i<count; ++i)
        {
            auto& sprite=pack[WORD(i)];
            CHECK(sprite.IsInit());
            if (!sprite.GetWidth() || !sprite.GetHeight()) continue;
            CHECK(preview(sprite,visible));
            CHECK(disk.read(sprite.image32.key,unsigned(visible.size()),stored));
        }
        std::printf("Verified %u frames after gap at %u\n",count-first-64,first);
    };
    checkGap(bodies,34496,35386);
    checkGap(shadows,31360,35555);
}

static void sheet(const std::string& file, int count, int columns, int start)
{
    CSpritePack pack;
    CHECK(pack.LoadFromFileRunning(file.c_str(),true));
    int w=0,h=0;
    count=(std::min)(count,int(pack.GetSize())-start);
    CHECK(start>=0 && count>0 && columns>0);
    std::printf("%s: %d sprites\n",file.c_str(),int(pack.GetSize()));
    for(int i=start; i<start+count; ++i)
    {
        auto& s=pack[WORD(i)];
        w=(std::max)(w,int(s.GetWidth()));
        h=(std::max)(h,int(s.GetHeight()));
    }
    CHECK(w>0 && h>0 && w*columns<=4096 && h*((count+columns-1)/columns)<=4096);
    CSpriteSurface scene;
    CHECK(scene.InitOffsurface(w*columns,h*((count+columns-1)/columns)));
    scene.FillSurface(0x2105);
    for(int i=0;i<count;++i)
    {
        auto& s=pack[WORD(start+i)];
        POINT p{(i%columns)*w+(w-s.GetWidth())/2,(i/columns)*h+(h-s.GetHeight())/2};
        scene.BltSprite(&p,&s);
        std::printf("%d %dx%d %016llx\n",start+i,int(s.GetWidth()),int(s.GetHeight()),s.image32.key);
    }
    saveHD("Sheet4x.png",scene);
    CHECK(writeRgba("Sheet.png",scene.Resolve32(),scene.GetWidth(),scene.GetHeight()));
}

int main(int argc,char** argv)
{
    CFrameBuffer::InitMask(true);
    CIndexSprite::SetColorSet();
    hd=std::getenv("DK_TEST_HD")!=nullptr;
    if (hd) CHECK(beginHD());
    if (argc>=5 && !std::strcmp(argv[1],"--sheet"))
    {
        sheet(argv[2],std::atoi(argv[3]),std::atoi(argv[4]),argc>=6 ? std::atoi(argv[5]) : 0);
        if (hd) ClientPlatform::CloseWindow();
        return 0;
    }
    if (argc>=3 && !std::strcmp(argv[1],"--dataset"))
    {
        extern int dataset(int, char**);
        return dataset(argc-2,argv+2);
    }
    decoder();
    surfaces();
    const std::string root = argc>1 ? argv[1] : "../client/Data/Image/";
    assets(root);
    layers(root,argc>2 && !std::strcmp(argv[2],"--archive"));
    night(root);
    if (hd) { interfaceArt(root); spells(root); }
    if (argc>2 && !std::strcmp(argv[2],"--archive")) expansion(root);
    if (hd) ClientPlatform::CloseWindow();
    if (argc>3 && !std::strcmp(argv[3],"--window")) CHECK(checkWindow());
    std::puts("Sprite32 checks passed.");
}
