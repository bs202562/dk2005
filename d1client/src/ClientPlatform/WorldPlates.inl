// Render names using the same GBK font as the client, including numeric
// readouts. Reuse the texture metrics for edge clipping and collision tests.
float plateTextWidth(Texture2D tex,float height,float limit) {
    return tex.id ? std::min(limit,height*tex.width/tex.height) : 0.f;
}
void caption(Texture2D tex,float x,float y,float height,float limit,Color ink,bool stroke=false) {
    if(!tex.id) return;
    float width=plateTextWidth(tex,height,limit);
    Rectangle src{0,0,float(tex.width),float(tex.height)};
    auto layer=[&](float dx,float dy,Color c){
        DrawTexturePro(tex,src,{x-width*.5f+dx,y+dy,width,height},{},0,c);
    };
    if(stroke) {
        Color border=rgb(0x100d1b,226);
        layer(-1,0,border); layer(0,-1,border); layer(1,0,border); layer(0,1,border);
    }
    layer(.8f,1.2f,BLACK);
    layer(0,0,ink);
}
void nameplate(const std::string& text,float x,float y,float height,float limit,Color ink) {
    caption(nameTexture(text),x,y,height,limit,ink);
}

void plateGem(float x,float y,float r,Color hue) {
    DrawRectanglePro({x,y,r*1.42f,r*1.42f},{r*.71f,r*.71f},45,hue);
}
// Slope the shoulders, then lay down a dark undercut and a narrow gold rim.
void escutcheon(int cx,int y,int w,int h,Color jewel) {
    int l=cx-w/2;
    auto cut=[&](int n,int dy,Color c) {
        int b=6-n, x=l+n, t=y+n+dy, length=w-2*n, height=h-2*n;
        DrawRectangle(x,t+b,length,height-2*b,c);
        for(int j=0;j<b;++j) {
            int inset=b-j;
            DrawRectangle(x+inset,t+j,length-2*inset,1,c);
            DrawRectangle(x+inset,t+height-j-1,length-2*inset,1,c);
        }
    };
    cut(0,2,rgb(0x070707,142));
    cut(0,0,rgb(0x120e17,232));
    cut(1,0,rgb(0xb78a51));
    cut(2,0,rgb(0x4b2c27));
    cut(3,0,rgb(0x191521));
    DrawRectangleGradientV(l+5,y+3,w-10,h-6,rgb(0x352431),rgb(0x0c101c));
    DrawRectangle(cx-w/4,y+1,w/2,1,rgb(0xf5d997));
    for(int side:{-1,1}) {
        int x=cx+side*(w/2-2);
        float dy=y+h*.5f;
        plateGem(float(x),dy,8,rgb(0x21141c));
        plateGem(float(x),dy,6.5f,rgb(0xefbe76));
        plateGem(float(x),dy,5,rgb(0x381927));
        plateGem(float(x),dy,3.8f,jewel);
        plateGem(x-1.f,dy-1.4f,1.4f,rgb(0xffedd0));
    }
}
void jewelBar(int x,int y,int w,int h,float value,Color hue) {
    DrawRectangle(x-1,y-1,w+2,h+2,rgb(0x100b14));
    DrawRectangle(x,y,w,h,rgb(0x48313d));
    int fill=int(unit(value)*w+.5f);
    if(fill>0) {
        DrawRectangleGradientV(x,y,fill,h,shade(hue,1.17f),shade(hue,.59f));
        DrawRectangle(x,y,fill,1,rgb(0xffecd5,124));
        DrawRectangle(x+fill-1,y,1,h,rgb(0xffeed6,129));
    }
}
void actorCaption(const Marker& mark,const Actor& actor,PlateLayout& layout) {
    bool item=mark.kind>=Loot,locked=target && mark.id==target;
    float maxWidth=item?156.f:144.f;
    auto tex=nameTexture(actor.name);
    if(!tex.id && item) return;
    int height=tex.id?18:0;
    int w=std::max(56,int(std::ceil(plateTextWidth(tex,18,maxWidth)))+8);
    bool arrow=locked;
    int half=24;
    PlateRect r{};
    if(!layout.place(mark.x,mark.top,w,height+(item?3:11)+(locked?9:0),r)) {
        // In a tight group, give up the arrow first. Keep a smaller caption
        // or just health before letting text run into another plate or HUD.
        if(item) return;
        arrow=false;
        half=18;
        height=15;
        maxWidth=46;
        int compactWidth=std::max(44,int(std::ceil(plateTextWidth(tex,15,maxWidth)))+6);
        if(!tex.id || (!layout.place(mark.x,mark.top,compactWidth,25,r) &&
                       !layout.place(mark.x,mark.top+6,compactWidth,25,r))) {
            if(!layout.place(mark.x,mark.top,44,10,r)) return;
            tex={};
        }
    }
    int cx=r.center(),base=r.y+r.h;
    Color ink=rgb(item || locked || mark.kind==Citizen?0xffdc86:0xfff6e4);
    if(tex.id) caption(tex,float(cx),float(base-height-(item?2:10)),float(height),maxWidth,ink,true);
    if(item) return;
    Color hue=rgb(mark.kind==Beast?0xe85442:mark.kind==Citizen?0xe7ad4c:0x42cca6);
    if(arrow) {
        float x=float(cx),y=float(r.y);
        DrawTriangle({x-7,y},{x,y+8},{x+7,y},rgb(0x30131a));
        DrawTriangle({x-5,y+1},{x,y+6},{x+5,y+1},rgb(0xffcd62));
    }
    DrawRectangle(cx-half,base-9,2*half,8,locked?rgb(0xffc571):rgb(0x75503c));
    jewelBar(cx-half+2,base-7,2*half-4,4,actor.health,hue);
    for(int sign:{-1,1}) {
        plateGem(float(cx+sign*half),base-5.f,4,rgb(0x231522));
        plateGem(float(cx+sign*half),base-5.f,2.6f,locked?rgb(0xffdf86):rgb(0xc99461));
    }
}

void bars() {
    if(labels.size()>512) clearLabels();
    const int cx=canvasWidth/2;
    PlateLayout layout(viewport,output.texture.width,output.texture.height,canvasWidth,canvasHeight);
    for(auto row:scene.notices) layout.reserve({row.x,row.y,row.w,row.h});
    std::unordered_map<unsigned,int> hp;
    std::unordered_map<unsigned,const Actor*> actors;
    for(const auto& a:scene.actors) {
        actors.emplace(a.id,&a);
        if(a.kind>=Loot || a.hp<0) continue;
        hp.emplace(a.id,a.hp);
        auto old=previousHP.find(a.id);
        if(old!=previousHP.end() && old->second!=a.hp && hits.size()<64)
            hits.push_back({{a.x,heightAt(a.x,a.z)+1.83f,a.z},clockTime,a.hp-old->second});
        if(!target || target!=a.id) continue;
        layout.reserve({cx-141,33,282,44});
        escutcheon(cx,34,264,39,rgb(0xcd3345));
        nameplate(a.name,cx-49.f,37,18,139,rgb(0xffe6aa));
        jewelBar(cx-119,57,140,8,a.health,rgb(0xe3443f));
        for(int i=1;i<4;i++) DrawRectangle(cx-119+35*i,57,1,8,rgb(0x320e1d,140));
        DrawRectangle(cx+28,40,1,27,rgb(0x765135));
        nameplate(TextFormat("\xc9\xfa\xc3\xfc %d",a.hp),cx+76.f,37,16,86,rgb(0xffdeb1));
        nameplate("R \xc6\xd5\xb9\xa5   \xbf\xd5\xb8\xf1 \xbc\xbc\xc4\xdc",cx+76.f,52,15,88,rgb(0xf6e5c5));
    }
    if(scene.autoRun) {
        const int y=canvasHeight-219;
        layout.reserve({cx-81,y-1,162,32});
        escutcheon(cx,y,142,27,rgb(0x63bbac));
        nameplate("\xd7\xd4\xb6\xaf\xc5\xdc\xb2\xbd   Esc",float(cx),y+4.f,18,116,rgb(0xffdd94));
    }
    const Actor& hero=scene.actors.front();
    // Keep readable space around the local player's head and interaction hint.
    auto face=project({player.x,player.y+(hero.wolf?.82f:1.56f)+(hero.flying?.5f:0),player.z});
    int size=std::max(10,std::min(34,int(std::abs(project(player).y-face.y)*.16f)));
    layout.reserve({int(face.x)-size,int(face.y)-size,2*size,2*size});
    if(NearestInteraction()) layout.reserve({cx-56,canvasHeight-188,112,19});
    bool casting=hero.pose==Cast || hero.pose==Drain;
    if(casting || scene.cooldownMs || !scene.selectedName.empty()) {
        const int y=canvasHeight-167;
        Color hue=elementColor(casting?hero.element:scene.selectedElement);
        bool ready=casting || scene.cooldownMs || scene.skillReady;
        layout.reserve({cx-125,y-1,250,40});
        escutcheon(cx,y,228,35,ready?hue:rgb(0x917682));
        float fill=casting?unit(hero.progress):scene.durationMs?
            1.f-unit(float(scene.cooldownMs)/scene.durationMs):1.f;
        jewelBar(cx-101,y+24,202,6,ready?fill:0,hue);
        nameplate("\xbf\xd5\xb8\xf1",cx-80.f,y+5.f,15,36,rgb(0xffda92));
        nameplate(scene.selectedName,float(cx),y+3.f,19,108,rgb(0xffebc4));
        if(!ready) nameplate("\xb2\xbb\xbf\xc9\xd3\xc3",cx+80.f,y+5.f,15,43,rgb(0xff917f));
        if(scene.cooldownMs) {
            const char* time=scene.cooldownMs>=600000?TextFormat("%u\xb7\xd6",(scene.cooldownMs+59999)/60000):
                TextFormat("%.1f\xc3\xeb",std::ceil(scene.cooldownMs*.01f)*.1f);
            nameplate(time,cx+80.f,y+5.f,15,46,rgb(0xfff2dc));
        }
    }
    previousHP.swap(hp);
    hits.erase(std::remove_if(hits.begin(),hits.end(),[](const HitNumber& hit){
        return clockTime-hit.start>1.1f;
    }),hits.end());
    // Do not change the marker order, anchor or hitbox used by Pick().
    std::vector<const Marker*> visibleMarks;
    for(const auto& m:scene.markers) {
        auto found=actors.find(m.id);
        if(found!=actors.end() && found->second->pose!=Fall) visibleMarks.push_back(&m);
    }
    auto priority=[](const Marker* m){return target && m->id==target?0:m->kind==Citizen?1:m->kind>=Loot?3:2;};
    std::sort(visibleMarks.begin(),visibleMarks.end(),[&](const Marker* a,const Marker* b){
        if(priority(a)!=priority(b)) return priority(a)<priority(b);
        if(a->depth!=b->depth) return a->depth<b->depth;
        return a->id<b->id;
    });
    for(auto m:visibleMarks) actorCaption(*m,*actors.at(m->id),layout);
    for(const auto& hit:hits) {
        auto p=project(hit.at);
        float t=clockTime-hit.start;
        auto tex=nameTexture(TextFormat("%+d",hit.change));
        int w=int(std::ceil(plateTextWidth(tex,23,104)))+6;
        PlateRect box{};
        if(layout.place(int(p.x),int(p.y-12-t*57),w,26,box))
            caption(tex,float(box.center()),box.y+1.f,23,104,hit.change>0?rgb(0x79ffb5):rgb(0xffcf6b),true);
    }
}
