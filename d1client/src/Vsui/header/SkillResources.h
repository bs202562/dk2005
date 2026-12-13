#pragma once

#include "MSkillManager.h"

namespace SkillResources
{
    // Local passive rows in the original Skill.inf. These are never cast IDs.
    enum { BibleFirst = 373, BibleLast = 384, SweeperFirst = 388, SweeperLast = 399 };
    static_assert(BibleLast - BibleFirst + 1 == HOLYLAND_BONUS_MAX, "Bible count");
    static_assert(SweeperLast - SweeperFirst + 1 == SWEEPER_BONUS_MAX, "Sweeper count");

    inline bool Named(int id)
    {
        if (!g_pSkillInfoTable || id < 0 || id >= g_pSkillInfoTable->GetSize())
            return false;
        const auto& row = (*g_pSkillInfoTable)[id];
        return row.GetHName() && row.GetHName()[0] && row.GetName();
    }

    inline bool Bonus(int id)
    {
        return (id >= BibleFirst && id <= BibleLast) ||
               (id >= SweeperFirst && id <= SweeperLast);
    }
}
