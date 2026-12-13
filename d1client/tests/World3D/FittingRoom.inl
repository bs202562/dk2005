// Exercise the same renderer and actor presentation as the game. Replace
// equipment on a persistent actor ID, without reloading the zone or rig.
namespace fitting {
int slotFor(int c) {
    switch(c) {
        case 8: case 30: case 51: case 52: case 63:return WearRing1;
        case 9: case 31: case 57:return WearBracelet1;
        case 10: case 32: case 62:return WearNeck;
        case 11: case 33: case 61:return WearCoat;
        case 12:return WearTrouser;
        case 13: case 58:return WearBoots;
        case 16:return WearLeft;
        case 18:return WearGloves;
        case 19:case 60:return WearHelm;
        case 26:return WearBelt;
        case 42:return WearEarring1;
        case 45:return WearAmulet1;
        case 64:return WearStone1;
        case 14:case 15:case 17:case 20:case 21:case 22:case 23:
        case 35:case 44:case 59:case 65:return WearRight;
        default:return -1;
    }
}
bool equip(Actor& a,int c,int t) {
    int slot=slotFor(c);
    auto e=WearCatalog::byType(c,t);
    if(!e || slot<0 || !(e->race&(1<<a.kind)) || (e->sex && e->sex!=(a.female?2:1))) {
        std::printf("invalid fitting class=%d type=%d race=%d female=%d\n",c,t,int(a.kind),a.female);
        return false;
    }
    auto& w=a.wear[slot];
    w=WearItem{};
    w.itemClass=c;w.itemType=t;w.itemStyle=e->style;
    w.frame=a.female?e->femaleFrame:e->maleFrame;
    return true;
}
bool regalia(Actor& a) {
    a.wearKnown=true;
    if(a.kind==Slayer) {
        return equip(a,11,16+a.female) && equip(a,12,16+a.female) &&
            equip(a,13,6) && equip(a,18,7) && equip(a,14,9);
    } else if(a.kind==Vampire) {
        return equip(a,33,18) && equip(a,44,12);
    } else {
        return equip(a,61,11) && equip(a,58,9) && equip(a,59,10);
    }
}
bool outfit(Actor& a) {
    if(a.kind==Slayer)
        return equip(a,11,12+a.female) && equip(a,12,12+a.female) &&
            equip(a,13,6) && equip(a,18,8) && equip(a,26,3);
    if(a.kind==Vampire)
        return equip(a,33,8+a.female) && equip(a,42,4) && equip(a,45,1);
    return equip(a,61,7) && equip(a,58,7) && equip(a,57,3);
}
bool held(Actor& a) {
    if(a.kind==Slayer) {
        if(a.pose==Shoot) {
            a.ranged=true;
            return equip(a,22,3);
        }
        if(a.pose==Cast || a.pose==Drain) return true;
        return equip(a,14,10) && equip(a,16,7);
    }
    return a.kind==Vampire ? equip(a,44,15) : equip(a,59,10);
}
Actor mannequin(int id) {
    Actor a;
    a.kind=Kind(id/2);a.female=(id%2==1 || id==4);
    a.id=1;a.wearKnown=true;a.x=16;a.z=16;a.direction=3;
    return a;
}
// Record the equipment actually drawn, so the web gallery does not need a
// second, hand-maintained list of outfit IDs. No END marker on a failed run.
struct Album {
    std::string dir;
    std::ofstream manifest;
    bool start(const std::string& path) {
        dir=path;
        std::filesystem::create_directories(dir);
        manifest.open(dir+"/fitting.txt",std::ios::trunc);
        manifest<<"FITTING 1\n";
        return bool(manifest);
    }
    bool write(Image image,const std::string& name,const Actor& a) {
        auto path=dir+"/"+name+".png";
        if(!ExportImage(image,path.c_str())) return false;
        int length=0;
        auto* bytes=LoadFileData(path.c_str(),&length);
        if(!bytes) return false;
        manifest<<name<<" "<<ComputeCRC32(bytes,length);
        UnloadFileData(bytes);
        for(const auto& w:a.wear) if(w.equipped())
            manifest<<" "<<w.itemClass<<"-"<<w.itemType;
        manifest<<"\n";
        return length>0 && bool(manifest);
    }
};
struct Shot {
    int dim=0,count=0;
    std::vector<Color> pixels;
    int changes(const Shot& other) const {
        if(other.dim!=dim || other.pixels.size()!=pixels.size()) return -1;
        int delta=0;
        for(size_t k=0;k<pixels.size();++k) {
            auto a=pixels[k],b=other.pixels[k];
            if(a.a!=b.a || abs(int(a.r)-b.r)+abs(int(a.g)-b.g)+abs(int(a.b)-b.b)>18) ++delta;
        }
        return delta;
    }
    bool take(Actor a,const std::string& name,Album* album=nullptr,Shot* remote=nullptr) {
        auto& s=Current();
        s.actors[0]=a;
        if(!Draw(frame.data(),stride*2,width,height) || !SurfacesLoaded()) return false;
        auto f=ConsumeFrame(width,height);
        if(!f.texture || !HeroMaskTexture() || f.width!=f.height) return false;
        dim=f.width;
        auto read=[&](unsigned texture) {
            Image im=LoadImageFromTexture({texture,dim,dim,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8});
            if(!im.data) return im;
            ImageFlipVertical(&im);
            ImageFormat(&im,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
            return im;
        };
        Image pic=read(f.texture),mask=read(HeroMaskTexture());
        if(!pic.data || !mask.data) {UnloadImage(pic);UnloadImage(mask);return false;}
        auto colors=(Color*)pic.data;
        auto silhouette=(const Color*)mask.data;
        if(remote) {
            // The other actor is one body width to camera right. Keep a
            // separate sample of its torso before applying the hero mask.
            remote->dim=dim;
            remote->pixels.clear();
            for(int y=dim/5;y<dim*3/5;++y)
                remote->pixels.insert(remote->pixels.end(),colors+y*dim+dim*7/10,colors+y*dim+dim*19/20);
            remote->count=int(remote->pixels.size());
        }
        int left=dim,right=0,top=dim,bottom=0;
        count=0;
        for(int k=0;k<dim*dim;++k) {
            if(silhouette[k].r<128) {colors[k]=BLANK;continue;}
            colors[k].a=255;++count;
            left=std::min(left,k%dim);right=std::max(right,k%dim);
            top=std::min(top,k/dim);bottom=std::max(bottom,k/dim);
        }
        pixels.assign(colors,colors+dim*dim);
        UnloadImage(mask);
        bool closeup=s.previewRange>0;
        bool ok=closeup ? (count>dim*dim/8 && top>0 && top<dim/3 && bottom==dim-1) :
            (count>dim*dim/80 && top>0 && left>0 && bottom<dim-1 && right<dim-1);
        if(!ok) std::printf("body mask %s dim=%d n=%d [%d,%d,%d,%d]\n",name.c_str(),dim,count,left,top,right,bottom);
        if(ok && album && closeup) {
            // Shoulders and chest naturally cross the frame. Preserve this
            // camera's composition instead of centring the visible pixels.
            ImageResize(&pic,512,512);
            ok=album->write(pic,name,a);
        } else if(ok && album) {
            int size=std::max(right-left+1,bottom-top+1);
            size+=size/9;
            Image portrait=GenImageColor(size,size,BLANK);
            auto dest=(Color*)portrait.data;
            int x0=(left+right-size)/2,y0=(top+bottom-size)/2;
            for(int y=top;y<=bottom;++y) for(int x=left;x<=right;++x)
                dest[(y-y0)*size+x-x0]=colors[y*dim+x];
            ImageResize(&portrait,512,512);
            ok=album->write(portrait,name,a);
            UnloadImage(portrait);
        }
        UnloadImage(pic);
        return ok;
    }
};
// Keep both actors on screen throughout. A remote coat supplies an addon
// frame, whereas the local coat has an exact class/type from inventory.
bool independentDyes(const Actor& dressed) {
    auto& s=Current();
    Actor self=dressed;
    for(int i=0;i<WearCount;i++) if(i!=WearCoat) self.wear[i]=WearItem{};
    Actor other=self;
    other.id+=31;other.x+=.8f;other.z-=.8f;
    auto& coat=other.wear[WearCoat];
    coat.itemStyle=coat.itemType=-1;
    if(!WearCatalog::find(coat)) return false;
    s.actors.push_back(other);
    Shot first,second,third,remote1,remote2,remote3;
    bool ok=first.take(self,"pair",nullptr,&remote1);
    self.wear[WearCoat].tint=0xb84d1b;
    ok=ok && second.take(self,"local-dye",nullptr,&remote2);
    s.actors[1].wear[WearCoat].tint=0x25ddca;
    ok=ok && third.take(self,"remote-dye",nullptr,&remote3);
    s.actors.resize(1);
    int local=second.changes(first),remote=remote3.changes(remote2);
    int leakRight=remote2.changes(remote1),leakLeft=third.changes(second);
    if(!ok || local<first.count/100 || remote<remote1.count/500 || leakRight!=0 || leakLeft!=0) {
        std::printf("paired dyes race=%d local=%d remote=%d leaks=%d/%d\n",
                    int(self.kind),local,remote,leakRight,leakLeft);
        return false;
    }
    return true;
}
bool check(const std::string& dir) {
    Album output;
    Album* album=dir.empty()?nullptr:&output;
    if(album && !album->start(dir)) return false;
    Invalidate();
    SetWindowSize(dir.empty()?512:1024,dir.empty()?512:1024);
    ConfigureDisplay(100,100);
    Zoom(5);Orbit(-17.f,-79.f);
    constexpr float still=1.43f;
    auto& s=Current();s.previewSeconds=still;
    s.zone=1100;s.width=s.height=32;s.cells.resize(32*32);
    for(auto& t:s.cells) t.image=0;
    s.tilePixels=readTile;s.hour=13;
    s.actors.push_back(mannequin(0));
    Shot bases[5],now,again;
    // Warm up caches and check that all five bodies resolve independently.
    if(!now.take(s.actors[0],"initial")) return false;
    for(int k=0;k<5;k++) {
        if(!bases[k].take(mannequin(k),"base-"+std::to_string(k),album)) return false;
        for(int j=0;j<k;++j) if(bases[k].changes(bases[j])<bases[k].count/10) {
            std::printf("indistinguishable bodies %d/%d\n",k,j);return false;
        }
    }
    int tested=0,garments=0,missed=0,actions=0,identical=0;
    for(const auto& e:WearCatalog::entries()) {
        int k=(e.race==4?4:e.race==2?2:0)+(e.race!=4 && e.sex==2);
        Actor a=mannequin(k);
        if(!equip(a,e.itemClass,e.itemType)) return false;
        std::string id=std::to_string(e.itemClass)+"-"+std::to_string(e.itemType);
        if(!now.take(a,id,album)) {++missed;continue;}
        int delta=now.changes(bases[k]);
        bool cloth=slotFor(e.itemClass)==WearCoat || slotFor(e.itemClass)==WearTrouser;
        if(cloth) {
            ++garments;
            if(delta<now.dim*now.dim/600) {
                std::printf("low garment coverage %s changed=%d\n",id.c_str(),delta);++missed;
            }
        }
        if(delta<=0) {++identical;std::printf("unchanged %s\n",id.c_str());}
        ++tested;
    }
    for(int k=0;k<5;++k) {
        auto a=mannequin(k);
        const std::string id="set-"+std::to_string(k);
        if(!outfit(a) || !independentDyes(a)) return false;
        if(!now.take(a,id,album)) return false;
        Actor recolored=a;
        recolored.wear[WearCoat].tint=0xa04b22;
        if(!again.take(recolored,id+"-dye",album) || again.changes(now)<now.count/100) {
            std::printf("coat dye not visible form=%d\n",k);return false;
        }
        recolored.wear[WearCoat]=WearItem{};
        if(!again.take(recolored,id+"-without-coat") || again.changes(now)<now.count/40 ||
           !again.take(a,id+"-replace-coat") || again.changes(now)!=0) {
            std::printf("coat replacement failed form=%d\n",k);return false;
        }
        // Preserve breathing and hair phases (id % 31, id % 23), but start
        // a new track for each angle so zero-dt interpolation cannot lag.
        constexpr int phaseRepeat=31*23;
        Actor view=a;
        view.direction=5;view.id+=phaseRepeat;
        if(!again.take(view,id+"-side",album) || again.changes(now)<now.count/5) return false;
        view.direction=7;view.id+=phaseRepeat;
        if(!again.take(view,id+"-back",album) || again.changes(now)<now.count/5) return false;
        const float stature=a.female?.97f:1.04f;
        s.previewFocusY=1.60f*stature;
        s.previewRange=.99f*stature;
        bool portrait=again.take(a,id+"-portrait",album);
        s.previewFocusY=s.previewRange=0;
        if(!portrait) return false;
        Shot ready;
        for(int state=0;state<=int(Fall);state++) {
            auto b=a;b.pose=Pose(state);b.progress=state==Drain?.28f:.51f;
            if(!held(b)) return false;
            // A change of held props alone must never count as an action.
            const Shot* idle=b.wear[WearRight].equipped()?&ready:&now;
            Shot matching;
            if(b.ranged) {
                Actor atRest=b;atRest.pose=Rest;atRest.progress=0;
                if(!matching.take(atRest,id+"-idle")) return false;
                idle=&matching;
            }
            if(state==Run) {
                // The presenter correctly treats a stationary Run as Rest.
                // Feed a travelled interval for an actual planted-foot pose.
                s.previewSeconds+=.096f;
                b.x+=.239f;b.z+=.239f;
            } else s.previewSeconds=still;
            if(!again.take(b,id+"-pose-"+std::to_string(state),album)) return false;
            if(state==Rest) {
                if(again.changes(now)<=0) {
                    std::printf("held item missing form=%d\n",k);return false;
                }
                ready=again;
            }
            int delta=again.changes(*idle);
            if(state!=Rest && delta<idle->count/(state==Run?8:40)) {
                std::printf("static pose form=%d state=%d pixels=%d\n",k,state,delta);
                return false;
            }
            if(state==Run) {
                Shot step;
                s.previewSeconds+=.096f;b.x+=.239f;b.z+=.239f;
                if(!step.take(b,id+"-stride") || step.changes(again)<again.count/20) {
                    std::printf("stuck stride form=%d\n",k);return false;
                }
            }
            ++actions;
        }
        if(!again.take(mannequin(k),"unequip") || again.changes(bases[k])!=0) {
            std::printf("residual mesh after unequip form=%d pixels=%d\n",k,again.changes(bases[k]));return false;
        }
        auto formal=mannequin(k);
        if(!regalia(formal) || !GarmentLoaded(a.kind) ||
           !again.take(formal,id+"-ceremony",album) || again.changes(now)<now.count/10 ||
           !again.take(a,id+"-normal") || again.changes(now)!=0) {
            std::printf("regalia swap failed form=%d\n",k);return false;
        }
    }
    std::printf("fitting bodies=5 items=%d garments=%d actions=%d failed=%d unchanged=%d paired=5\n",
        tested,garments,actions,missed,identical);
    if(tested!=int(WearCatalog::entries().size()) || garments!=75 || missed || identical || actions!=40)
        return false;
    if(album) {
        album->manifest<<"END\n";
        album->manifest.close();
        return bool(album->manifest);
    }
    return true;
}
} // namespace fitting
