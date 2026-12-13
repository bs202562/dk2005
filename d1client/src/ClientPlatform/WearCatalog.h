#pragma once

#include <array>
#include "World3D.h"

// Item class/type are the native zero-based keys from Item.inf. This catalogue
// describes visuals only. Inventory, stats and permissions remain authoritative.
namespace WearCatalog {
struct Entry {
    int itemClass, itemType, icon;
    int maleFrame, femaleFrame; // AddonMale/FemaleFrameID, -1 if absent
    int style, race, sex;       // race bits 1/2/4, sex 0=both 1=male 2=female
    int cut, tier;              // silhouette within class, detail band 0..3
    int element, dyePercent;    // -1=none, fraction of indexed icon pixels (0..100)
    unsigned base, trim, accent; // sRGB 0xRRGGBB before in-game tinting
    const char* utf8;

    const char* name() const { return utf8; }
};

#include "WearCatalogData.inl"

inline const Entry* byType(int itemClass, int itemType) {
    if (itemClass < 0 || itemClass >= categoryCount || itemType < 0) return nullptr;
    const int first = offsets[itemClass], count = offsets[itemClass + 1] - first;
    return itemType < count ? &entries()[first + itemType] : nullptr;
}

// Remote appearances may only give an addon frame. Several items share each
// frame. Pick the first compatible silhouette without asserting exact identity.
// Both frame columns are set even on single-sex designs. Honour the sex flags.
inline const Entry* byFrame(int itemClass, int frame) {
    if (itemClass < 0 || itemClass >= categoryCount || frame < 0) return nullptr;
    for (int i = offsets[itemClass]; i < offsets[itemClass + 1]; ++i) {
        const Entry& e = entries()[i];
        if ((e.sex != 2 && frame == e.maleFrame) ||
            (e.sex != 1 && frame == e.femaleFrame)) return &e;
    }
    return nullptr;
}

inline const Entry* find(const World3D::WearItem& item) {
    const Entry* exact = byType(item.itemClass, item.itemType);
    return exact ? exact : byFrame(item.itemClass, item.frame);
}
}
