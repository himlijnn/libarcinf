#pragma once
#include <cstdint>
#include <jni.h>

extern uintptr_t g_base;

void installSkillHook();
void installVideoHook();
void installSettingsHook();
void installAutoplayHook();
void installSecurityHook();
void installPotentialHook();
void installAudioHook();
void installKonzetsuHook();
void installFakeOnlineHook();
int potentialCountBeyondScores(void);
int potentialGetX1000(void);

struct SongBestScore
{
    int score;
    int shinyPure;
    int pure;
    int far;
    int lost;
    int health;
    int modifier;
    int64_t date;
    int clearType;
};
bool potentialGetSongBestScore(const char *songId, int difficulty, SongBestScore &out);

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
bool fakeOnlineIsOnlineMode(void);
void fakeOnlineLoadPresets(int out3[3]);
void fakeOnlineSavePresets(const int in3[3]);
int fakeOnlineLoadAvatar(void);
void fakeOnlineSaveAvatar(int charId);
void fakeOnlineOnTopBarInit(void *topBar, const void *title, int a2, int a3, int a4, void *delegate, int a6);
void skillApplyActiveCharStats(void);
void skillSyncChar101Username(const char *name);

void autoplayApply(int on);
void securityApply(int on);
int securityIsNotSaved(void);
void potentialOnToggled(int on);
void konzetsuApply(int index, int on);
void fakeOnlineSetupLoggedOutNetwork(void *root);
void fakeOnlineOnLoggedOutNetworkLoaded(void *root);
void fakeOnlineApplyToUserCell(void *panel, void *root);
