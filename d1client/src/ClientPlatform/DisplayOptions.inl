// Native overlay rendered last so display settings also work before login.
struct Settings {
    int width=1280,height=720,render=100,hud=100;
    bool full=false;
};
Settings settings;
int canvasW,canvasH,action=-1,pressed=-1;
bool panel=false,worldVisible=false,capture=false,dirty=false;
double saveAt=0;
Font uiFont{};
Vector2 pointer{-100,-100};
Shader grade{};
float levels[3]={1,1,1};
std::vector<Color> overlay;
constexpr const char* optionsFile="Display3D.ini";
constexpr int sizes[][2]={{960,540},{1280,720},{1600,900},{1920,1080}};
constexpr int percentages[]={70,80,90,100};

int maxWidth() { return std::max(640,GetMonitorWidth(GetCurrentMonitor())-32); }
int maxHeight() { return std::max(480,GetMonitorHeight(GetCurrentMonitor())-96); }
void resizeWindow(int w,int h) {
    if(IsWindowState(FLAG_BORDERLESS_WINDOWED_MODE)) ToggleBorderlessWindowed();
    if(IsWindowMaximized()) RestoreWindow();
    int m=GetCurrentMonitor();
    Vector2 origin=GetMonitorPosition(m);
    w=std::min(w,maxWidth());
    h=std::min(h,maxHeight());
    SetWindowSize(w,h);
    SetWindowPosition(int(origin.x)+(GetMonitorWidth(m)-w)/2,
                      int(origin.y)+(GetMonitorHeight(m)-h)/2-8);
}
void readSettings() {
    std::ifstream stream(optionsFile);
    Settings s;
    if(stream>>s.width>>s.height>>s.render>>s.hud>>s.full &&
       s.width>=640 && s.height>=480 && s.render>=70 && s.render<=100 && s.hud>=70 && s.hud<=100)
        settings=s;
    resizeWindow(settings.width,settings.height);
    if(settings.full) ToggleBorderlessWindowed();
    World3D::ConfigureDisplay(settings.render,settings.hud);
}
void saveSettings() {
    if(!dirty) return;
    std::ofstream stream(optionsFile);
    stream<<settings.width<<' '<<settings.height<<' '<<settings.render<<' '<<settings.hud<<' '<<settings.full<<'\n';
    dirty=false;
}
void updateSettings() {
    if(action==0) panel=false;
    if(action==1) {
        if(IsWindowMaximized()) RestoreWindow();
        ToggleBorderlessWindowed();
    }
    if(action>=2 && action<=5) resizeWindow(sizes[action-2][0],sizes[action-2][1]);
    if(action>=6 && action<=9) settings.render=percentages[action-6];
    if(action>=10 && action<=13) settings.hud=percentages[action-10];
    if(action>=1) {
        dirty=true;
        World3D::ConfigureDisplay(settings.render,settings.hud);
    }
    action=-1;
    settings.full=IsWindowState(FLAG_BORDERLESS_WINDOWED_MODE);
    int w=GetScreenWidth(),h=GetScreenHeight();
    if(!settings.full && !IsWindowMinimized() && !IsWindowMaximized() && w>=640 && h>=480 &&
       (w!=settings.width || h!=settings.height)) {
        settings.width=w;settings.height=h;
        dirty=true;saveAt=GetTime()+.45;
    }
    if(dirty && GetTime()>=saveAt) saveSettings();
}
DisplayViewport currentView() {
    return DisplayViewport::fit(std::max(1,GetScreenWidth()),std::max(1,GetScreenHeight()),
                                canvasW,canvasH,worldVisible?settings.hud:100);
}

Rectangle buttonRect(int id) {
    float x=(GetScreenWidth()-604)*.5f,y=(GetScreenHeight()-438)*.5f;
    if(id==0) return {x+478,y+377,98,40};
    if(id==1) return {x+382,y+22,194,40};
    return {x+28+139*((id-2)%4),y+119+94*((id-2)/4),131,39};
}
bool enabledButton(int id) {
    return id<2 || id>5 || (sizes[id-2][0]<=maxWidth() && sizes[id-2][1]<=maxHeight());
}
int hovered() {
    for(int i=0;i<14;++i)
        if(CheckCollisionPointRec(pointer,buttonRect(i)) && enabledButton(i)) return i;
    return -1;
}
void drawOptions() {
    if(!uiFont.texture.id) {
        int count=0;
        int* points=LoadCodepoints(u8"\u663e\u793a\u8bbe\u7f6e\u7a97\u53e3\u5927\u5c0f\u62d6\u52a8\u8fb9\u6846\u53ef\u81ea\u7531\u8c03\u6574\u65e0\u5168\u5c4f\u6a21\u5f0f\u6e32\u67d3\u7cbe\u5ea6\u6e38\u620f\u754c\u9762\u7f29\u653e\u5b8c\u6210\u5f53\u524d\u5206\u8fa8\u7387\u5207\u6362\u5173\u95ed\u4ec5\u5f71\u54cd\u573a\u666f0123456789x% /-+CtrlFEnteasc", &count);
        uiFont=LoadFontEx("C:/Windows/Fonts/simhei.ttf",32,points,count);
        UnloadCodepoints(points);
        SetTextureFilter(uiFont.texture,TEXTURE_FILTER_BILINEAR);
    }
    int w=GetScreenWidth(),h=GetScreenHeight(),x=(w-604)/2,y=(h-438)/2;
    const Color gold={241,203,136,255},white={240,243,241,255},muted={161,184,194,255};
    DrawRectangle(0,0,w,h,{5,9,15,161});
    DrawRectangle(x+4,y+6,604,438,{2,6,11,163});
    DrawRectangleGradientV(x,y,604,438,{28,40,53,255},{15,23,34,255});
    DrawRectangleLines(x,y,604,438,{166,133,81,255});
    auto label=[&](const char* s,int dx,int dy,int size,Color c) {
        DrawTextEx(uiFont,s,{float(x+dx),float(y+dy)},float(size),1,c);
    };
    label(u8"\u663e\u793a\u8bbe\u7f6e",28,25,30,gold);
    label(TextFormat("%d x %d",w,h),188,32,20,white);
    label(u8"\u7a97\u53e3\u5927\u5c0f",28,86,21,white);
    label(u8"\u62d6\u52a8\u7a97\u53e3\u8fb9\u6846\u53ef\u81ea\u7531\u8c03\u6574",152,89,16,muted);
    label(u8"\u6e32\u67d3\u7cbe\u5ea6",28,180,21,white);
    label(TextFormat("%d x %d",w*settings.render/100,h*settings.render/100),152,183,17,muted);
    label(u8"\u6e38\u620f\u754c\u9762\u7f29\u653e",28,274,21,white);
    DrawLine(x+28,y+363,x+576,y+363,{72,86,102,255});
    label(u8"Ctrl + F10  /  Esc  \u5173\u95ed",28,389,17,muted);
    int hot=hovered();
    for(int i=0;i<14;++i) {
        auto r=buttonRect(i);
        bool selected=i==1?settings.full:i>=10?settings.hud==percentages[i-10]:
            i>=6?settings.render==percentages[i-6]:i>=2 && !settings.full && w==sizes[i-2][0] && h==sizes[i-2][1];
        bool active=enabledButton(i);
        const char* s=i==0?u8"\u5b8c\u6210":i==1?(settings.full?u8"\u5207\u6362\u7a97\u53e3\u6a21\u5f0f":u8"\u65e0\u8fb9\u6846\u5168\u5c4f"):
            i<6?TextFormat("%d x %d",sizes[i-2][0],sizes[i-2][1]):TextFormat("%d%%",percentages[(i-6)%4]);
        DrawRectangleRec(r,hot==i?Color{68,84,93,255}:selected?Color{92,69,43,255}:Color{37,50,63,255});
        DrawRectangleLinesEx(r,1,hot==i||selected?gold:Color{68,83,98,255});
        auto extent=MeasureTextEx(uiFont,s,18,1);
        DrawTextEx(uiFont,s,{r.x+(r.width-extent.x)/2,r.y+10},18,1,!active?Color{97,113,128,255}:selected?gold:white);
    }
}
void drawPointer() {
    float x=pointer.x,y=pointer.y;
    DrawTriangle({x-2,y-3},{x-1,y+22},{x+16,y+14},BLACK);
    DrawTriangle({x,y},{x+1,y+19},{x+13,y+13},{255,221,151,255});
}

