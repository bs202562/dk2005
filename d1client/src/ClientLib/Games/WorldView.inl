// The game thread owns all MZone and sprite-pack references. World3D receives
// values and object IDs only; pick results are resolved again on every click.
namespace {
CSpritePack* worldTiles = nullptr;
bool ReadWorldTile(unsigned id, unsigned short* pixels)
{
    if (!worldTiles || id == SPRITEID_NULL || id >= worldTiles->GetSize()) return false;
    CSprite& sprite = (*worldTiles)[WORD(id)];
    if (!sprite.IsInit() || sprite.GetWidth()!=48 || sprite.GetHeight()!=24) return false;
    sprite.Blt(pixels,96);
    return true;
}

World3D::Pose WorldPose(MCreature& actor)
{
    using namespace World3D;
    const int a=actor.GetAction();
    if (actor.IsDead() || actor.IsFakeDie() || a==ACTION_DIE) return Fall;
    if (a==ACTION_STAND) return Rest;
    if (a==ACTION_MOVE) return Run;
    if (a==ACTION_MAGIC) return Cast;
    if (a==ACTION_DAMAGED || a==ACTION_DRAINED) return Stagger;
    if (actor.IsSlayer())
    {
        if (a==ACTION_SLAYER_MOTOR_MOVE) return Run;
        if (a==ACTION_SLAYER_MOTOR_STAND) return Rest;
        if (a==ACTION_SLAYER_GUN_SR || a==ACTION_SLAYER_GUN_AR ||
            a==ACTION_SLAYER_GUN_SG || a==ACTION_SLAYER_GUN_SMG ||
            (a>=ACTION_SLAYER_GUN_SR_SLOW && a<=ACTION_SLAYER_GUN_SMG_FAST)) return Shoot;
        if (a==ACTION_SLAYER_THROW_POTION || a==ACTION_SLAYER_THROW_WEAPON) return Cast;
    }
    else if (actor.IsVampire())
    {
        if (a==ACTION_VAMPIRE_DRAIN) return Drain;
        if (a==ACTION_VAMPIRE_MAGIC_CASTING) return Cast;
    }
    else if (actor.IsOusters())
    {
        if (a==ACTION_OUSTERS_STAND || a==ACTION_OUSTERS_FAST_MOVE_STAND ||
            a==ACTION_OUSTERS_WING_STAND || a==ACTION_OUSTERS_UNICORN_STAND) return Rest;
        if (a==ACTION_OUSTERS_MOVE || a==ACTION_OUSTERS_FAST_MOVE_MOVE ||
            a==ACTION_OUSTERS_WING_MOVE || a==ACTION_OUSTERS_UNICORN_MOVE) return Run;
        if (a==ACTION_OUSTERS_MAGIC_ATTACK) return Cast;
        if (a==ACTION_OUSTERS_DRAIN) return Drain;
    }
    return Slash;
}

bool VisibleInWorld(MCreature* c)
{
    if (!c || c==g_pPlayer || c->IsCutHeight() || c->IsInvisible() || c->IsUndergroundCreature()) return false;
    if (c->IsOusters() && c->IsInGroundElemental() && !g_pPlayer->IsOusters()) return false;
    return (g_pPlayer->IsVampire() && g_pZone->GetID()!=3001) ||
        (!g_pPlayer->IsVampire() && (!c->IsInDarkness() || c->IsNPC())) ||
        g_pPlayer->HasEffectStatus(EFFECTSTATUS_LIGHTNESS) || g_pPlayer->HasEffectStatus(EFFECTSTATUS_GHOST);
}

World3D::Element SpellElement(int skill)
{
    using namespace World3D;
    switch (skill)
    {
    case SKILL_ICE_OF_SOUL_STONE: case SKILL_ICE_HORIZON:
    case SKILL_ICE_FIELD: case SKILL_ICE_LANCE: case SKILL_ICE_HAIL:
    case SKILL_ICE_AUGER: case SKILL_ICE_WAVE: case SKILL_WATER_SHIELD: return Frost;
    case SKILL_FIRE_WAVE: case SKILL_METEOR_STORM:
    case SKILL_FIRE_PIERCING: case SKILL_HELLFIRE: case SKILL_FIRE_FORCE:
    case SKILL_FIRE_OF_SOUL_STONE: return Flame;
    case SKILL_POISON_STORM_WIDE: case SKILL_ACID_STORM_WIDE:
    case SKILL_ACID_STRIKE: case SKILL_ACID_STORM: case SKILL_POISON_STRIKE:
    case SKILL_POISON_STORM: case SKILL_POISON_MESH: case SKILL_ACID_ERUPTION: return Venom;
    case SKILL_BLOODY_BURST: case SKILL_BLOOD_CURSE: case SKILL_BLOOD_DRAIN2:
    case SKILL_BLOOD_DRAIN: case SKILL_BLOODY_STRIKE: case SKILL_BLOODY_STORM:
    case SKILL_BLOODY_WAVE: return Blood;
    case SKILL_SUMMON_SYLPH:
    case SKILL_HOLY_ARROW: case SKILL_HOLY_BLAST: case SKILL_HOLY_CROSS:
    case SKILL_LIGHT_BALL: case SKILL_SWORD_RAY: case SKILL_LIGHTNING_HAND:
    case SKILL_LIGHTNESS: case SKILL_SWORD_OF_THOR: return Radiance;
    default: return Neutral;
    }
}

void AddSpell(MEffect* e)
{
    if (!e || e->GetEffectType()==MEffect::EFFECT_SCREEN || e->GetEffectType()==MEffect::EFFECT_ATTACH) return;
    auto element=SpellElement(e->GetActionInfo());
    bool moving=e->GetEffectType()>=MEffect::EFFECT_MOVING && e->GetEffectType()<=MEffect::EFFECT_PARABOLA;
    if (!moving && element==World3D::Neutral) return;
    World3D::Current().spells.push_back({e->GetPixelX()/float(TILE_X),e->GetPixelY()/float(TILE_Y),
        e->GetPixelZ()/float(TILE_X),element,moving,e->GetID()});
}

void AddWorldActor(MCreature& c)
{
    World3D::Actor a;
    a.id=c.GetID();
    if(c.GetName()) a.name=c.GetName();
    a.style=c.GetCreatureType();
    a.kind=c.IsNPC()?World3D::Citizen:(&c!=g_pPlayer && !c.IsPlayerOnly())?World3D::Beast:
        c.IsSlayer()?World3D::Slayer:
        c.IsVampire()?World3D::Vampire:c.IsOusters()?World3D::Ousters:World3D::Beast;
    const auto& info=(*g_pCreatureTable)[c.GetCreatureType()];
    a.sprite=info.SpriteTypes[c.GetSpriteIndex()];
    a.moveRatio=info.MoveRatio;
    a.wolf=a.style==CREATURETYPE_WOLF || a.style==CREATURETYPE_WILD_WOLF ||
        (a.kind==World3D::Beast && a.sprite==59);
    a.bat=a.style==CREATURETYPE_BAT || a.style==CREATURETYPE_FLITTERMOUSE;
    a.x=c.GetPixelX()/float(TILE_X);
    a.z=c.GetPixelY()/float(TILE_Y);
    a.direction=c.GetDirection();
    a.female=c.IsFemale();
    a.flying=c.IsFlyingCreature();
    a.pose=WorldPose(c);
    a.skill=c.GetUsedActionInfo();
    a.element=SpellElement(a.skill);
    a.selected=c.GetID()==g_pTopView->GetSelectedCreature();
    int count=c.GetActionCountMax();
    a.progress=count>1?float(c.GetActionCount())/(count-1):.5f;
    a.hp=int(c.GetHP());
    a.health=c.GetMAX_HP()>0?float(c.GetHP())/c.GetMAX_HP():1;
    if (auto* wear=dynamic_cast<MCreatureWear*>(&c))
    {
        const auto& hand=wear->GetAddonInfo(ADDON_RIGHTHAND);
        if (hand.bAddon)
        {
            a.ranged=hand.ItemClass==ITEM_CLASS_SG || hand.ItemClass==ITEM_CLASS_SMG ||
                hand.ItemClass==ITEM_CLASS_AR || hand.ItemClass==ITEM_CLASS_SR;
            a.blade=hand.ItemClass==ITEM_CLASS_SWORD || hand.ItemClass==ITEM_CLASS_BLADE;
        }
    }
    World3D::Current().actors.push_back(a);
}

CSpritePack* worldImages=nullptr;
bool ReadWorldObject(unsigned id,int& w,int& h,std::vector<unsigned short>& pixels)
{
    if (!worldImages || id>=worldImages->GetSize()) return false;
    CSprite& image=worldImages->Get(WORD(id));
    w=image.GetWidth(); h=image.GetHeight();
    if (w<=0 || h<=0) return true;
    if (!image.IsInit() || w>4096 || h>4096) return false;
    pixels.assign(w*h,0);
    image.Blt(pixels.data(),w*2);
    return true;
}

void PlaceWorldDetails()
{
    auto& scene=World3D::Current();
    scene.objectPixels=ReadWorldObject;
    for (const auto& pair:g_pZone->GetImageObjects()) {
        auto* obj=pair.second;
        if (!obj) continue;
        if (obj->GetObjectType()==MObject::TYPE_IMAGEOBJECT) {
            scene.objects.push_back({unsigned(pair.first),obj->GetSpriteID(),obj->GetImageObjectID(),obj->GetPixelX(),
                obj->GetPixelY(),obj->GetViewpoint(),int(obj->GetWallDirection())});
        } else if (obj->GetObjectType()==MObject::TYPE_ANIMATIONOBJECT) {
            const auto* anim=static_cast<const MAnimationObject*>(obj);
            scene.effects.push_back({obj->GetPixelX(),obj->GetPixelY(),obj->GetViewpoint(),
                anim->GetFrameID(),anim->GetBltType()});
        }
        // Shadow records are projections of these same objects in the 2D view.
    }
}

// The original information layer draws over the final image. Keep its live
// rows clear, without acquiring another GDI context on the locked surface.
void ReserveWorldNotices(World3D::Scene& scene,int width,int height)
{
    scene.notices.clear();
    if (g_pEventManager->GetEventByFlag(EVENTFLAG_NOT_DRAW_INFORMATION)) return;
    int y=(g_pPlayer->IsSlayer()?45:48)+10+70+20; // MTopView::DrawInformation
    auto rows=[&](CMessageArray* list,int step){
        if (!list) return;
        for (int i=0;i<list->GetSize();++i)
        {
            const char* line=(*list)[i];
            if (!line || !*line) continue;
            // GBK takes two bytes per ideograph. Allow a little extra space
            // for wide Latin letters, antialiasing and the offset shadow.
            int extent=int(strlen(line))*10+8;
            scene.notices.push_back({8,y-2,extent,step+4});
            y+=step;
        }
    };
    rows(g_pSystemMessage,20);
    rows(g_pGMMessage,16);
    rows(g_pNoticeMessage,16);
    if (g_pEventMessage) for (int i=0;i<g_pEventMessage->GetSize();++i)
        if ((*g_pEventMessage)[i][0])
        {
            scene.notices.push_back({width/4-2,height/4-2,width/2+4,24});
            break;
        }
}

void DrawWorldView(CSpriteSurface& surface, CSpritePack& tiles, CSpritePack& images)
{
    if (!World3D::Enabled() || !g_pZone || !g_pPlayer) return;
    auto& scene=World3D::Current();
    if (scene.zone!=g_pZone->GetID() || scene.width!=g_pZone->GetWidth() || scene.height!=g_pZone->GetHeight())
    {
        World3D::Invalidate();
        scene.zone=g_pZone->GetID();
        scene.width=g_pZone->GetWidth(); scene.height=g_pZone->GetHeight();
        scene.cells.resize(scene.width*scene.height);
        for (int y=0;y<scene.height;y++) for (int x=0;x<scene.width;x++)
        {
            const MSector& sec=g_pZone->GetSector(x,y);
            auto& tile=scene.cells[y*scene.width+x];
            tile.image=sec.GetSpriteID();
            tile.block=sec.IsBlockAll();
            tile.portal=sec.IsPortal()!=0;
        }
        scene.tilePixels=ReadWorldTile;
        PlaceWorldDetails();
    }
    ReserveWorldNotices(scene,surface.GetWidth(),surface.GetHeight());
    scene.dark=g_pPlayer->IsInDarkness() && !g_pPlayer->IsVampire() &&
        !g_pPlayer->HasEffectStatus(EFFECTSTATUS_LIGHTNESS) && !g_pPlayer->HasEffectStatus(EFFECTSTATUS_GHOST);
    scene.actors.clear();
    AddWorldActor(*g_pPlayer);
    auto creature=g_pZone->GetCreatureBegin();
    for (int i=0,n=g_pZone->GetCreatureNumber();i<n;++i,++creature)
        if (VisibleInWorld(creature->second)) AddWorldActor(*creature->second);
    auto item=g_pZone->GetItemBegin();
    for (int i=0,n=g_pZone->GetItemNumber();i<n;++i,++item)
    {
        MItem* p=item->second;
        if (!p || scene.dark || !g_pZone->IsPositionInZone(p->GetX(),p->GetY()) ||
            g_pZone->GetSector(p->GetX(),p->GetY()).HasDarkness()) continue;
        World3D::Actor a;
        a.id=p->GetID(); a.x=p->GetX(); a.z=p->GetY();
        a.kind=p->GetItemClass()==ITEM_CLASS_CORPSE?World3D::Remains:World3D::Loot;
        a.emptyCorpse=a.kind==World3D::Remains && !p->GetNumber();
        if(a.kind==World3D::Remains && g_pCreatureTable)
        {
            // Copy appearance while the item owns the creature. A partially
            // loaded corpse can still be picked by its original item ID.
            auto* body=static_cast<MCorpse*>(p)->GetCreature();
            if(body && unsigned(body->GetCreatureType())<unsigned(g_pCreatureTable->GetSize()))
            {
                auto& sprites=(*g_pCreatureTable)[body->GetCreatureType()].SpriteTypes;
                a.style=body->GetCreatureType();
                a.direction=body->GetDirection();
                int n=body->GetSpriteIndex();
                if(n>=0 && n<sprites.GetSize()) a.sprite=sprites[n];
                else if(sprites.GetSize()>0) a.sprite=sprites[0];
                a.wolf=a.style==CREATURETYPE_WOLF || a.style==CREATURETYPE_WILD_WOLF || a.sprite==59;
                a.bat=a.style==CREATURETYPE_BAT || a.style==CREATURETYPE_FLITTERMOUSE;
            }
        }
        if ((g_pTopView->IsDrawItemNameList() || a.id==g_pTopView->GetSelectedItemID()) && p->GetName())
            a.name=p->GetName();
        scene.actors.push_back(a);
    }
    scene.spells.clear();
    const int activeSkill=g_pPlayer->GetSpecialActionInfo();
    scene.cooldownMs=scene.durationMs=0;
    scene.selectedElement=SpellElement(activeSkill);
    scene.selectedName.clear();
    scene.skillReady=false;
    if(g_pSkillInfoTable && activeSkill>0 && activeSkill<g_pSkillInfoTable->GetSize()) {
        const auto& skill=(*g_pSkillInfoTable)[activeSkill];
        scene.cooldownMs=skill.GetAvailableTimeLeft();
        scene.durationMs=skill.GetCurrentDelayTime();
        scene.skillReady=skill.IsEnable() && !skill.IsPassive() &&
            g_pSkillAvailable && g_pSkillAvailable->IsEnableSkill((ACTIONINFO)activeSkill);
        if(skill.GetHName()) scene.selectedName=skill.GetHName();
    }
    auto flying=g_pZone->GetEffects();
    for (int i=0,n=g_pZone->GetEffectCount();i<n;++i,++flying) AddSpell(flying->second);
    for (auto it=g_pZone->GetGroundEffects();it!=g_pZone->GetGroundEffectsEnd();++it) AddSpell(it->second);
    if (g_pGameTime) {
        g_pGameTime->SetCurrentTime(g_CurrentTime);
        scene.hour=g_pGameTime->GetHour()+g_pGameTime->GetMinute()/60.f+g_pGameTime->GetSecond()/3600.f;
    }
    scene.rain=g_pWeather && g_pWeather->GetWeatherType()==MWeather::WEATHER_RAIN;
    scene.snow=g_pWeather && g_pWeather->GetWeatherType()==MWeather::WEATHER_SNOW;
    worldImages=&images;
    worldTiles=&tiles;
    bool drawn=World3D::Draw(static_cast<WORD*>(surface.GetSurfacePointer()),surface.GetSurfacePitch(),
        surface.GetWidth(),surface.GetHeight());
    worldTiles=nullptr;
    worldImages=nullptr;
    if (!drawn) { World3D::Toggle(); return; }
    if (auto* action=World3D::NearestInteraction()) {
        const char* hint=action->kind==World3D::Citizen?"[F] \xbd\xbb\xcc\xb8":
            action->kind==World3D::Loot?"[F] \xca\xb0\xc8\xa1":"[F] \xbc\xec\xb2\xe9\xca\xac\xcc\xe5";
        int x=surface.GetWidth()/2-int(strlen(hint))*3;
        int y=surface.GetHeight()-187;
        surface.GDI_Text(x+1,y+1,hint,0);
        surface.GDI_Text(x,y,hint,RGB(255,227,159));
    }

}
}
