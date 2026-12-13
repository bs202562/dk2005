#pragma once
#include <cstdint>

// A deadline is valid only inside its own cooldown interval. Unsigned
// subtraction also handles timeGetTime wrapping during a running cooldown.
constexpr std::uint32_t RemainingSkillMs(std::uint32_t now, std::uint32_t until, std::uint32_t duration)
{
    return until-now<=duration ? until-now : 0;
}
static_assert(RemainingSkillMs(0x96000000u,0,0)==0, "never cast");
static_assert(RemainingSkillMs(0xfffffff0u,0x20u,100)==48, "spans rollover");
static_assert(RemainingSkillMs(0x20u,0x20u,100)==0, "expires at deadline");
static_assert(RemainingSkillMs(0x21u,0x20u,100)==0, "expired");
static_assert(RemainingSkillMs(0x7fffffffu,0x80000001u,100)==2, "crosses sign bit");
