// Included by WorldView.inl. Sample live game state once per presented frame.
// No item, gear or option-table pointers survive into the renderer.
#include "PacketFunction.h"
#include <cstdio>
#include <cstdlib>

namespace {
namespace WorldWearSnapshot {
using namespace World3D;

// MPlayerGear has a different native order in each race. In particular the
// hand indices and the overlaid slots are different even for similar items.
constexpr WearSlot human[] = {
    WearHelm, WearNeck, WearCoat, WearLeft, WearRight, WearGloves, WearBelt, WearTrouser,
    WearBracelet1, WearBracelet2, WearRing1, WearRing2, WearRing3, WearRing4, WearBoots,
    WearZap1, WearZap2, WearZap3, WearZap4, WearReceiver, WearShoulder,
    WearChain, WearCue1, WearCue2, WearBible1, WearBible2, WearBible3, WearBible4, WearBible5, WearBible6
};
constexpr WearSlot vampire[] = {
    WearNeck, WearCoat, WearBracelet1, WearBracelet2, WearRing1, WearRing2, WearRing3, WearRing4,
    WearEarring1, WearEarring2, WearLeft, WearRight, WearAmulet1, WearAmulet2, WearAmulet3, WearAmulet4,
    WearZap1, WearZap2, WearZap3, WearZap4, WearBelt, WearHelm,
    WearChain, WearCue1, WearCue2, WearBible1, WearBible2, WearBible3, WearBible4, WearBible5, WearBible6
};
constexpr WearSlot ousters[] = {
    WearHelm, WearCoat, WearLeft, WearRight, WearBoots, WearBracelet1, WearBracelet2, WearRing1, WearRing2,
    WearNeck, WearAmulet2, WearAmulet3, WearStone1, WearStone2, WearStone3, WearStone4,
    WearZap1, WearZap2, WearZap3, WearZap4, WearBelt, WearGloves,
    WearChain, WearCue1, WearCue2, WearBible1, WearBible2, WearBible3, WearBible4, WearBible5, WearBible6
};
static_assert(_countof(human)==MSlayerGear::MAX_GEAR_SLAYER &&
    human[MSlayerGear::GEAR_SLAYER_RIGHTHAND]==WearRight &&
    human[MSlayerGear::GEAR_SLAYER_TROUSER]==WearTrouser, "Slayer gear layout changed");
static_assert(_countof(vampire)==MVampireGear::MAX_GEAR_VAMPIRE &&
    vampire[MVampireGear::GEAR_VAMPIRE_RIGHTHAND]==WearRight &&
    vampire[MVampireGear::GEAR_VAMPIRE_COAT]==WearCoat, "Vampire gear layout changed");
static_assert(_countof(ousters)==MOustersGear::MAX_GEAR_OUSTERS &&
    ousters[MOustersGear::GEAR_OUSTERS_RIGHTHAND]==WearRight &&
    ousters[MOustersGear::GEAR_OUSTERS_BOOTS]==WearBoots, "Ousters gear layout changed");

// The server sends 377 for equipment without an option. Keep the authored
// material in that case. Hair and skin use independent palette channels.
constexpr int nativeCloth = 377;
unsigned palette(int index)
{
    if (index < 0 || index > 0xffff) return 0;
    if (index >= MAX_COLORSET) {
        if (!g_pClientConfig) return 0;
        index=MItem::GetSpecialColorItemColorset(WORD(index));
    }
    if (index < 0 || index >= MAX_COLORSET) return 0;
    const WORD c=CIndexSprite::ColorSet[index][MAX_COLORGRADATION_HALF];
    return unsigned(CFrameBuffer::Red(c)*255/31)<<16 |
           unsigned(CFrameBuffer::Green(c)*255/31)<<8 | unsigned(CFrameBuffer::Blue(c)*255/31);
}

const ITEMTABLE_INFO* entry(int cls,int type)
{
    if (!g_pItemTable || cls<0 || cls>=g_pItemTable->GetSize() || type<0) return nullptr;
    const auto& group=(*g_pItemTable)[cls];
    return type<group.GetSize()?&group[type]:nullptr;
}

void readColors(WearItem& out,const MCreatureWear::ADDON_INFO& addon)
{
    out.color1=addon.ColorSet1;
    out.color2=addon.ColorSet2;
    if (addon.bEffectColor) out.effect=addon.EffectColorSet;
}

// PC*Info3 builds temporary items to represent a *shape*. GCChangeShape
// instead carries a real item type. Identical prototypes are ambiguous once
// stored in ADDON_INFO, so only claim a type when it is distinguishable.
template<size_t N>
bool prototype(const MCreatureWear::ADDON_INFO& add,MItem* const (&items)[N])
{
    for (const auto* item:items)
        if (item && item->GetItemClass()==add.ItemClass && item->GetItemType()==add.ItemType) return true;
    return false;
}

bool shapeOnly(const MCreatureWear::ADDON_INFO& add)
{
    switch (add.ItemClass) {
    case ITEM_CLASS_HELM: return prototype(add,g_pPacketItemHelm);
    case ITEM_CLASS_COAT: return prototype(add,g_pPacketItemJacket);
    case ITEM_CLASS_TROUSER: return prototype(add,g_pPacketItemPants);
    case ITEM_CLASS_SHIELD: return prototype(add,g_pPacketItemShield);
    case ITEM_CLASS_MOTORCYCLE: return prototype(add,g_pPacketItemMotorcycle);
    case ITEM_CLASS_VAMPIRE_COAT: return prototype(add,g_pPacketItemVampireCoat);
    case ITEM_CLASS_VAMPIRE_WEAPON: return prototype(add,g_pPacketItemVampireArm);
    case ITEM_CLASS_OUSTERS_COAT: return prototype(add,g_pPacketItemOustersCoat);
    case ITEM_CLASS_OUSTERS_CHAKRAM: case ITEM_CLASS_OUSTERS_WRISTLET:
        return prototype(add,g_pPacketItemOustersArm);
    case ITEM_CLASS_SHOULDER_ARMOR: return add.ItemType==0;
    default: return prototype(add,g_pPacketItemWeapon);
    }
}

void readAddon(Actor& a,WearSlot slot,const MCreatureWear::ADDON_INFO& add)
{
    if (!add.bAddon || add.ItemClass<0 || add.ItemClass>=MAX_ITEM_CLASS) return;
    auto& out=a.wear[slot];
    out.itemClass=add.ItemClass;
    if (add.ItemType!=ITEMTYPE_NULL && !shapeOnly(add)) {
        out.itemType=add.ItemType;
        if (auto* info=entry(out.itemClass,out.itemType)) out.itemStyle=std::int16_t(info->ItemStyle);
    }
    if (add.FrameID!=FRAMEID_NULL) out.frame=add.FrameID;
    readColors(out,add);
}

void readVisible(Actor& a,const MCreatureWear& c)
{
    const auto& coat=c.GetAddonInfo(ADDON_COAT);
    const auto& legs=c.GetAddonInfo(ADDON_TROUSER);
    const auto& hand=c.GetAddonInfo(ADDON_RIGHTHAND);
    // RemoveAddonItem restores 2D base frames, including bAddon=true and a
    // dummy item type 0. Only render gear that the appearance distinguishes.
    if (a.kind==World3D::Slayer) {
        const int off=a.female?SLAYER_FEMALE_ADDON_OFFSET:0;
        if (coat.FrameID!=ADDONID_COAT0+off) readAddon(a,WearCoat,coat);
        if (legs.FrameID!=ADDONID_TROUSER0+off) readAddon(a,WearTrouser,legs);
        if (c.IsAdvancementClass() && a.wear[WearTrouser].equipped() && legs.ColorSet1==c.GetBodyColor1())
            a.wear[WearTrouser].color1=legs.ColorSet2;
        readAddon(a,WearHelm,c.GetAddonInfo(ADDON_HELM));
        readAddon(a,WearShoulder,c.GetACAddonInfo(AC_ADDON_SHOULDER));
        readAddon(a,WearLeft,c.GetAddonInfo(ADDON_LEFTHAND));
    } else if (a.kind==World3D::Vampire) {
        // SetAddonToVampire writes coat *shape* to color2. The actual color
        // lives on the body. A shape change or removal resets color2 to 377.
        if (coat.ItemType!=0 || (coat.ColorSet2!=VAMPIRE_COAT_BASIC &&
            (coat.ColorSet2!=nativeCloth || c.GetBodyColor2()!=nativeCloth))) {
            readAddon(a,WearCoat,coat);
            a.wear[WearCoat].color2=c.GetBodyColor2();
        }
    } else {
        // The legacy Ousters packet shares one frame for BASIC and COAT1
        // and one gauntlet for bare hands and wristlet 0. Avoid inventing
        // equipment when neither type nor color distinguishes those cases.
        if (coat.ItemType!=0 || coat.ColorSet2!=nativeCloth) readAddon(a,WearCoat,coat);
        if (legs.ItemClass==ITEM_CLASS_OUSTERS_BOOTS) readAddon(a,WearBoots,legs);
        else if (legs.bAddon && legs.ItemClass==ITEM_CLASS_NULL && legs.ColorSet1!=nativeCloth) {
            auto& boots=a.wear[WearBoots];
            boots.itemClass=ITEM_CLASS_OUSTERS_BOOTS;
            readColors(boots,legs);
        }
        if (hand.ItemClass==ITEM_CLASS_OUSTERS_WRISTLET && hand.ItemType==0 && hand.ColorSet1==nativeCloth) return;
    }
    readAddon(a,WearRight,hand);
}

template<size_t N>
void readGear(Actor& a,const MCreatureWear& c,const MPlayerGear& gear,const WearSlot (&slots)[N])
{
    for (size_t i=0;i<N && i<gear.GetSize();++i) {
        auto* item=gear.GetItem(BYTE(i));
        if (!item || !item->IsAffectStatus()) continue;
        const WearSlot slot=slots[i];
        // Two-hand gear occupies both native slots with the same pointer.
        if (slot==WearLeft && item->IsGearSlotTwoHand()) continue;
        const int cls=item->GetItemClass(), type=item->GetItemType();
        if (cls<0 || cls>=MAX_ITEM_CLASS || type==ITEMTYPE_NULL) continue;
        auto& out=a.wear[slot];
        out.itemClass=cls;
        out.itemType=type;
        out.gearSlot=std::int16_t(i);
        const auto* info=entry(cls,type);
        if (!info) continue;
        out.itemStyle=std::int16_t(info->ItemStyle);
        const int frame=a.female?info->AddonFemaleFrameID:info->AddonMaleFrameID;
        if (frame!=FRAMEID_NULL) out.frame=frame;

        const auto addonSlot=item->GetAddonSlot();
        if (addonSlot<ADDON_MAX || slot==WearShoulder) {
            const auto& addon=slot==WearShoulder?c.GetACAddonInfo(AC_ADDON_SHOULDER):c.GetAddonInfo(addonSlot);
            if (addon.bAddon && addon.ItemClass==cls && addon.ItemType==type)
                readColors(out,addon);
        }
        // Extra slots (gloves, jewellery, etc.) have no 2D addon. A newly
        // equipped item can also be visible before the old action ends.
        const auto& options=item->GetItemOptionList();
        int color=nativeCloth;
        if (item->IsQuestItem()) color=QUEST_ITEM_COLOR;
        else if (item->IsUniqueItem()) color=UNIQUE_ITEM_COLOR;
        else if (!options.empty() && options.front() && g_pItemOptionTable &&
                 options.front()<g_pItemOptionTable->GetSize())
            color=(*g_pItemOptionTable)[options.front()].ColorSet;
        if (out.color1<0) out.color1=slot==WearCoat?c.GetBodyColor1():color;
        if (out.color2<0) out.color2=color;
        // An old addon can have the same type, but different options. Never
        // carry a previous item's dye through a swap of two matching models.
        if (slot==WearCoat) out.color2=color;
        else out.color1=color;
    }
}

// Optional local diagnostic. Record state changes only, excluding identity,
// network IDs, inventory contents and the color pulses of unique items.
void trace(const Actor& a)
{
    static FILE* file=[]() -> FILE* {
        const char* enabled=std::getenv("DK_WEAR_PROFILE");
        if (!enabled || enabled[0]!='1' || enabled[1]) return nullptr;
        auto* f=std::fopen("../build/world-regression/wear.csv","w");
        if (f) std::fputs("change,race,female,skin,slot,gearSlot,itemClass,itemType,frame,style,color1,color2,effect,tint\n",f);
        return f;
    }();
    if (!file) return;
    static WearItem previous[WearCount];
    static int race=-1;
    static bool female=false;
    static unsigned skin=0,change=0;
    const bool start=race!=a.kind || female!=a.female || skin!=a.skinTint;
    bool changed=false;
    for (int slot=0;slot<WearCount;++slot) {
        const auto& w=a.wear[slot];
        auto& p=previous[slot];
        if ((!start || (slot!=WearHair && !w.equipped())) &&
            p.itemClass==w.itemClass && p.itemType==w.itemType && p.gearSlot==w.gearSlot &&
            p.frame==w.frame && p.itemStyle==w.itemStyle && p.color1==w.color1 &&
            p.color2==w.color2 && p.effect==w.effect) continue;
        p=w;
        std::fprintf(file,"%u,%d,%d,%06X,%d,%d,%d,%d,%d,%d,%d,%d,%d,%06X\n",change,
            int(a.kind),int(a.female),a.skinTint,slot,w.gearSlot,w.itemClass,w.itemType,w.frame,
            w.itemStyle,w.color1,w.color2,w.effect,w.tint);
        changed=true;
    }
    race=a.kind; female=a.female; skin=a.skinTint;
    if (changed) { ++change; std::fflush(file); }
}

void read(Actor& a,MCreatureWear& c)
{
    const bool local=&c==g_pPlayer;
    a.wearKnown=true;
    if (!a.wolf && !a.bat) {
        if (a.kind!=World3D::Ousters) a.skinTint=palette(c.GetBodyColor1());
        auto& hair=a.wear[WearHair];
        if (a.kind==World3D::Slayer) {
            const auto& info=c.GetAddonInfo(ADDON_HAIR);
            if (info.bAddon && info.FrameID!=FRAMEID_NULL) {
                hair.frame=info.FrameID;
                readColors(hair,info);
            }
        } else if (a.kind==World3D::Ousters) hair.color1=c.GetBodyColor1();
        hair.tint=palette(hair.color1);

        const auto* gear=local?g_pPlayer->GetGear():nullptr;
        if (gear) {
            if (a.kind==World3D::Slayer) readGear(a,c,*gear,human);
            else if (a.kind==World3D::Vampire) readGear(a,c,*gear,vampire);
            else readGear(a,c,*gear,ousters);
        } else readVisible(a,c);
        readAddon(a,WearMotor,c.GetAddonInfo(ADDON_MOTOR));
        for (int slot=WearHelm;slot<WearCount;++slot) {
            auto& w=a.wear[slot];
            if (!w.equipped()) continue;
            const int color=w.effect>=0?w.effect:slot==WearCoat?w.color2:w.color1;
            if (color!=nativeCloth) w.tint=palette(color);
        }
        const int hand=a.wear[WearRight].itemClass;
        a.ranged=hand==ITEM_CLASS_SG || hand==ITEM_CLASS_SMG || hand==ITEM_CLASS_AR || hand==ITEM_CLASS_SR;
        a.blade=hand==ITEM_CLASS_SWORD || hand==ITEM_CLASS_BLADE;
    }
    if (local) trace(a);
}
}
}
