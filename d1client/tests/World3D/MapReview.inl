// Recompose the 2D ground and static image layers independently of the new
// renderer. Do not consult inferred mesh size, camera position or layout.
bool referenceView(const Scene& s,const std::string& stem) {
    constexpr int W=1152,H=720;
    const int cx=int(s.actors.front().x),cz=int(s.actors.front().z);
    const int left=cx*48+24-W/2,top=cz*24+12-H/2;
    std::vector<unsigned short> rgb(W*H,0);
    std::vector<const MapObject*> sorted;
    for(const auto& o:s.objects) sorted.push_back(&o);
    std::stable_sort(sorted.begin(),sorted.end(),[](auto l,auto r){return l->view<r->view;});
    Image plan=GenImageColor(s.width*3,s.height*3,BLACK);
    for(int j=0;j<s.height;j++) for(int i=0;i<s.width;i++) {
        const auto& tile=s.cells[j*s.width+i];
        Color color=tile.portal?Color{64,227,200,255}:(tile.block&2)?
            Color{27,33,41,255}:Color{176,161,133,255};
        ImageDrawRectangle(&plan,i*3,j*3,3,3,color);
        const int x=i*48-left,y=j*24-top;
        if(x>=W || x+48<=0 || y>=H || y+24<=0 || tile.image==65535) continue;
        Pixels raw;
        if(!readTile(tile.image,raw.data())) {UnloadImage(plan);return false;}
        for(int b=0;b<24;++b) for(int a=0;a<48;++a) if(x+a>=0 && x+a<W && y+b>=0 && y+b<H)
            rgb[(y+b)*W+x+a]=raw[b*48+a];
    }
    ImageDrawCircle(&plan,3*cx+1,3*cz+1,5,ORANGE);
    bool ok=ExportImage(plan,(stem+"-plan.png").c_str());
    UnloadImage(plan);
    if(!ok) return false;
    for(auto o:sorted) {
        int x=o->left-left,y=o->top-top;
        if(x>=W || y>=H || x<-1024 || y<-2048) continue;
        int w,h;
        std::vector<unsigned short> raw;
        if(!objectPixels(o->sprite,w,h,raw)) return false;
        if(x+w<=0 || y+h<=0) continue;
        for(int j=std::max(0,-y);j<std::min(h,H-y);++j)
            for(int i=std::max(0,-x);i<std::min(w,W-x);++i)
                if(auto c=raw[j*w+i]) rgb[(y+j)*W+x+i]=c;
    }
    Image im{rgb.data(),W,H,1,PIXELFORMAT_UNCOMPRESSED_R5G6B5};
    ImageDrawCircleLines(&im,W/2,H/2,10,ORANGE);
    ImageDrawCircle(&im,W/2,H/2,3,RAYWHITE);
    return ExportImage(im,(stem+"-source.png").c_str());
}
int sampled=0;
bool sampleViews(Scene& s,const std::vector<std::pair<int,int>>& portals) {
    // Camera probes only. Do not drive network transfers or alter a save.
    auto draw=[&](int x,int z) {
        s.actors[0].x=float(x);s.actors[0].z=float(z);
        s.actors[0].pose=Cast;
        if(!Draw(frame.data(),stride*2,width,height)) return false;
        for(int y=0;y<height;y++) if(frame[y*stride+width]!=0xbeef) return false;
        int pickX=0,pickZ=0;
        if(!Ground(width/2,height/2,pickX,pickZ) && x>3 && z>3 && x<s.width-3 && z<s.height-3) return false;
        ++sampled;
        return true;
    };
    for(int v:{1,3}) for(int u:{1,3}) {
        int x=s.width*u/4,z=s.height*v/4,best=0x7fffffff,cx=x,cz=z;
        for(int j=0;j<s.height;j++) for(int i=0;i<s.width;i++) {
            if(s.cells[j*s.width+i].block&2) continue;
            int d=(x-i)*(x-i)+(z-j)*(z-j);
            if(d<best) {best=d;cx=i;cz=j;}
        }
        if(!draw(cx,cz)) return false;
    }
    for(auto p:portals) if(!draw(p.first,p.second)) return false;
    return true;
}
