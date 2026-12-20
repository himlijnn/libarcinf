#pragma once

#include <cstdint>

#include "offset.hpp"

inline constexpr char PREF_KEY_AUTOPLAY[] = "autoPlay";
inline constexpr char PREF_KEY_SHOWPOTENTIAL[] = "fakePotential";
inline constexpr char PREF_KEY_AWAKENED[] = "awakened";

namespace getPrefs
{
    void Awakened(void);
    void AutoPlay(void);
    void ShowPotential(void);
}

namespace setPrefs
{
    void Awakened(void);
    void AutoPlay(void);
    void ShowPotential(void);
}

int settingsIsAutoPlay(void);
int settingsIsShowPotential(void);
int settingsIsAwakened(int id);
void settingsSetAwaken(int id, int on);
void settingsRefreshPotentialGate(void);

void autoplayApply(int on);
void securityApply(int on);
int securityIsNotSaved(void);

void skillApplyActiveCharStats(void);
void skillSyncChar101Username(const char *name);
