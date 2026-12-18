// 伪在线核心状态、偏好持久化、g_fakeUser 构造与公共工具

#include "fakeonline/shared.hpp"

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
            gameVcall<void (*)(void *, int)>(node, kVtSetEnabled, en);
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
        auto *got = *reinterpret_cast<void ***>(g_base + OFF_GameManager_ptr);
        if (got && *got)
        {
            void *audioMgr = *reinterpret_cast<void **>(static_cast<char *>(*got) + 0x10);
            if (audioMgr)
            {
                reinterpret_cast<void (*)(void *, int, int, int, int)>(
                    g_base + OFF_Audio_playEffect)(audioMgr, 0xD, 1, 0, 0);
            }
        }
    }

    void **onlineSubSlot(size_t offset)
    {
        auto *got = *reinterpret_cast<void ***>(g_base + OFF_GameManager_ptr);
        if (!got || !*got)
            return nullptr;
        auto *sub = *reinterpret_cast<void **>(static_cast<char *>(*got) + 0x80);
        if (!sub)
            return nullptr;
        return reinterpret_cast<void **>(static_cast<char *>(sub) + offset);
    }

    void **onlineUserSlot()
    {
        return onlineSubSlot(0xD0);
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
            *reinterpret_cast<uint32_t *>(g_fakeUser + 0x08) = FAKE_USER_ID;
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
            *reinterpret_cast<uint32_t *>(g_fakeUser + 0x08) = FAKE_USER_ID;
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
        *reinterpret_cast<double *>(g_fakeUser + 0x50) = static_cast<double>(getFakeCourseBypassTicket());
        syncFakeUserStamina();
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

        void setFakeUserStamina(int value)
        {
            if (value < 0)
                value = 0;
            int64_t now = nowEpochMs();
            int64_t maxTs = (value >= kMaxStamina)
                                ? now
                                : (now + static_cast<int64_t>(kMaxStamina - value) * kStaminaRegenMs);
            gameSetInt(PREF_KEY_STAMINA, value);
            saveInt64Pref(PREF_KEY_STAMINA_TS, maxTs);
        }
    } // namespace

    int64_t getFakeNowEpochMs()
    {
        return nowEpochMs();
    }

    int getFakeUserMemories()
    {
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
        *reinterpret_cast<double *>(g_fakeUser + 0x50) = static_cast<double>(next);
    }

    int getFakeUserStamina()
    {
        int64_t maxTs = loadInt64Pref(PREF_KEY_STAMINA_TS);
        int stored = gameGetInt(PREF_KEY_STAMINA, kMaxStamina);
        if (stored < 0)
            stored = 0;
        int64_t now = nowEpochMs();
        if (maxTs <= 0 || maxTs <= now)
            return (stored > kMaxStamina) ? stored : kMaxStamina;

        int64_t remaining = maxTs - now;
        int missing = static_cast<int>((remaining + kStaminaRegenMs - 1) / kStaminaRegenMs);
        int cur = kMaxStamina - missing;
        if (cur < 0)
            cur = 0;
        if (cur > kMaxStamina)
            cur = kMaxStamina;
        return cur;
    }

    int64_t getFakeUserMaxStaminaTs()
    {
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

    int64_t getFakeUserNextFragStamTs()
    {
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
    }

    void syncFakeUserCharacter(void *srcUser, bool preferAvatar)
    {
        prepareFakeOnlineUser();
        if (srcUser && srcUser != g_fakeUser)
        {
            *reinterpret_cast<int *>(g_fakeUser + 0x40) =
                *reinterpret_cast<const int *>(static_cast<const char *>(srcUser) + 0x40);
            g_fakeUser[0xB8] = static_cast<const uint8_t *>(srcUser)[0xB8];
            g_fakeUser[0xB9] = static_cast<const uint8_t *>(srcUser)[0xB9];
            return;
        }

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
            }
        }
    }

    void refreshFakeOnlineUi()
    {
        if (g_lastUserRoot)
            fakeOnlineApplyToUserCell(nullptr, g_lastUserRoot);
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

    bool runSyncDelayedCall(
        void *hostNode, void (*cb)(void *, void *, void *), void *arg0, void *arg1, void *arg2)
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

        void *delay = reinterpret_cast<void *(*)(float)>(g_base + OFF_MakeDelayTime)(
            gameRandomTruncNormal(FAKE_SYNC_LOADING_MU, FAKE_SYNC_LOADING_SIGMA, FAKE_SYNC_LOADING_HALF_RANGE));
        void *call = reinterpret_cast<void *(*)(const void *)>(g_base + OFF_MakeCallFunc)(&fn);
        void *seq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(delay, call, nullptr);
        if (!seq)
        {
            gameOperatorDelete(ctx);
            return false;
        }
        gameVcall<void (*)(void *, void *)>(hostNode, OFF_VT_RUN_ACTION, seq);
        return true;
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
    fakeonline::anomaly::installHooks();
#endif
}
