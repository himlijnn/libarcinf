// 伪在线核心状态、偏好持久化、g_fakeUser 构造与公共工具

#include "online/shared.hpp"
#include "../shared.hpp"

#include <chrono>
#include <cstdio>
#include <cstring>
#include <dlfcn.h>

namespace fakeonline
{
    bool g_loaded = false;
    bool g_fakeOnline = false;
    bool g_profileVisibility = false;
    bool g_profileShowPtt = true;
    char g_username[32] = {0};
    char g_banner[128] = {0};

    void *g_mainMenuScene = nullptr;
    void *g_loggedOutSideDialog = nullptr;
    void *g_lastTopBar = nullptr;
    void *g_lastUserRoot = nullptr;
    void *g_lastLoggedOutRoot = nullptr;
    void *g_lastResultScene = nullptr;

    bool g_offlineRegisterFlow = false;
    bool g_skipNextSideDialogAnim = false;
    bool g_inFakeLogout = false;

    alignas(16) uint8_t g_fakeUser[0x200] = {0};
    alignas(16) uint8_t g_fakeAccount[0x40] = {0};
    bool g_fakeUserInited = false;

    int g_presets[3] = {-1, -1, -1};
    bool g_presetsLoaded = false;
    int g_avatarId = -1;
    bool g_avatarLoaded = false;

    void *profileOpNew(size_t size)
    {
        static void *(*fn)(size_t) = nullptr;
        static bool resolved = false;
        if (!resolved)
        {
            resolved = true;
            fn = reinterpret_cast<void *(*)(size_t)>(dlsym(RTLD_DEFAULT, "_Znwm"));
        }
        return fn ? fn(size) : nullptr;
    }

    void clickNoop(void *) {}
    void clickDestroyDealloc(void *self) { gameOperatorDelete(self); }
    void clickCloneInto(const void *src, void *dst) { memcpy(dst, src, sizeof(ClickFuncImpl)); }

    void *clickCloneAlloc(const void *src)
    {
        void *dst = profileOpNew(sizeof(ClickFuncImpl));
        if (dst)
            memcpy(dst, src, sizeof(ClickFuncImpl));
        return dst;
    }

    // Widget::addTouchEventListener 传入 (this, Ref*&&, Widget::TouchEventType&&)
    static void clickInvoke(void *self, void *senderRef, const int *touchType)
    {
        if (!touchType || *touchType != 2) // Widget::TouchEventType::ENDED == 2
            return;
        auto *f = static_cast<ClickFuncImpl *>(self);
        void *sender = senderRef ? *reinterpret_cast<void **>(senderRef) : nullptr;
        if (f->fn)
            f->fn(f->tag, sender);
    }

    void *const kClickVtable[12] = {
        reinterpret_cast<void *>(&clickNoop),
        reinterpret_cast<void *>(&clickNoop),
        reinterpret_cast<void *>(&clickCloneAlloc),
        reinterpret_cast<void *>(&clickCloneInto),
        reinterpret_cast<void *>(&clickNoop),
        reinterpret_cast<void *>(&clickDestroyDealloc),
        reinterpret_cast<void *>(&clickInvoke),
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
    };

    static void dialogCloseInvoke(void *, void **dlgRef)
    {
        if (dlgRef && *dlgRef)
            reinterpret_cast<void (*)(void *)>(g_base + OFF_DialogLayer_close)(*dlgRef);
    }

    void *const kDialogCloseVtable[12] = {
        reinterpret_cast<void *>(&clickNoop),
        reinterpret_cast<void *>(&clickNoop),
        reinterpret_cast<void *>(&clickCloneAlloc),
        reinterpret_cast<void *>(&clickCloneInto),
        reinterpret_cast<void *>(&clickNoop),
        reinterpret_cast<void *>(&clickDestroyDealloc),
        reinterpret_cast<void *>(&dialogCloseInvoke),
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
    };

    void bindClick(void *widget, int tag, void (*fn)(int, void *))
    {
        if (!widget)
            return;
        ClickFunction cb{};
        cb.impl.vtable = kClickVtable;
        cb.impl.tag = tag;
        cb.impl.fn = fn;
        cb.bound = &cb.impl;

        reinterpret_cast<void (*)(void *, ClickFunction *)>(
            g_base + OFF_Widget_addClickEventListener)(widget, &cb);
    }

    void loadPrefs()
    {
        if (g_loaded)
            return;
        g_loaded = true;
        g_fakeOnline = gameGetBool(PREF_KEY_FAKE_ONLINE, 0) != 0;
        g_profileVisibility = gameGetBool(PREF_KEY_PROFILE_VISIBILITY, 0) != 0;
        g_profileShowPtt = gameGetBool(PREF_KEY_PROFILE_SHOW_PTT, 1) != 0;
        gameGetString(PREF_KEY_OFFLINE_USERNAME, "", g_username, sizeof(g_username));
        gameGetString(PREF_KEY_OFFLINE_BANNER, "", g_banner, sizeof(g_banner));
        if (g_fakeOnline && g_username[0] == 0)
        {
            g_fakeOnline = false;
            gameSetBool(PREF_KEY_FAKE_ONLINE, 0);
        }
        skillSyncChar101Username(g_fakeOnline ? g_username : "");
        potentialRefreshGate();
    }

    bool isFakeOnline()
    {
#if enableFakeOnlineHook
        loadPrefs();
        return g_fakeOnline && g_username[0] != 0;
#else
        return false;
#endif
    }

    void loadPresets()
    {
        if (!isFakeOnline())
        {
            g_presets[0] = -1;
            g_presets[1] = -1;
            g_presets[2] = -1;
            g_presetsLoaded = false;
            return;
        }
        if (g_presetsLoaded)
            return;
        char buf[64] = {0};
        gameGetString(PREF_KEY_OFFLINE_PRESETS, "-1,-1,-1", buf, sizeof(buf));
        int p0 = -1, p1 = -1, p2 = -1;
        if (sscanf(buf, "%d,%d,%d", &p0, &p1, &p2) == 3)
        {
            g_presets[0] = p0;
            g_presets[1] = p1;
            g_presets[2] = p2;
        }
        g_presetsLoaded = true;
    }

    void savePresets()
    {
        char buf[64];
        snprintf(buf, sizeof(buf), "%d,%d,%d", g_presets[0], g_presets[1], g_presets[2]);
        gameSetString(PREF_KEY_OFFLINE_PRESETS, buf);
    }

    void loadAvatar()
    {
        if (!isFakeOnline())
        {
            g_avatarId = -1;
            g_avatarLoaded = false;
            return;
        }
        if (g_avatarLoaded)
            return;
        char buf[32] = {0};
        gameGetString(PREF_KEY_OFFLINE_AVATAR, "-1", buf, sizeof(buf));
        int v = -1;
        if (sscanf(buf, "%d", &v) == 1)
            g_avatarId = v;
        g_avatarLoaded = true;
    }

    void saveAvatar()
    {
        char buf[32];
        snprintf(buf, sizeof(buf), "%d", g_avatarId);
        gameSetString(PREF_KEY_OFFLINE_AVATAR, buf);
    }

    void setNodeVisible(void *node, int vis)
    {
        if (node)
            gameVcall<void (*)(void *, int)>(node, OFF_VT_SET_VISIBLE, vis);
    }

    void setNodeEnabled(void *node, int en)
    {
        if (node)
            gameVcall<void (*)(void *, int)>(node, OFF_VT_SET_ENABLED, en);
    }

    void setLabel(void *node, const char *text)
    {
        if (!node)
            return;
        withGameStr(text, [&](void *str)
                    {
            reinterpret_cast<void (*)(void *, void *)>(g_base + OFF_LabelSetString)(node, str);
            return true; });
    }

    void playClickSound()
    {
        void *audioMgr = gameGetAudioManager();
        if (audioMgr)
        {
            reinterpret_cast<void (*)(void *, int, int, int, int)>(
                g_base + OFF_Audio_playEffect)(audioMgr, 0xD, 1, 0, 0);
        }
    }

    void **onlineSubSlot(size_t offset)
    {
        void *gm = gameGetGameManager();
        if (!gm)
            return nullptr;
        auto *sub = *reinterpret_cast<void **>(static_cast<char *>(gm) + 0x80);
        if (!sub)
            return nullptr;
        return reinterpret_cast<void **>(static_cast<char *>(sub) + offset);
    }

    void **onlineUserSlot()
    {
        return onlineSubSlot(0xD0);
    }

    namespace
    {
        struct SavedOnlineState
        {
            uint8_t *loggedInPtr = nullptr;
            uint8_t origLoggedIn = 0;
            uint8_t *offlinePtr = nullptr;
            uint8_t origOffline = 0;
            int32_t *staminaIntervalPtr = nullptr;
            int32_t origStaminaInterval = 0;
            int32_t *maxStaminaPtr = nullptr;
            int32_t origMaxStamina = 0;
            int64_t *nextFragStamTsPtr = nullptr;
            int64_t origNextFragStamTs = 0;
            int64_t *eventEndTsPtr = nullptr;
            int64_t origEventEndTs = -1;
            int32_t *progBoostPtr = nullptr;
            int32_t origProgBoost = 0;
            void **userSlot = nullptr;
            void *origUser = nullptr;
            void **acctSlot = nullptr;
            void *origAcct = nullptr;
            bool valid = false;
        };

        SavedOnlineState g_savedOnlineState;
        int g_onlineSpoofDepth = 0;
        int g_persistentSpoofDepth = 0;

        void saveOnlineState()
        {
            if (g_savedOnlineState.valid)
                return;
            g_savedOnlineState.loggedInPtr = reinterpret_cast<uint8_t *>(onlineSubSlot(0x124));
            if (g_savedOnlineState.loggedInPtr)
                g_savedOnlineState.origLoggedIn = *g_savedOnlineState.loggedInPtr;
            g_savedOnlineState.offlinePtr = reinterpret_cast<uint8_t *>(onlineSubSlot(0x125));
            if (g_savedOnlineState.offlinePtr)
                g_savedOnlineState.origOffline = *g_savedOnlineState.offlinePtr;
            g_savedOnlineState.staminaIntervalPtr = reinterpret_cast<int32_t *>(onlineSubSlot(0x180));
            if (g_savedOnlineState.staminaIntervalPtr)
                g_savedOnlineState.origStaminaInterval = *g_savedOnlineState.staminaIntervalPtr;
            g_savedOnlineState.maxStaminaPtr = reinterpret_cast<int32_t *>(onlineSubSlot(0x184));
            if (g_savedOnlineState.maxStaminaPtr)
                g_savedOnlineState.origMaxStamina = *g_savedOnlineState.maxStaminaPtr;
            g_savedOnlineState.nextFragStamTsPtr = reinterpret_cast<int64_t *>(onlineSubSlot(0x1C8));
            if (g_savedOnlineState.nextFragStamTsPtr)
                g_savedOnlineState.origNextFragStamTs = *g_savedOnlineState.nextFragStamTsPtr;
            g_savedOnlineState.eventEndTsPtr = reinterpret_cast<int64_t *>(onlineSubSlot(0x1C0));
            if (g_savedOnlineState.eventEndTsPtr)
                g_savedOnlineState.origEventEndTs = *g_savedOnlineState.eventEndTsPtr;
            g_savedOnlineState.progBoostPtr = reinterpret_cast<int32_t *>(onlineSubSlot(0x150));
            if (g_savedOnlineState.progBoostPtr)
                g_savedOnlineState.origProgBoost = *g_savedOnlineState.progBoostPtr;
            g_savedOnlineState.userSlot = onlineUserSlot();
            if (g_savedOnlineState.userSlot)
                g_savedOnlineState.origUser = *g_savedOnlineState.userSlot;
            g_savedOnlineState.acctSlot = onlineSubSlot(0xC8);
            if (g_savedOnlineState.acctSlot)
                g_savedOnlineState.origAcct = *g_savedOnlineState.acctSlot;
            g_savedOnlineState.valid = true;
        }

        void applyOnlineSpoof(const OnlineSpoofOptions &opts)
        {
            if (g_savedOnlineState.loggedInPtr)
                *g_savedOnlineState.loggedInPtr = 1;
            if (g_savedOnlineState.offlinePtr)
                *g_savedOnlineState.offlinePtr = 0;
            if (g_savedOnlineState.eventEndTsPtr)
                *g_savedOnlineState.eventEndTsPtr = -1;
            if (opts.withStamina)
            {
                if (g_savedOnlineState.staminaIntervalPtr)
                    *g_savedOnlineState.staminaIntervalPtr = 1800000;
                if (g_savedOnlineState.maxStaminaPtr)
                    *g_savedOnlineState.maxStaminaPtr = FAKE_INITIAL_STAMINA;
                if (g_savedOnlineState.nextFragStamTsPtr)
                    *g_savedOnlineState.nextFragStamTsPtr = getFakeUserNextFragStamTs();
            }
            if (opts.withProgBoost && g_savedOnlineState.progBoostPtr)
                *g_savedOnlineState.progBoostPtr = opts.progBoostActive ? 300 : 0;
            if (opts.withUser)
            {
                if (opts.applyCharStats)
                    skillApplyActiveCharStats();
                if (g_savedOnlineState.userSlot)
                {
                    prepareFakeOnlineUser();
                    syncFakeUserCharacter(g_savedOnlineState.origUser);
                    *g_savedOnlineState.userSlot = g_fakeUser;
                }
                if (g_savedOnlineState.acctSlot && *g_savedOnlineState.acctSlot == nullptr)
                {
                    memset(g_fakeAccount, 0, sizeof(g_fakeAccount));
                    g_fakeAccount[0x10] = g_profileShowPtt ? 0 : 1;
                    *g_savedOnlineState.acctSlot = g_fakeAccount;
                }
            }
        }

        void restoreOnlineState()
        {
            if (!g_savedOnlineState.valid)
                return;
            if (g_savedOnlineState.acctSlot)
                *g_savedOnlineState.acctSlot = g_savedOnlineState.origAcct;
            if (g_savedOnlineState.userSlot)
                *g_savedOnlineState.userSlot = g_savedOnlineState.origUser;
            if (g_savedOnlineState.nextFragStamTsPtr)
                *g_savedOnlineState.nextFragStamTsPtr = g_savedOnlineState.origNextFragStamTs;
            if (g_savedOnlineState.eventEndTsPtr)
                *g_savedOnlineState.eventEndTsPtr = g_savedOnlineState.origEventEndTs;
            if (g_savedOnlineState.progBoostPtr)
                *g_savedOnlineState.progBoostPtr = g_savedOnlineState.origProgBoost;
            if (g_savedOnlineState.maxStaminaPtr)
                *g_savedOnlineState.maxStaminaPtr = g_savedOnlineState.origMaxStamina;
            if (g_savedOnlineState.staminaIntervalPtr)
                *g_savedOnlineState.staminaIntervalPtr = g_savedOnlineState.origStaminaInterval;
            if (g_savedOnlineState.offlinePtr)
                *g_savedOnlineState.offlinePtr = g_savedOnlineState.origOffline;
            if (g_savedOnlineState.loggedInPtr)
                *g_savedOnlineState.loggedInPtr = g_savedOnlineState.origLoggedIn;
            g_savedOnlineState = SavedOnlineState{};
        }
    } // namespace

    ScopedOnlineSpoof::ScopedOnlineSpoof(const OnlineSpoofOptions &opts)
    {
        loadPrefs();
        if (!isFakeOnline())
            return;
        active_ = true;
        if (g_onlineSpoofDepth == 0 && g_persistentSpoofDepth == 0)
            saveOnlineState();
        ++g_onlineSpoofDepth;
        applyOnlineSpoof(opts);
    }

    ScopedOnlineSpoof::~ScopedOnlineSpoof()
    {
        if (!active_)
            return;
        --g_onlineSpoofDepth;
        if (g_onlineSpoofDepth == 0 && g_persistentSpoofDepth == 0)
            restoreOnlineState();
    }

    void enterPersistentOnlineSpoof(const OnlineSpoofOptions &opts)
    {
        loadPrefs();
        if (!isFakeOnline())
            return;
        if (g_onlineSpoofDepth == 0 && g_persistentSpoofDepth == 0)
            saveOnlineState();
        ++g_persistentSpoofDepth;
        applyOnlineSpoof(opts);
    }

    void exitPersistentOnlineSpoof()
    {
        if (g_persistentSpoofDepth <= 0)
            return;
        --g_persistentSpoofDepth;
        if (g_onlineSpoofDepth == 0 && g_persistentSpoofDepth == 0)
            restoreOnlineState();
    }

    static void fakeUserNoop(void *) {}
    static void *const kFakeUserVtable[8] = {
        reinterpret_cast<void *>(&fakeUserNoop),
        reinterpret_cast<void *>(&fakeUserNoop),
        reinterpret_cast<void *>(&fakeUserNoop),
        reinterpret_cast<void *>(&fakeUserNoop),
        reinterpret_cast<void *>(&fakeUserNoop),
        reinterpret_cast<void *>(&fakeUserNoop),
        reinterpret_cast<void *>(&fakeUserNoop),
        reinterpret_cast<void *>(&fakeUserNoop),
    };

    static GameStr g_allBannerStrs[g_all_banner_count];
    static bool g_allBannerStrsInited = false;

    void prepareFakeOnlineUser()
    {
        auto *codeStr = reinterpret_cast<GameStr *>(g_fakeUser + 0x10);
        auto *nameStr = reinterpret_cast<GameStr *>(g_fakeUser + 0x28);
        auto *strC0 = reinterpret_cast<GameStr *>(g_fakeUser + 0xC0);
        auto *strD8 = reinterpret_cast<GameStr *>(g_fakeUser + 0xD8);
        if (!g_allBannerStrsInited)
        {
            for (int i = 0; i < g_all_banner_count; ++i)
                gameStrInit(&g_allBannerStrs[i], g_all_banner_names[i]);
            g_allBannerStrsInited = true;
        }
        if (!g_fakeUserInited)
        {
            memset(g_fakeUser, 0, sizeof(g_fakeUser));
            *reinterpret_cast<void *const **>(g_fakeUser) = kFakeUserVtable;
            *reinterpret_cast<int32_t *>(g_fakeUser + 0x08) = FAKE_USER_ID;
            gameStrInit(codeStr, FAKE_USER_CODE);
            gameStrInit(nameStr, displayUsername());
            *reinterpret_cast<GameStr **>(g_fakeUser + 0x60) = g_allBannerStrs;
            *reinterpret_cast<GameStr **>(g_fakeUser + 0x68) = g_allBannerStrs + g_all_banner_count;
            *reinterpret_cast<GameStr **>(g_fakeUser + 0x70) = g_allBannerStrs + g_all_banner_count;
            gameStrInit(strC0, g_banner);
            gameStrInit(strD8, "");
            loadPresets();
            *reinterpret_cast<int **>(g_fakeUser + 0xF0) = g_presets;
            *reinterpret_cast<int **>(g_fakeUser + 0xF8) = g_presets + 3;
            *reinterpret_cast<int **>(g_fakeUser + 0x100) = g_presets + 3;
            g_fakeUser[0x108] = g_profileVisibility ? 1 : 0;
            g_fakeUser[0x109] = 1;
            g_fakeUserInited = true;
        }
        else
        {
            *reinterpret_cast<int32_t *>(g_fakeUser + 0x08) = FAKE_USER_ID;
            g_fakeUser[0x108] = g_profileVisibility ? 1 : 0;
            g_fakeUser[0x109] = 1;
            loadPresets();
            *reinterpret_cast<int **>(g_fakeUser + 0xF0) = g_presets;
            *reinterpret_cast<int **>(g_fakeUser + 0xF8) = g_presets + 3;
            *reinterpret_cast<int **>(g_fakeUser + 0x100) = g_presets + 3;
            gameStrFree(nameStr);
            gameStrInit(nameStr, displayUsername());
            gameStrFree(strC0);
            gameStrInit(strC0, g_banner);
        }
        *reinterpret_cast<int *>(g_fakeUser + 0x44) = potentialGetX1000();
        *reinterpret_cast<double *>(g_fakeUser + 0x50) = getFakeBeyondBoostGauge();
        *reinterpret_cast<int *>(g_fakeUser + 0x134) = 130;
        syncFakeUserStamina();
        if (void *cm = reinterpret_cast<void *(*)()>(g_base + OFF_CharacterManager_getInstance)())
        {
            void *ch = *reinterpret_cast<void *const *>(static_cast<const char *>(cm) + 0x58);
            if (!ch)
                ch = *reinterpret_cast<void *const *>(static_cast<const char *>(cm) + 0x68);
            if (ch)
            {
                const auto *chBytes = static_cast<const uint8_t *>(ch);
                *reinterpret_cast<int *>(g_fakeUser + 0x40) =
                    *reinterpret_cast<const int *>(chBytes + 0xC);
                g_fakeUser[0xB8] = chBytes[0xC9];
                g_fakeUser[0xB9] = chBytes[0xCA];
            }
        }
    }

    namespace
    {
        constexpr int kMaxStamina = FAKE_INITIAL_STAMINA;
        constexpr int64_t kStaminaRegenMs = 1800000LL; // 30 min per stamina

        int64_t nowEpochMs()
        {
            return std::chrono::duration_cast<std::chrono::milliseconds>(
                       std::chrono::system_clock::now().time_since_epoch())
                .count();
        }

        int64_t loadInt64Pref(const char *key)
        {
            char buf[32] = {0};
            gameGetString(key, "0", buf, sizeof(buf));
            long long val = 0;
            if (sscanf(buf, "%lld", &val) == 1 && val > 0)
                return static_cast<int64_t>(val);
            return 0;
        }

        void saveInt64Pref(const char *key, int64_t val)
        {
            char buf[32];
            snprintf(buf, sizeof(buf), "%lld", static_cast<long long>(val));
            gameSetString(key, buf);
        }

        constexpr const char kPrefStaminaSync[] = "fakeStaminaSync";

        void setFakeUserStamina(int value)
        {
            if (value < 0)
                value = 0;
            int64_t now = nowEpochMs();
            int64_t maxTs = (value >= kMaxStamina)
                                ? 0
                                : (now + static_cast<int64_t>(kMaxStamina - value) * kStaminaRegenMs);
            gameSetInt(PREF_KEY_STAMINA, value);
            gameSetInt(kPrefStaminaSync, value);
            saveInt64Pref(PREF_KEY_STAMINA_TS, maxTs);
        }
    } // namespace

    int64_t getFakeNowEpochMs()
    {
        return nowEpochMs();
    }

    int getFakeUserMemories()
    {
        if (!isFakeOnline())
            return 0;
        int val = gameGetInt(PREF_KEY_MEMORIES, FAKE_INITIAL_MEMORIES);
        if (val < 0)
        {
            val = 0;
            gameSetInt(PREF_KEY_MEMORIES, val);
        }
        else if (val > FAKE_MAX_MEMORIES)
        {
            val = FAKE_MAX_MEMORIES;
            gameSetInt(PREF_KEY_MEMORIES, val);
        }
        return val;
    }

    void addFakeUserMemories(int amount)
    {
        if (amount <= 0)
            return;
        int cur = getFakeUserMemories();
        int64_t sum = static_cast<int64_t>(cur) + static_cast<int64_t>(amount);
        int next = (sum > FAKE_MAX_MEMORIES) ? FAKE_MAX_MEMORIES : static_cast<int>(sum);
        gameSetInt(PREF_KEY_MEMORIES, next);
    }

    void consumeFakeUserMemories(int cost)
    {
        if (cost <= 0)
            return;
        int cur = getFakeUserMemories();
        int next = cur - cost;
        if (next < 0)
            next = 0;
        gameSetInt(PREF_KEY_MEMORIES, next);
    }

    int getFakeCourseBypassTicket()
    {
        if (!isFakeOnline())
            return 0;
        int val = gameGetInt(PREF_KEY_COURSE_BYPASS_TICKET, FAKE_INITIAL_BYPASS_TICKET);
        return val >= 0 ? val : 0;
    }

    void consumeFakeCourseBypassTicket(int cost)
    {
        if (cost <= 0)
            return;
        int cur = getFakeCourseBypassTicket();
        int next = cur - cost;
        if (next < 0)
            next = 0;
        gameSetInt(PREF_KEY_COURSE_BYPASS_TICKET, next);
    }

    int getFakeUserStamina()
    {
        if (!isFakeOnline())
            return 0;
        int64_t maxTs = loadInt64Pref(PREF_KEY_STAMINA_TS);
        int stored = gameGetInt(PREF_KEY_STAMINA, kMaxStamina);
        if (stored < 0)
            stored = 0;
        int lastSync = gameGetInt(kPrefStaminaSync, stored);
        if (stored != lastSync || (maxTs <= 0 && stored < kMaxStamina))
        {
            setFakeUserStamina(stored);
            return stored;
        }
        int64_t now = nowEpochMs();
        if (maxTs <= 0 || maxTs <= now)
        {
            int cur = (stored > kMaxStamina) ? stored : kMaxStamina;
            if (maxTs > 0 || stored != cur || gameGetInt(kPrefStaminaSync, -1) != cur)
            {
                gameSetInt(PREF_KEY_STAMINA, cur);
                gameSetInt(kPrefStaminaSync, cur);
                saveInt64Pref(PREF_KEY_STAMINA_TS, 0);
            }
            return cur;
        }

        int64_t remaining = maxTs - now;
        int missing = static_cast<int>((remaining + kStaminaRegenMs - 1) / kStaminaRegenMs);
        int cur = kMaxStamina - missing;
        if (cur < 0)
            cur = 0;
        if (cur > kMaxStamina)
            cur = kMaxStamina;
        if (cur != stored)
        {
            gameSetInt(PREF_KEY_STAMINA, cur);
            gameSetInt(kPrefStaminaSync, cur);
        }
        return cur;
    }

    int64_t getFakeUserMaxStaminaTs()
    {
        if (!isFakeOnline())
            return 0;
        int64_t maxTs = loadInt64Pref(PREF_KEY_STAMINA_TS);
        int64_t now = nowEpochMs();
        if (maxTs <= now)
            return 0;
        return maxTs;
    }

    void consumeFakeUserStamina(int cost)
    {
        if (cost <= 0)
            return;
        int cur = getFakeUserStamina();
        int next = cur - cost;
        if (next < 0)
            next = 0;
        setFakeUserStamina(next);
        syncFakeUserStamina();
    }

    void addFakeUserStamina(int amount)
    {
        if (amount <= 0)
            return;
        int cur = getFakeUserStamina();
        setFakeUserStamina(cur + amount);
        syncFakeUserStamina();
    }

    void resetFakeUserStamina()
    {
        setFakeUserStamina(kMaxStamina);
    }

    int64_t getFakeUserNextFragStamTs()
    {
        if (!isFakeOnline())
            return 0;
        return loadInt64Pref(PREF_KEY_NEXT_FRAG_STAM_TS);
    }

    void setFakeUserNextFragStamTs(int64_t ts)
    {
        saveInt64Pref(PREF_KEY_NEXT_FRAG_STAM_TS, ts);
    }

    void syncFakeUserStamina()
    {
        *reinterpret_cast<int *>(g_fakeUser + 0x110) = getFakeUserStamina();
        *reinterpret_cast<int64_t *>(g_fakeUser + 0x118) = getFakeUserMaxStaminaTs();
        const int64_t nowMs = getFakeNowEpochMs();
        const int64_t lockedTs = getFakeWorldLockedEndTs();
        if (lockedTs > nowMs)
        {
            *reinterpret_cast<int64_t *>(g_fakeUser + 0x120) = lockedTs - nowMs;
            *reinterpret_cast<int64_t *>(g_fakeUser + 0x128) = lockedTs;
        }
        else
        {
            *reinterpret_cast<int64_t *>(g_fakeUser + 0x120) = -1;
            *reinterpret_cast<int64_t *>(g_fakeUser + 0x128) = -1;
        }
    }

    double getFakeBeyondBoostGauge()
    {
        if (!isFakeOnline())
            return 0.0;
        int x100 = gameGetInt(PREF_KEY_BEYOND_BOOST_GAUGE, 0);
        if (x100 < 0)
            x100 = 0;
        else if (x100 > 20000)
            x100 = 20000;
        return static_cast<double>(x100) / 100.0;
    }

    void addFakeBeyondBoostGauge(double playRating)
    {
        if (potentialGetX1000() < 9000)
            return;
        if (playRating < 0.0)
            playRating = 0.0;
        const double gain = 27.0 + 2.45 * std::sqrt(playRating);
        const double cur = getFakeBeyondBoostGauge();
        double next = cur + gain;
        if (next > 200.0)
            next = 200.0;
        const int nextX100 = static_cast<int>(next * 100.0 + 0.5);
        gameSetInt(PREF_KEY_BEYOND_BOOST_GAUGE, nextX100);
        *reinterpret_cast<double *>(g_fakeUser + 0x50) = static_cast<double>(nextX100) / 100.0;
    }

    int64_t getFakeWorldLockedEndTs()
    {
        if (!isFakeOnline())
            return 0;
        return loadInt64Pref(PREF_KEY_WORLD_LOCKED_END_TS);
    }

    void setFakeWorldLockedEndTs(int64_t ts)
    {
        saveInt64Pref(PREF_KEY_WORLD_LOCKED_END_TS, ts);
        const int64_t nowMs = getFakeNowEpochMs();
        if (ts > nowMs)
        {
            *reinterpret_cast<int64_t *>(g_fakeUser + 0x120) = ts - nowMs;
            *reinterpret_cast<int64_t *>(g_fakeUser + 0x128) = ts;
        }
        else
        {
            *reinterpret_cast<int64_t *>(g_fakeUser + 0x120) = -1;
            *reinterpret_cast<int64_t *>(g_fakeUser + 0x128) = -1;
        }
    }

    bool getFakeMayaSkillFlag()
    {
        if (!isFakeOnline())
            return false;
        return gameGetBool(PREF_KEY_MAYA_SKILL_FLAG, 0) != 0;
    }

    void setFakeMayaSkillFlag(bool on)
    {
        gameSetBool(PREF_KEY_MAYA_SKILL_FLAG, on ? 1 : 0);
    }

    double getFakeKanaeStoredProg()
    {
        if (!isFakeOnline())
            return 0.0;
        const int x100 = gameGetInt(PREF_KEY_KANAE_STORED_PROG, 0);
        return x100 > 0 ? static_cast<double>(x100) / 100.0 : 0.0;
    }

    void setFakeKanaeStoredProg(double prog)
    {
        const int x100 = (prog > 0.0) ? static_cast<int>(prog * 100.0 + 0.5) : 0;
        gameSetInt(PREF_KEY_KANAE_STORED_PROG, x100);
    }

    void syncFakeUserCharacter(void *srcUser, bool preferAvatar)
    {
        prepareFakeOnlineUser();

        auto getCm = reinterpret_cast<void *(*)()>(g_base + OFF_CharacterManager_getInstance);
        if (void *cm = getCm ? getCm() : nullptr)
        {
            void *targetChar = nullptr;
            if (preferAvatar)
            {
                int avatarId = fakeOnlineLoadAvatar();
                if (avatarId >= 0)
                {
                    void **begin = *reinterpret_cast<void ***>(static_cast<char *>(cm) + 0x18);
                    void **end = *reinterpret_cast<void ***>(static_cast<char *>(cm) + 0x20);
                    for (void **it = begin; it && end && it != end; ++it)
                    {
                        if (*it && *reinterpret_cast<const int *>(static_cast<const char *>(*it) + 0xC) == avatarId)
                        {
                            targetChar = *it;
                            break;
                        }
                    }
                }
            }
            if (!targetChar)
                targetChar = *reinterpret_cast<void *const *>(static_cast<const char *>(cm) + 0x58);
            if (!targetChar)
                targetChar = *reinterpret_cast<void *const *>(static_cast<const char *>(cm) + 0x68);
            if (targetChar)
            {
                const auto *chBytes = static_cast<const uint8_t *>(targetChar);
                *reinterpret_cast<int *>(g_fakeUser + 0x40) =
                    *reinterpret_cast<const int *>(chBytes + 0xC);
                g_fakeUser[0xB8] = chBytes[0xC9];
                g_fakeUser[0xB9] = chBytes[0xCA];
                return;
            }
        }

        if (srcUser && srcUser != g_fakeUser)
        {
            *reinterpret_cast<int *>(g_fakeUser + 0x40) =
                *reinterpret_cast<const int *>(static_cast<const char *>(srcUser) + 0x40);
            g_fakeUser[0xB8] = static_cast<const uint8_t *>(srcUser)[0xB8];
            g_fakeUser[0xB9] = static_cast<const uint8_t *>(srcUser)[0xB9];
        }
    }

    void refreshFakeOnlineUi()
    {
        if (g_lastTopBar)
            reinterpret_cast<void (*)(void *)>(g_base + OFF_TopBar_updateUser)(g_lastTopBar);
        if (g_mainMenuScene)
            updateMainMenuModeButtons(g_mainMenuScene);
    }

    struct DelayedCallCtx
    {
        void (*cb)(void *, void *, void *);
        void *arg0;
        void *arg1;
        void *arg2;
    };

    struct DelayedCallImpl
    {
        void *const *vtable;
        DelayedCallCtx *ctx;
        uint64_t pad[2];
    };

    struct DelayedCallFunction
    {
        DelayedCallImpl impl;
        void *bound;
        uint64_t tail;
    };
    static_assert(offsetof(DelayedCallFunction, bound) == 0x20, "std::function::__f_ offset mismatch");

    static void delayedCallNoop(void *) {}
    static void delayedCallDestroyDealloc(void *self) { gameOperatorDelete(self); }
    static void delayedCallCloneInto(const void *src, void *dst) { memcpy(dst, src, sizeof(DelayedCallImpl)); }
    static void *delayedCallCloneAlloc(const void *src)
    {
        void *dst = profileOpNew(sizeof(DelayedCallImpl));
        if (dst)
            memcpy(dst, src, sizeof(DelayedCallImpl));
        return dst;
    }

    static void delayedCallInvoke(void *self)
    {
        auto *f = static_cast<DelayedCallImpl *>(self);
        if (!f || !f->ctx)
            return;
        DelayedCallCtx ctx = *f->ctx;
        gameOperatorDelete(f->ctx);
        f->ctx = nullptr;
        if (ctx.cb)
            ctx.cb(ctx.arg0, ctx.arg1, ctx.arg2);
    }

    bool runDelayedCall(
        void *hostNode, float delaySec, void (*cb)(void *, void *, void *), void *arg0, void *arg1, void *arg2)
    {
        if (!hostNode || !cb)
            return false;
        auto *ctx = static_cast<DelayedCallCtx *>(profileOpNew(sizeof(DelayedCallCtx)));
        if (!ctx)
            return false;
        ctx->cb = cb;
        ctx->arg0 = arg0;
        ctx->arg1 = arg1;
        ctx->arg2 = arg2;

        static void *const kDelayedCallVt[12] = {
            reinterpret_cast<void *>(&delayedCallNoop),
            reinterpret_cast<void *>(&delayedCallNoop),
            reinterpret_cast<void *>(&delayedCallCloneAlloc),
            reinterpret_cast<void *>(&delayedCallCloneInto),
            reinterpret_cast<void *>(&delayedCallNoop),
            reinterpret_cast<void *>(&delayedCallDestroyDealloc),
            reinterpret_cast<void *>(&delayedCallInvoke),
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
        };
        DelayedCallFunction fn{};
        fn.impl.vtable = kDelayedCallVt;
        fn.impl.ctx = ctx;
        fn.bound = &fn.impl;

        void *delay = ccMakeDelayTime(delaySec);
        void *call = reinterpret_cast<void *(*)(const void *)>(g_base + OFF_MakeCallFunc)(&fn);
        void *seq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(delay, call, nullptr);
        if (!seq)
        {
            gameOperatorDelete(ctx);
            return false;
        }
        ccNodeRunAction(hostNode, seq);
        return true;
    }

    bool runSyncDelayedCall(
        void *hostNode, void (*cb)(void *, void *, void *), void *arg0, void *arg1, void *arg2)
    {
        return runDelayedCall(
            hostNode,
            gameRandomTruncNormal(FAKE_SYNC_LOADING_MU, FAKE_SYNC_LOADING_SIGMA, FAKE_SYNC_LOADING_HALF_RANGE),
            cb, arg0, arg1, arg2);
    }

    namespace
    {
        void applySyncDisabledVisual(void *btn, void *btnLabel)
        {
            if (btn)
            {
                setNodeEnabled(btn, 0);
                gameVcall<void (*)(void *, int)>(btn, OFF_VT_SET_OPACITY, 0xBE);
            }
            if (btnLabel)
            {
                uint8_t color[4] = {0x83, 0x83, 0x83, 0xCC};
                reinterpret_cast<void (*)(void *, const uint8_t *, int)>(
                    g_base + OFF_LabelSetColor)(btnLabel, color, 1);
            }
        }

        void fakeSyncFinishCallback(void *loading, void *btn, void *btnLabel)
        {
            if (loading)
                reinterpret_cast<void (*)(void *)>(g_base + OFF_LoadingLayer_close)(loading);
            applySyncDisabledVisual(btn, btnLabel);
        }
    } // namespace

    void runFakeSyncOnScene(void *scene, void *btn, void *btnLabel)
    {
        playClickSound();
        if (btn)
            setNodeEnabled(btn, 0);

        void *loading = nullptr;
        if (scene)
        {
            loading = profileOpNew(0x320);
            if (loading)
            {
                memset(loading, 0, 0x320);
                reinterpret_cast<void (*)(void *)>(g_base + OFF_Layer_ctor)(loading);
                *reinterpret_cast<uintptr_t *>(static_cast<char *>(loading) + 0x2F0) = 0;
                uintptr_t vt = *reinterpret_cast<uintptr_t *>(g_base + OFF_LoadingLayer_vtablePtr);
                auto initFn = *reinterpret_cast<bool (**)(void *)>(vt + 0x4E8);
                *reinterpret_cast<uintptr_t *>(loading) = vt + 0x10;
                if (initFn && initFn(loading))
                {
                    reinterpret_cast<void *(*)(void *)>(g_base + OFF_Ref_autorelease)(loading);
                }
                else
                {
                    gameVcall<void (*)(void *)>(loading, 0x08);
                    loading = nullptr;
                }
            }
        }

        if (loading && scene)
        {
            gameVcall<void (*)(void *, void *, int)>(scene, 0x1F0, loading, 0x7FFFFFFF);
            reinterpret_cast<void (*)(void *)>(g_base + OFF_LoadingLayer_show)(loading);
            if (runSyncDelayedCall(scene, &fakeSyncFinishCallback, loading, btn, btnLabel))
                return;
            reinterpret_cast<void (*)(void *)>(g_base + OFF_LoadingLayer_close)(loading);
        }

        applySyncDisabledVisual(btn, btnLabel);
    }
} // namespace fakeonline

__attribute__((used)) extern "C" int fakeOnlineIsOnlineHelper(void) __asm__("fakeOnlineIsOnlineHelper");
__attribute__((used)) extern "C" int fakeOnlineIsOnlineHelper(void)
{
    return fakeOnlineIsOnlineMode() ? 1 : 0;
}

bool fakeOnlineIsOnlineMode(void)
{
    return fakeonline::isFakeOnline();
}

bool fakeOnlineGetMayaSkillFlag(void)
{
#if enableFakeOnlineHook
    return fakeonline::getFakeMayaSkillFlag();
#else
    return false;
#endif
}

void fakeOnlineLoadPresets(int out3[3])
{
#if enableFakeOnlineHook
    fakeonline::loadPresets();
    out3[0] = fakeonline::g_presets[0];
    out3[1] = fakeonline::g_presets[1];
    out3[2] = fakeonline::g_presets[2];
#else
    out3[0] = -1;
    out3[1] = -1;
    out3[2] = -1;
#endif
}

void fakeOnlineSavePresets(const int in3[3])
{
#if enableFakeOnlineHook
    fakeonline::g_presets[0] = in3[0];
    fakeonline::g_presets[1] = in3[1];
    fakeonline::g_presets[2] = in3[2];
    fakeonline::g_presetsLoaded = true;
    fakeonline::savePresets();
#else
    (void)in3;
#endif
}

int fakeOnlineLoadAvatar(void)
{
#if enableFakeOnlineHook
    fakeonline::loadAvatar();
    return fakeonline::g_avatarId;
#else
    return -1;
#endif
}

void fakeOnlineSaveAvatar(int charId)
{
#if enableFakeOnlineHook
    fakeonline::g_avatarId = charId;
    fakeonline::g_avatarLoaded = true;
    fakeonline::saveAvatar();
#else
    (void)charId;
#endif
}

void installFakeOnlineHook()
{
    fakeonline::installUiHooks();
#if enableFakeOnlineHook
    fakeonline::installProfileHooks();
    fakeonline::installResultHooks();
    fakeonline::installCourseHooks();
    fakeonline::installWorldHooks();
    fakeonline::anomaly::installHooks();
#endif
}
