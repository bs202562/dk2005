// Headless regression for the legacy game -> World3D boundary. Build against
// the real slot/class/shape enums and catalogue. Only the live objects and
// their global pointers are replaced. Nothing here opens a game session.
#ifdef NDEBUG
#undef NDEBUG // Exercise all assertions in the Release test target too.
#endif
#include <cassert>
#include <list>
#include "WearCatalog.h"
#include "ItemClassDef.h"
#include "MTypeDef.h"
#include "AddonDef.h"
#include "PacketItemDef.h"

using WORD=unsigned short;
using BYTE=unsigned char;
enum {MAX_COLORSET=795, MAX_COLORGRADATION_HALF=15, QUEST_ITEM_COLOR=0xfffe,
      UNIQUE_ITEM_COLOR=0xffff, FRAMEID_NULL=0xffff};
struct ITEMTABLE_INFO { int ItemStyle; WORD AddonFemaleFrameID, AddonMaleFrameID; };
struct Option { int ColorSet; };
template<class T> struct Table : std::vector<T> { int GetSize() const {return int(this->size());} };
Table<Table<ITEMTABLE_INFO>> table;
Table<Option> options;
auto* g_pItemTable=&table;
auto* g_pItemOptionTable=&options;
bool g_pClientConfig=true;
struct CIndexSprite { inline static WORD ColorSet[MAX_COLORSET][30]; };
struct CFrameBuffer {
    static BYTE Red(WORD n) {return n>>11;}
    static BYTE Green(WORD n) {return (n>>6)&31;}
    static BYTE Blue(WORD n) {return n&31;}
};
struct MItem {
    int cls,type,addon=ADDON_NULL;
    bool active=true,two=false,quest=false,unique=false;
    std::list<TYPE_ITEM_OPTION> dyes;
    int GetItemType() const {return type;}
    int GetItemClass() const {return cls;}
    int GetAddonSlot() const {return addon;}
    bool IsAffectStatus() const {return active;}
    bool IsGearSlotTwoHand() const {return two;}
    bool IsQuestItem() const {return quest;}
    bool IsUniqueItem() const {return unique;}
    const auto& GetItemOptionList() const {return dyes;}
    static int GetSpecialColorItemColorset(int i) {return i==QUEST_ITEM_COLOR?1:i==UNIQUE_ITEM_COLOR?2:i;}
};
struct MPlayerGear {
    std::array<MItem*,World3D::WearCount> items{};
    int GetSize() const {return int(items.size());}
    MItem* GetItem(BYTE i) const {return items.at(i);}
};
// Use the actual race-specific headers with just the slot manager stubbed.
#define __MPLAYERGEAR_H__
#define OUT
using MSlotItemManager=MPlayerGear;
#include "MSlayerGear.h"
#include "MVampireGear.h"
#include "MOustersGear.h"
#undef OUT
struct MCreatureWear {
    struct ADDON_INFO {
        bool bAddon=false;
        int ItemClass=ITEM_CLASS_NULL, ItemType=ITEMTYPE_NULL, FrameID=FRAMEID_NULL;
        int ColorSet1=377, ColorSet2=377;
        bool bEffectColor=false;
        int EffectColorSet=0;
    };
    std::array<ADDON_INFO,ADDON_MAX> slots;
    ADDON_INFO shoulder;
    int body2=377;
    MPlayerGear gear;
    bool IsAdvancementClass() const {return false;}
    const auto& GetAddonInfo(int i) const {return slots.at(i);}
    const auto& GetACAddonInfo(int) const {return shoulder;}
    int GetBodyColor1() const {return 1;}
    int GetBodyColor2() const {return body2;}
    auto* GetGear() {return &gear;}
};
MCreatureWear local,remote;
auto* g_pPlayer=&local;
// Supply only the packet item prototypes used to distinguish remote shapes.
#define __PACKETFUNCTION_H__
MItem *g_pPacketItemHelm[HELMET_MAX], *g_pPacketItemJacket[JACKET_MAX], *g_pPacketItemPants[PANTS_MAX];
MItem *g_pPacketItemShield[SHIELD_MAX], *g_pPacketItemMotorcycle[MOTORCYCLE_MAX], *g_pPacketItemWeapon[WEAPON_MAX];
MItem *g_pPacketItemVampireArm[VAMPIRE_ARM_MAX], *g_pPacketItemVampireCoat[VAMPIRE_COAT_MAX];
MItem *g_pPacketItemOustersArm[OUSTERS_ARM_MAX], *g_pPacketItemOustersCoat[OUSTERS_COAT_MAX];
#include "WorldWear.inl"

using namespace World3D;
using S=MSlayerGear;
using V=MVampireGear;
using O=MOustersGear;

Actor sample(MCreatureWear& c,Kind kind,bool female=false,bool bat=false) {
    Actor a;
    a.kind=kind; a.female=female; a.bat=bat;
    WorldWearSnapshot::read(a,c);
    return a;
}

void checkLocal(const WearCatalog::Entry& e,Kind kind,int slot,WearSlot target) {
    const bool female=kind==Ousters || e.sex==2;
    MItem item{e.itemClass,e.itemType};
    local.gear.items.at(slot)=&item;
    const Actor a=sample(local,kind,female);
    const auto& w=a.wear[target];
    assert(a.wearKnown && w.gearSlot==slot && WearCatalog::find(w)==&e);
    assert(w.itemClass==e.itemClass && w.itemType==e.itemType && w.itemStyle==e.style);
    assert(w.frame==(female?e.femaleFrame:e.maleFrame));
    for (const auto& other:a.wear) assert(other.equipped()==(&w==&other));
    item.active=false;
    assert(!sample(local,kind,female).wear[target].equipped());
    local.gear.items.at(slot)=nullptr;
    assert(!sample(local,kind,female).wear[target].equipped());
}

void checkCatalogue() {
    // The test names both endpoints so a changed native index cannot silently
    // move an accessory onto the wrong socket.
    struct Placement {int cls; Kind kind; int slot; WearSlot target;};
    constexpr Placement placements[]={
        {8,Slayer,S::GEAR_SLAYER_RING1,WearRing1}, {9,Slayer,S::GEAR_SLAYER_BRACELET1,WearBracelet1},
        {10,Slayer,S::GEAR_SLAYER_NECKLACE,WearNeck}, {11,Slayer,S::GEAR_SLAYER_COAT,WearCoat},
        {12,Slayer,S::GEAR_SLAYER_TROUSER,WearTrouser}, {13,Slayer,S::GEAR_SLAYER_SHOES,WearBoots},
        {16,Slayer,S::GEAR_SLAYER_LEFTHAND,WearLeft}, {18,Slayer,S::GEAR_SLAYER_GLOVE,WearGloves},
        {19,Slayer,S::GEAR_SLAYER_HELM,WearHelm}, {26,Slayer,S::GEAR_SLAYER_BELT,WearBelt},
        {51,Slayer,S::GEAR_SLAYER_RING1,WearRing1},
        {30,Vampire,V::GEAR_VAMPIRE_RING1,WearRing1}, {31,Vampire,V::GEAR_VAMPIRE_BRACELET1,WearBracelet1},
        {32,Vampire,V::GEAR_VAMPIRE_NECKLACE,WearNeck}, {33,Vampire,V::GEAR_VAMPIRE_COAT,WearCoat},
        {42,Vampire,V::GEAR_VAMPIRE_EARRING1,WearEarring1}, {44,Vampire,V::GEAR_VAMPIRE_RIGHTHAND,WearRight},
        {45,Vampire,V::GEAR_VAMPIRE_AMULET1,WearAmulet1}, {52,Vampire,V::GEAR_VAMPIRE_RING1,WearRing1},
        {57,Ousters,O::GEAR_OUSTERS_ARMSBAND1,WearBracelet1}, {58,Ousters,O::GEAR_OUSTERS_BOOTS,WearBoots},
        {59,Ousters,O::GEAR_OUSTERS_RIGHTHAND,WearRight}, {60,Ousters,O::GEAR_OUSTERS_CIRCLET,WearHelm},
        {61,Ousters,O::GEAR_OUSTERS_COAT,WearCoat}, {62,Ousters,O::GEAR_OUSTERS_PENDENT1,WearNeck},
        {63,Ousters,O::GEAR_OUSTERS_RING1,WearRing1}, {64,Ousters,O::GEAR_OUSTERS_STONE1,WearStone1},
        {65,Ousters,O::GEAR_OUSTERS_RIGHTHAND,WearRight},
    };
    for (const auto& e:WearCatalog::entries()) {
        bool found=false;
        for (const auto& p:placements) if (p.cls==e.itemClass) {
            checkLocal(e,p.kind,p.slot,p.target);
            found=true;
        }
        if (!found) {
            const int c=e.itemClass;
            assert(c==14 || c==15 || c==17 || (c>=20 && c<=23) || c==35);
            checkLocal(e,Slayer,S::GEAR_SLAYER_RIGHTHAND,WearRight);
        }
    }
    checkLocal(*WearCatalog::byType(8,0),Slayer,S::GEAR_SLAYER_RING2,WearRing2);
    checkLocal(*WearCatalog::byType(8,0),Slayer,S::GEAR_SLAYER_RING3,WearRing3);
    checkLocal(*WearCatalog::byType(8,0),Slayer,S::GEAR_SLAYER_RING4,WearRing4);
    checkLocal(*WearCatalog::byType(31,1),Vampire,V::GEAR_VAMPIRE_BRACELET2,WearBracelet2);
    checkLocal(*WearCatalog::byType(42,0),Vampire,V::GEAR_VAMPIRE_EARRING2,WearEarring2);
    checkLocal(*WearCatalog::byType(45,1),Vampire,V::GEAR_VAMPIRE_AMULET4,WearAmulet4);
    checkLocal(*WearCatalog::byType(62,0),Ousters,O::GEAR_OUSTERS_PENDENT2,WearAmulet2);
    checkLocal(*WearCatalog::byType(62,0),Ousters,O::GEAR_OUSTERS_PENDENT3,WearAmulet3);
    checkLocal(*WearCatalog::byType(64,0),Ousters,O::GEAR_OUSTERS_STONE2,WearStone2);
    checkLocal(*WearCatalog::byType(64,1),Ousters,O::GEAR_OUSTERS_STONE3,WearStone3);
    checkLocal(*WearCatalog::byType(64,2),Ousters,O::GEAR_OUSTERS_STONE4,WearStone4);
}

void checkSwaps() {
    MItem coat{ITEM_CLASS_COAT,0,ADDON_COAT};
    local.slots[ADDON_COAT]={true,ITEM_CLASS_COAT,0,ADDONID_COAT0,1,377};
    assert(!sample(local,Slayer).wear[WearCoat].equipped());
    local.gear.items[S::GEAR_SLAYER_COAT]=&coat;
    coat.dyes={1};
    auto w=sample(local,Slayer).wear[WearCoat];
    assert(w.equipped() && w.tint==0x0000ff && w.color2==2 && w.frame==1);
    coat.quest=true;
    assert(sample(local,Slayer).wear[WearCoat].tint==0xff0000);
    coat.quest=false; coat.dyes={255};
    assert(sample(local,Slayer).wear[WearCoat].tint==0);
    MItem both{ITEM_CLASS_BLADE,0,ADDON_RIGHTHAND};
    both.two=true;
    local.gear.items[S::GEAR_SLAYER_LEFTHAND]=local.gear.items[S::GEAR_SLAYER_RIGHTHAND]=&both;
    auto a=sample(local,Slayer);
    assert(a.blade && !a.ranged && !a.wear[WearLeft].equipped() && a.wear[WearRight].equipped());
    both.cls=ITEM_CLASS_AR;
    a=sample(local,Slayer);
    assert(!a.blade && a.ranged);
    local.gear.items[V::GEAR_VAMPIRE_RIGHTHAND]=&both;
    assert(!sample(local,Vampire,false,true).wear[WearRight].equipped());
    local.gear.items.fill(nullptr);
}

void checkRemote() {
    MItem jacket{11,0},mantle{33,0},tunic{61,0},wrist{65,0};
    g_pPacketItemJacket[JACKET1]=&jacket;
    g_pPacketItemVampireCoat[VAMPIRE_COAT1]=&mantle;
    g_pPacketItemOustersCoat[OUSTERS_COAT1]=&tunic;
    g_pPacketItemOustersArm[OUSTERS_ARM_GAUNTLET]=&wrist;
    auto& coat=remote.slots[ADDON_COAT];
    auto& legs=remote.slots[ADDON_TROUSER];
    coat={true,11,0,45,1,377}; legs={true,12,0,46,377,1};
    auto a=sample(remote,Slayer,true);
    assert(!a.wear[WearCoat].equipped() && !a.wear[WearTrouser].equipped());
    coat={true,11,0,26,1,2};
    a=sample(remote,Slayer,true);
    assert(a.wear[WearCoat].equipped() && a.wear[WearCoat].itemType==-1 && a.wear[WearCoat].tint==0xff);
    coat.ItemType=3;
    assert(sample(remote,Slayer,true).wear[WearCoat].itemType==3);
    coat={true,33,0,2,1,0};
    assert(!sample(remote,Vampire).wear[WearCoat].equipped());
    coat.ColorSet2=1; remote.body2=2;
    a=sample(remote,Vampire);
    assert(a.wear[WearCoat].equipped() && a.wear[WearCoat].tint==0xff);
    coat={true,61,0,1,1,377}; legs={true};
    remote.slots[ADDON_RIGHTHAND]={true,65,0,1,377,377};
    a=sample(remote,Ousters);
    assert(!a.wear[WearCoat].equipped() && !a.wear[WearRight].equipped() && !a.wear[WearBoots].equipped());
    assert(a.wear[WearHair].tint==0xff0000);
    legs.ColorSet1=2; coat.ColorSet2=2;
    a=sample(remote,Ousters);
    assert(a.wear[WearBoots].equipped() && a.wear[WearBoots].itemType==-1 && a.wear[WearBoots].tint==0xff);
    assert(a.wear[WearCoat].equipped());
}

int main() {
    table.resize(WearCatalog::categoryCount);
    for (const auto& e:WearCatalog::entries()) {
        auto& group=table.at(e.itemClass);
        assert(group.GetSize()==e.itemType);
        group.push_back({e.style,WORD(e.femaleFrame),WORD(e.maleFrame)});
    }
    options.push_back({377}); options.push_back({2});
    CIndexSprite::ColorSet[1][MAX_COLORGRADATION_HALF]=0xf800;
    CIndexSprite::ColorSet[2][MAX_COLORGRADATION_HALF]=0x001f;
    checkCatalogue();
    checkSwaps();
    checkRemote();
    std::printf("Wear snapshot passed for %zu items, swaps, dyes and remote appearances.\n",WearCatalog::entries().size());
}
