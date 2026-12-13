// Offline wardrobe. Reuse the shipping pose solver, material passes and
// silhouette buffer. No network, character save, or inventory transactions.
namespace studio {
using namespace fitting;
constexpr int W=1280,H=800;
constexpr Color pale={245,234,212,255},gold={222,177,112,255},dim={167,168,185,255};
constexpr Color line={85,72,69,255},ink={23,23,32,255};
constexpr const char* forms[]={"人类  ·  男","人类  ·  女","吸血鬼  ·  男","吸血鬼  ·  女","魔灵  ·  女"};
constexpr const char* motions[]={"待机","跑步","近战","远攻","施法","吸血","受击","倒地"};
constexpr const char* presets[]={"基础装","常服","礼装"};
constexpr const char* palette[]={"原色","赤红","靛蓝","翡翠","银白"};
constexpr unsigned dyes[]={0,0xcb2e41,0x364d98,0x139370,0xf4eee0};
constexpr int classes[]={11,33,61,12,13,58,18,26,19,60,42,10,32,62,9,31,57,8,30,63,51,52,
                         45,64,14,15,16,17,20,21,22,23,35,44,59,65};
constexpr const char* labels[]={"上装","血族衣装","魔灵衣装","长裤","鞋靴","长靴","手套","腰带","头盔","环冠",
    "耳饰","项链","暗夜项链","挂饰","手镯","魔镯","臂环","戒指","魔戒","灵戒","结婚戒指","血族婚戒",
    "护身符","灵石","剑","刀","盾","十字架","SG","SMG","AR","SR","权杖","拳套","环轮","腕饰"};
static_assert(std::size(classes)==std::size(labels));
const char* category(int id) {
    for(size_t i=0;i<std::size(classes);i++) if(classes[i]==id) return labels[i];
    return "";
}
struct Room {
    Font font{};
    Shader cut{};
    int maskLoc=0;
    Actor model;
    int index=0,categoryId=11,pose=0,preset=1,dye=0;
    float clock=0,phase=0,distance=3.13f;
    bool rotate=false,drag=false,night=false;
    float scale=1,left=0,top=0;
    Vector2 mouse{};
    std::vector<int> groups;
    std::vector<const WearCatalog::Entry*> pieces;
    void select(int c) {
        categoryId=c;
        pieces.clear();
        for(auto& entry:WearCatalog::entries())
            if(entry.itemClass==c && fits(entry)) pieces.push_back(&entry);
        auto& piece=model.wear[slotFor(c)];
        dye=0;
        for(int j=1;j<int(std::size(dyes));j++) if(piece.itemClass==c && dyes[j]==piece.tint) dye=j;
    }
    bool fits(const WearCatalog::Entry& e) const {
        return (e.race&(1<<model.kind)) && (!e.sex || e.sex==(model.female?2:1));
    }
    void dressForm(int body,int outfitId) {
        index=body;
        model=mannequin(body);
        model.id=1+body;
        preset=outfitId;
        if(preset==1) outfit(model);
        if(preset==2) regalia(model);
        groups.clear();
        for(int c:classes) {
            for(auto& item:WearCatalog::entries()) if(item.itemClass==c && fits(item)) {
                groups.push_back(c);break;
            }
        }
        select(groups.front());
    }
    void change(int n) {
        int slot=slotFor(categoryId);
        auto& item=model.wear[slot];
        int pick=n>0?-1:int(pieces.size());
        for(int j=0;j<int(pieces.size());++j)
            if(item.itemClass==categoryId && item.itemType==pieces[j]->itemType) pick=j;
        int total=int(pieces.size());
        const auto* e=pieces[(pick+n+total)%total];
        if(!equip(model,categoryId,e->itemType)) return;
        if(slot==WearRight && categoryId!=14 && categoryId!=44) model.wear[WearLeft]={};
        if(slot==WearLeft && model.wear[WearRight].itemClass!=14) model.wear[WearRight]={};
        item.tint=dyes[dye];preset=-1;
    }
    void removeSelected() {
        auto& item=model.wear[slotFor(categoryId)];
        if(item.itemClass==categoryId) {
            item={};
            preset=-1;
            dye=0;
        }
    }
    void group(int n) {
        int pos=int(std::find(groups.begin(),groups.end(),categoryId)-groups.begin());
        int count=int(groups.size());
        select(groups[(pos+n+count)%count]);
    }
    void action(int id) {pose=id;phase=0;}
    void zoom() {distance=distance<2.f?3.13f:1.04f;}
    bool init() {
        std::string all="三族试衣间角色形象试穿搭配试穿部位当前单件卸下配色试染衣装切换动作拖动旋转滚轮缩放特写全身自动旋转暂停旋转日光夜色";
        all+="上下上一件下一件左右换装空格动作返回退出已穿戴未穿戴试穿清单仅预览本地预览形象选择无装备双手预览上下一类款式更换染色点击部位选择外观无试衣间";
        for(auto txt:forms) all+=txt;
        for(auto txt:motions) all+=txt;
        for(auto txt:presets) all+=txt;
        for(auto txt:labels) all+=txt;
        for(auto txt:palette) all+=txt;
        for(auto& e:WearCatalog::entries()) all+=e.name();
        int count=0;
        auto codes=LoadCodepoints(all.c_str(),&count);
        std::vector<int> glyphs(codes,codes+count);
        UnloadCodepoints(codes);
        for(int c=32;c<124;c++) glyphs.push_back(c);
        std::sort(glyphs.begin(),glyphs.end());
        glyphs.erase(std::unique(glyphs.begin(),glyphs.end()),glyphs.end());
        const char* path="C:/Windows/Fonts/simhei.ttf";
        font=LoadFontEx(path,38,glyphs.data(),int(glyphs.size()));
        if(!font.texture.id || font.texture.id==GetFontDefault().texture.id) return false;
        GenTextureMipmaps(&font.texture);
        SetTextureFilter(font.texture,TEXTURE_FILTER_TRILINEAR);
        cut=LoadShaderFromMemory(nullptr,R"(#version 330
in vec2 fragTexCoord;
uniform sampler2D texture0;
uniform sampler2D shape;
out vec4 finalColor;
void main(){
    float a=texture(shape,fragTexCoord).r;
    vec2 d=1./vec2(textureSize(shape,0));
    float halo=0.;
    for(int i=0;i<8;i++) {
        float t=6.2831853*float(i)/8.;
        halo+=texture(shape,fragTexCoord+d*2.*vec2(sin(t),cos(t))).r;
    }
    vec3 rgb=texture(texture0,fragTexCoord).rgb;
    finalColor=vec4(mix(vec3(.86,.70,.49),rgb,a),max(a,halo*.056));
})");
        maskLoc=GetShaderLocation(cut,"shape");
        if(maskLoc<0) return false;
        ConfigureDisplay(100,100);
        Orbit(-17,-79);
        auto& s=Current();
        s.zone=1100;s.width=s.height=32;s.cells.resize(32*32);
        for(auto& t:s.cells) t.image=0;
        s.tilePixels=readTile;s.hour=13;
        s.actors.resize(1);
        dressForm(0,1);
        return true;
    }
    void text(const char* s,float x,float y,float size,Color color,bool center=false,float maxWidth=0) {
        float length=MeasureTextEx(font,s,size,.45f).x;
        if(maxWidth>0 && length>maxWidth) {size*=maxWidth/length;length=maxWidth;}
        DrawTextEx(font,s,{x-(center?length*.5f:0),y},size,.45f,color);
    }
    bool button(float x,float y,float w,float h,const char* label,bool selected=false,float sz=16) {
        Rectangle box{x,y,w,h};
        bool hot=CheckCollisionPointRec(mouse,box);
        Color tone=selected?gold:hot?pale:dim;
        DrawRectangleRec(box,selected?Color{63,47,39,245}:hot?Color{44,42,51,255}:Color{27,27,36,248});
        DrawRectangleLinesEx(box,1,selected?gold:hot?dim:Color{63,58,62,255});
        text(label,x+w*.5f,y+(h-sz)*.5f-1,sz,tone,true,w-8);
        return hot && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    }
    void input(float dt) {
        scale=std::min(float(GetScreenWidth())/W,float(GetScreenHeight())/H);
        left=(GetScreenWidth()-W*scale)*.5f;top=(GetScreenHeight()-H*scale)*.5f;
        mouse={(GetMouseX()-left)/scale,(GetMouseY()-top)/scale};
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            drag=CheckCollisionPointRec(mouse,Rectangle{307,86,666,540});
        if(!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) drag=false;
        if(drag) {
            rotate=false;
            auto delta=GetMouseDelta();
            Orbit(-delta.x*.93f,delta.y*.48f);
        }
        if(rotate) Orbit(-dt*54.f,0);
        float wheel=GetMouseWheelMove();
        distance=std::clamp(distance-.2f*wheel,.88f,4.2f);
        // Even a key released within this poll is a complete selection.
        bool handled=false;
        while(int code=GetKeyPressed()) handled=key(code) || handled;
        // Input methods can deliver a character with no corresponding
        // physical key. Never apply both events for the same keystroke.
        while(int c=GetCharPressed()) if(!handled && c<128) {
            if(c>='a' && c<='z') c+='A'-'a';
            key(c);
        }
    }
    bool key(int code) {
        if(code>=KEY_ONE && code<=KEY_FIVE) dressForm(code-KEY_ONE,preset<0?1:preset);
        else switch(code) {
            case KEY_SPACE: action((pose+1)%8); break;
            case KEY_LEFT: case KEY_KP_4: case KEY_A: case KEY_SEVEN: change(-1); break;
            case KEY_RIGHT: case KEY_KP_6: case KEY_D: case KEY_NINE: change(1); break;
            case KEY_UP: case KEY_KP_8: case KEY_W: group(-1); break;
            case KEY_DOWN: case KEY_KP_2: case KEY_S: group(1); break;
            case KEY_Z: zoom(); break;
            case KEY_ESCAPE: close=true; break;
            default: return false;
        }
        return true;
    }
    void ui() {
        DrawRectangle(0,0,W,80,ink);
        DrawLine(0,79,W,79,line);
        text("D A R K E D E N    /    3 D",34,15,13,gold);
        text("三族试衣间",32,33,26,pale);
        for(int i=0;i<5;i++)
            if(button(310+i*134,20,125,41,forms[i],index==i,17)) dressForm(i,preset<0?1:preset);
        text("本地预览",1053,31,15,dim);
        if(button(1156,21,88,38,"退出")) close=true;
        DrawRectangle(28,108,268,530,ink);
        DrawRectangleLines(28,108,268,530,line);
        text("01    /    试穿部位",49,132,19,gold);
        int j=0;
        for(int c:groups) {
            if(button(46+j%2*119,178+(j/2)*43,113,36,category(c),c==categoryId,16)) select(c);
            ++j;
        }
        text("W / S    切换部位",50,610,14,dim);
        DrawRectangle(984,108,268,530,ink);
        DrawRectangleLines(984,108,268,530,line);
        text("02    /    试穿搭配",1005,132,19,gold);
        for(int i=0;i<3;i++)
            if(button(1002+i*79,178,74,37,presets[i],preset==i,16)) dressForm(index,i);
        DrawLine(1002,239,1234,239,line);
        auto& equipped=model.wear[slotFor(categoryId)];
        bool active=equipped.itemClass==categoryId;
        int at=0;
        for(int i=0;i<int(pieces.size());i++) if(active && equipped.itemType==pieces[i]->itemType) at=i+1;
        text(category(categoryId),1005,267,18,pale);
        text(TextFormat("%02d  /  %02d",at,int(pieces.size())),1167,268,16,dim);
        text(at?pieces[at-1]->name():"未穿戴",1118,319,23,at?gold:dim,true,222);
        if(button(1002,374,111,37,"< 上一件")) change(-1);
        if(button(1122,374,111,37,"下一件 >")) change(1);
        if(button(1002,421,231,34,"卸下")) removeSelected();
        DrawLine(1002,480,1234,480,line);
        text("配色",1005,505,18,pale);
        text(palette[dye],1195,507,15,dim);
        for(int i=0;i<5;i++) {
            float x=1023+i*47.f;
            unsigned rgb=dyes[i];
            bool hover=CheckCollisionPointCircle(mouse,{x,565},19);
            if(i==dye || hover) DrawCircleLines(int(x),565,19,i==dye?gold:dim);
            DrawCircle(int(x),565,14,i?GetColor((rgb<<8)|255u):Color{68,69,78,255});
            if(!i) DrawLineEx({x-9,574},{x+9,556},2,dim);
            if(hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                dye=i;
                if(active) {equipped.tint=dyes[i];preset=-1;}
            }
        }
        if(button(469,649,108,33,rotate?"暂停旋转":"自动旋转",rotate,15)) rotate=!rotate;
        if(button(586,649,108,33,distance<2?"全身":"特写",distance<2,15)) zoom();
        if(button(703,649,108,33,night?"日光":"夜色",night,15)) night=!night;
        DrawRectangle(0,694,W,106,ink);
        DrawLine(0,694,W,694,line);
        text("03    /    动作",48,716,18,gold);
        for(int i=0;i<8;i++) if(button(206+i*131,705,118,39,motions[i],pose==i)) action(i);
        text("1 - 5   切换角色      /      拖动旋转      /      滚轮缩放      /      7 / 9   换装      /      空格切换动作",640,764,15,dim,true);
    }
    bool close=false;
    float travel=0;
    bool render(float dt) {
        clock+=dt;phase+=dt;
        auto& s=Current();
        s.previewSeconds=clock;
        auto& a=s.actors[0];a=model;a.pose=Pose(pose);
        float stature=a.female?.97f:1.04f;
        float zoomIn=std::clamp((3.13f-distance)/2.09f,0.f,1.f);
        s.previewRange=distance*stature;
        s.previewFocusY=(.793f+zoomIn*.774f)*stature;
        s.hour=night?22.f:13.f;
        if(pose==Run) travel=fmodf(travel+dt*2.4f,2*PI);
        a.x=16+1.45f*sinf(travel);a.z=16+1.45f*cosf(travel);
        a.progress=pose==Fall?std::min(1.f,phase):fmodf(phase,1.45f)/1.45f;
        a.ranged=a.pose==Shoot;
        if(!Draw(frame.data(),stride*2,width,height) || !SurfacesLoaded()) return false;
        auto f=ConsumeFrame(width,height);
        if(!f.texture || !HeroMaskTexture()) return false;
        BeginDrawing();
        ClearBackground({13,14,21,255});
        BeginMode2D({{left,top},{},0,scale});
        DrawRectangleGradientV(0,0,W,H,{32,34,46,255},{13,14,20,255});
        DrawCircleGradient({640,302},368,night?Color{38,49,73,255}:Color{107,99,98,255},{47,45,57,0});
        DrawCircleLines(640,356,253,{113,95,75,94});
        DrawCircleLines(640,356,246,{113,95,75,62});
        float foot=400+(.793f+zoomIn*.774f)*H/(.936f*distance);
        DrawEllipse(640,int(foot),185,21,{32,31,39,255});
        DrawEllipseLines(640,int(foot),185,21,{82,72,67,255});
        DrawEllipseLines(640,int(foot),174,18,{82,72,67,255});
        DrawEllipse(640,int(foot),92,10,{10,10,13,167});
        float fw=float(f.width),fh=float(f.height);
        BeginShaderMode(cut);
        SetShaderValueTexture(cut,maskLoc,{HeroMaskTexture(),f.width,f.height,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8});
        float ratio=fw/fh;
        DrawTexturePro({f.texture,f.width,f.height,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8},
            {0,0,fw,-fh},{640-H*ratio*.5f,0,H*ratio,H},{},0,WHITE);
        EndShaderMode();
        ui();
        EndMode2D();
        EndDrawing();
        return true;
    }
};
// Exercise the same filters, selection state and replacement rules as the UI.
bool check() {
    Room r;
    std::vector<bool> visited(WearCatalog::entries().size());
    int total=0;
    for(int body=0;body<5;body++) {
        r.dressForm(body,0);
        if(r.groups.empty() || r.groups.size()>20) return false;
        for(int c:r.groups) {
            r.select(c);
            if(r.pieces.empty()) return false;
            auto& item=r.model.wear[slotFor(c)];
            auto before=item;
            r.removeSelected();
            if(before.itemClass!=c && item.itemClass!=before.itemClass) return false;
            r.dye=1;
            for(auto* entry:r.pieces) {
                r.change(1);
                if(WearCatalog::find(item)!=entry || item.tint!=dyes[1]) return false;
                visited[entry-WearCatalog::entries().data()]=true;
                ++total;
            }
            r.change(1);
            if(WearCatalog::find(item)!=r.pieces.front()) return false;
            r.change(-1);
            if(WearCatalog::find(item)!=r.pieces.back()) return false;
        }
    }
    r.dressForm(0,1);
    const auto* first=WearCatalog::find(r.model.wear[WearCoat]);
    for(int key:{KEY_D,KEY_RIGHT,KEY_NINE}) {
        if(!r.key(key) || WearCatalog::find(r.model.wear[WearCoat])==first) return false;
        if(!r.key(KEY_A) || WearCatalog::find(r.model.wear[WearCoat])!=first) return false;
    }
    if(!r.key(KEY_S) || r.categoryId!=12 || !r.key(KEY_W) || r.categoryId!=11) return false;
    std::printf("Wardrobe selections=%d unique=%d\n",total,int(std::count(visited.begin(),visited.end(),true)));
    return std::all_of(visited.begin(),visited.end(),[](bool b){return b;});
}
bool open(const char* review) {
    Room room;
    if(!room.init()) {TraceLog(LOG_ERROR,"Cannot load studio font or shader");return false;}
    SetWindowMinSize(960,600);

    bool ok=true;
    if(review) {
        for(int i=0;i<5;i++) {
            room.dressForm(i,1);
            for(int j=0;j<3;j++) {
                // Capture from a fixed camera independently of the desktop cursor.
                room.mouse={-1,-1};
                if(!room.render(.04f)) ok=false;
            }
            auto save=[&](const char* tag) {
                Image im=LoadImageFromScreen();
                bool saved=im.data && ExportImage(im,TextFormat("%s-%d-%s.png",review,i,tag));
                UnloadImage(im);
                return saved;
            };
            if(!save("front")) ok=false;
            room.zoom();
            if(!room.render(.04f) || !save("portrait")) ok=false;
            room.zoom();
        }
    } else {
        // This client builds raylib with SUPPORT_CUSTOM_FRAME_CONTROL.
        // The in-game window uses its own pump, so the standalone viewer
        // needs to poll input, present the GL back buffer and pace itself.
        double previous=GetTime();
        while(!WindowShouldClose() && !room.close) {
            PollInputEvents();
            if(WindowShouldClose() || IsKeyPressed(KEY_ESCAPE)) break;
            double now=GetTime();
            float dt=std::min(float(now-previous),.08f);
            previous=now;
            room.input(dt);
            if(!room.render(dt)) {ok=false;break;}
            SwapScreenBuffer();
            double spare=1./60.-(GetTime()-now);
            if(spare>0) WaitTime(spare);
        }
    }
    UnloadShader(room.cut);
    UnloadFont(room.font);
    return ok;
}
}
