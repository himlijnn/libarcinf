#pragma once

#include <cstddef>
#include <cstdint>

#include "game.hpp"
#include "hook.hpp"
#include "offset.hpp"
#include "trampoline.hpp"

namespace fakeonline
{
    // 账号与资料 (user/me)
    inline constexpr char PREF_KEY_FAKE_ONLINE[] = "fakeOnline";
    inline constexpr char PREF_KEY_OFFLINE_USERNAME[] = "fakeUsername";
    inline constexpr char PREF_KEY_OFFLINE_BANNER[] = "fakeBanner";
    inline constexpr char PREF_KEY_OFFLINE_PRESETS[] = "fakeCharPresets";
    inline constexpr char PREF_KEY_OFFLINE_AVATAR[] = "fakeCharAvatar";
    inline constexpr char PREF_KEY_PROFILE_VISIBILITY[] = "fakeProfileVisibility";
    inline constexpr char PREF_KEY_PROFILE_SHOW_PTT[] = "fakeProfilePotential";
    inline constexpr char PREF_KEY_SHOWPOTENTIAL[] = "fakePotential";

    // 体力与资源 (stamina / ticket / beyond_boost_gauge)
    inline constexpr char PREF_KEY_COURSE_BYPASS_TICKET[] = "fakeTicket";
    inline constexpr char PREF_KEY_MEMORIES[] = "fakeMemories";
    inline constexpr char PREF_KEY_STAMINA[] = "fakeStamina";
    inline constexpr char PREF_KEY_STAMINA_TS[] = "fakeStaminaTs";
    inline constexpr char PREF_KEY_NEXT_FRAG_STAM_TS[] = "fakeNextFragStamTs";
    inline constexpr char PREF_KEY_BEYOND_BOOST_GAUGE[] = "fakeBeyondBoostGauge";

    // 世界模式 (world/map/me)
    inline constexpr char PREF_KEY_WORLD_CURRENT_MAP[] = "fakeWorldMapCurr";
    inline constexpr char PREF_KEY_WORLD_CURR_POSITION_PREFIX[] = "fakeWorldMapCurrPosition_";
    inline constexpr char PREF_KEY_WORLD_CURR_CAPTURE_PREFIX[] = "fakeWorldMapCurrCapture_";
    inline constexpr char PREF_KEY_WORLD_LOCKED_END_TS[] = "fakeWorldLockedEndTs";

    // 搭档技能状态 (char_stats / skill_state)
    inline constexpr char PREF_KEY_MAYA_SKILL_FLAG[] = "fakeMayaState";
    inline constexpr char PREF_KEY_INSIGHT_STATE[] = "fakeInsightState";
    inline constexpr char PREF_KEY_KANAE_STORED_PROG[] = "fakeKanaeStoredProgress";

    // 课题模式 (courses)
    inline constexpr char PREF_KEY_COURSE_PREFIX[] = "fakeCourse";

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

    // 在线状态伪装与生命周期（由 online/core.cpp 统一管理，world / course / result 复用）
    struct OnlineSpoofOptions
    {
        bool withUser = false;
        bool withStamina = true;
        bool withProgBoost = false;
        bool progBoostActive = false;
        bool applyCharStats = false;
    };

    class ScopedOnlineSpoof
    {
    public:
        explicit ScopedOnlineSpoof(const OnlineSpoofOptions &opts);
        explicit ScopedOnlineSpoof(bool withUser)
            : ScopedOnlineSpoof(OnlineSpoofOptions{withUser, true, false, false, false}) {}
        ~ScopedOnlineSpoof();

        ScopedOnlineSpoof(const ScopedOnlineSpoof &) = delete;
        ScopedOnlineSpoof &operator=(const ScopedOnlineSpoof &) = delete;

    private:
        bool active_ = false;
    };

    void enterPersistentOnlineSpoof(const OnlineSpoofOptions &opts);
    void exitPersistentOnlineSpoof();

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
    void resetFakeUserStamina();
    int64_t getFakeUserNextFragStamTs();
    void setFakeUserNextFragStamTs(int64_t ts);
    void syncFakeUserStamina();
    double getFakeBeyondBoostGauge();
    void addFakeBeyondBoostGauge(double playRating);
    int64_t getFakeWorldLockedEndTs();
    void setFakeWorldLockedEndTs(int64_t ts);
    bool getFakeMayaSkillFlag();
    void setFakeMayaSkillFlag(bool on);
    double getFakeKanaeStoredProg();
    void setFakeKanaeStoredProg(double prog);

    struct CharEffectiveStats
    {
        int character_id = 0;
        bool has_uncap = false;
        bool is_uncapped = false;
        const char *skill_id = "";
        float frag = 50.0f;
        float prog = 50.0f;
        float overdrive = 50.0f;
        float prog_skill_increase = 0.0f;
        float over_skill_increase = 0.0f;
    };

    struct PlayResultSnapshot
    {
        char song_id[64] = {0};
        int difficulty = 0;
        int score = 0;
        int health = 0;
        int far = 0;
        int clear_type = 0;
        int highest_health = 0;
        int lowest_health = 0;
        int combo_interval_bonus = 0;
        int hp_interval_bonus = 0;
        int fever_bonus = 0;
        int rank_bonus = 0;
        int maya_gauge = 0;
        int nextstage_bonus = 0;
        int sp_lp_win_bonus = 0;
        double rating = 0.0;
    };

    const void *getLastGameResult();
    void refreshPreferredSongIfActive();
    bool getPlayResultSnapshot(const char *songId, int diff, PlayResultSnapshot &out);
    void computeEffectiveCharStats(
        int character_id, const char *songId, const PlayResultSnapshot *play, CharEffectiveStats &out);

    void updateMainMenuModeButtons(void *scene);
    void refreshFakeOnlineUi();

    bool runDelayedCall(
        void *hostNode, float delaySec, void (*cb)(void *, void *, void *), void *arg0, void *arg1, void *arg2);
    bool runSyncDelayedCall(
        void *hostNode, void (*cb)(void *, void *, void *), void *arg0, void *arg1, void *arg2);
    void runFakeSyncOnScene(void *scene, void *btn, void *btnLabel);

    void installUiHooks();
    void installProfileHooks();
    void installResultHooks();
    void installCourseHooks();
    void resetFakeCourseRuntimeState();
    void resetFakeCourseData();
    void exitCourseModeSpoof();
    void installWorldHooks();
    void resetFakeWorldRuntimeState();
    void resetFakeWorldData();
    void exitWorldModeSpoof();
    bool isInWorldMode();
    const char *getSavedWorldMapId();
    void buildWorldScoreSongJson(const void *ctx, int newPtt, std::string &out);

    namespace anomaly
    {
        void installHooks();
    }
} // namespace fakeonline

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

int potentialCountBeyondScores(void);
int potentialGetX1000(void);
int potentialRefreshX1000(void);
void potentialSetShownPtt(int ptt);
double potentialGetPlayRating(const char *songId, int difficulty, int score, int clearType);
bool potentialGetSongBestScore(const char *songId, int difficulty, SongBestScore &out);
void potentialOnToggled(int on);
void potentialRefreshGate(void);

bool fakeOnlineIsOnlineMode(void);
bool fakeOnlineIsInCourseMode(void);
bool fakeOnlineIsInWorldMode(void);
bool fakeOnlineGetMayaSkillFlag(void);
void fakeOnlineLoadPresets(int out3[3]);
void fakeOnlineSavePresets(const int in3[3]);
int fakeOnlineLoadAvatar(void);
void fakeOnlineSaveAvatar(int charId);
void fakeOnlineOnTopBarInit(void *topBar, const void *title, int a2, int a3, int a4, void *delegate, int a6);
void fakeOnlineRefreshInsightRenderPatch(void);
void fakeOnlineInstallSkillHooks(void);
void fakeOnlineApplyCharSkillStats(
    int64_t obj, int cid, float baseFrag, float baseProg, float baseOverdrive,
    float &outFrag, float &outProg, float &outOverdrive);
void fakeOnlineSetupLoggedOutNetwork(void *root);
void fakeOnlineOnLoggedOutNetworkLoaded(void *root);
void fakeOnlineApplyToUserCell(void *panel, void *root);
