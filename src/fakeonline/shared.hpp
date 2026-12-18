#pragma once

#include <cstddef>
#include <cstdint>

#include "game.hpp"
#include "hook.hpp"
#include "offset.hpp"
#include "trampoline.hpp"

namespace fakeonline
{
    inline constexpr char PREF_KEY_FAKE_ONLINE[] = "fakeOnline";
    inline constexpr char PREF_KEY_OFFLINE_USERNAME[] = "fakeUsername";
    inline constexpr char PREF_KEY_OFFLINE_BANNER[] = "fakeBanner";
    inline constexpr char PREF_KEY_OFFLINE_PRESETS[] = "fakeCharPresets";
    inline constexpr char PREF_KEY_OFFLINE_AVATAR[] = "fakeCharAvatar";
    inline constexpr char PREF_KEY_PROFILE_VISIBILITY[] = "fakeProfileVisibility";
    inline constexpr char PREF_KEY_PROFILE_SHOW_PTT[] = "fakeProfilePotential";
    inline constexpr char PREF_KEY_COURSE_BYPASS_TICKET[] = "fakeCourseBypassTicket";
    inline constexpr char PREF_KEY_MEMORIES[] = "fakeMemories";
    inline constexpr char PREF_KEY_STAMINA[] = "fakeStamina";
    inline constexpr char PREF_KEY_STAMINA_TS[] = "fakeStaminaTs";
    inline constexpr char PREF_KEY_NEXT_FRAG_STAM_TS[] = "fakeNextFragStamTs";
    inline constexpr char PREF_KEY_COURSE_PREFIX[] = "fakeCourse";
    inline constexpr size_t kVtSetEnabled = 1368; // 0x558

    extern bool g_loaded;
    extern bool g_fakeOnline;
    extern bool g_profileVisibility;
    extern bool g_profileShowPtt;
    extern char g_username[32];
    extern char g_banner[128];

    inline const char *displayUsername()
    {
#if enableFakeUsername
        return g_username;
#else
        return USERNAME_FALLBACK;
#endif
    }

    extern void *g_mainMenuScene;
    extern void *g_loggedOutSideDialog;
    extern void *g_lastTopBar;
    extern void *g_lastUserRoot;
    extern void *g_lastLoggedOutRoot;
    extern void *g_lastResultScene;

    extern bool g_offlineRegisterFlow;
    extern bool g_skipNextSideDialogAnim;
    extern bool g_inFakeLogout;

    extern uint8_t g_fakeUser[0x200];
    extern uint8_t g_fakeAccount[0x40];
    extern bool g_fakeUserInited;

    extern int g_presets[3];
    extern bool g_presetsLoaded;
    extern int g_avatarId;
    extern bool g_avatarLoaded;

    // 兼容 libc++ std::__ndk1::function<void(Ref*, Widget::TouchEventType)>（0x30 字节 SBO）
    struct ClickFuncImpl
    {
        void *const *vtable;
        int tag;
        void (*fn)(int, void *);
        uint64_t pad;
    };

    struct ClickFunction
    {
        ClickFuncImpl impl;
        void *bound;
    };

    extern void *const kClickVtable[12];
    extern void *const kDialogCloseVtable[12];

    void *profileOpNew(size_t size);
    void clickNoop(void *);
    void clickDestroyDealloc(void *self);
    void clickCloneInto(const void *src, void *dst);
    void *clickCloneAlloc(const void *src);
    void bindClick(void *widget, int tag, void (*fn)(int, void *));

    void loadPrefs();
    bool isFakeOnline();
    void loadPresets();
    void savePresets();
    void loadAvatar();
    void saveAvatar();

    void setNodeVisible(void *node, int vis);
    void setNodeEnabled(void *node, int en);
    void setLabel(void *node, const char *text);
    void playClickSound();

    void **onlineSubSlot(size_t offset);
    void **onlineUserSlot();
    void prepareFakeOnlineUser();
    void syncFakeUserCharacter(void *srcUser, bool preferAvatar = false);
    int64_t getFakeNowEpochMs();
    int getFakeUserMemories();
    void addFakeUserMemories(int amount);
    void consumeFakeUserMemories(int cost);
    int getFakeCourseBypassTicket();
    void consumeFakeCourseBypassTicket(int cost);
    int getFakeUserStamina();
    int64_t getFakeUserMaxStaminaTs();
    void consumeFakeUserStamina(int cost);
    void addFakeUserStamina(int amount);
    int64_t getFakeUserNextFragStamTs();
    void setFakeUserNextFragStamTs(int64_t ts);
    void syncFakeUserStamina();

    void updateMainMenuModeButtons(void *scene);
    void refreshFakeOnlineUi();

    bool runSyncDelayedCall(
        void *hostNode, void (*cb)(void *, void *, void *), void *arg0, void *arg1, void *arg2);
    void runFakeSyncOnScene(void *scene, void *btn, void *btnLabel);

    void installUiHooks();
    void installProfileHooks();
    void installResultHooks();
    void installCourseHooks();
    void exitCourseModeSpoof();

    namespace anomaly
    {
        void installHooks();
    }
} // namespace fakeonline
