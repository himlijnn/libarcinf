#pragma once
#include <cstdint>
#include <jni.h>

extern uintptr_t g_base;

void startSyncAssets(JavaVM *vm);
void installSkillHook();
void installVideoHook();
void installSettingsHook();
void installAutoplayHook();
void installSecurityHook();
void installPotentialHook();
void installAudioHook();
void installKonzetsuHook();

// 存档读写由 settings.cpp 实现，其它模块只读内存

namespace getPrefs
{
    void Awakened(void);
    void AutoPlay(void);
    void ShowPotential(void);
    void Konzetsu(void);
}

namespace setPrefs
{
    void Awakened(void);
    void AutoPlay(void);
    void ShowPotential(void);
    void Konzetsu(void);
}

int settingsIsAutoPlay(void);
int settingsIsShowPotential(void);
int settingsIsAwakened(int id);
int settingsIsKonzetsuAny(void);
void settingsSetAwaken(int id, int on);

void autoplayApply(int on);
void securityApply(int on);
int securityIsNotSaved(void);
void potentialOnToggled(int on);
void konzetsuApply(int index, int on);
