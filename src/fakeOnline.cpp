// 伪在线功能模块（LoggedOutNetwork / RegisterEnterName / LoggedInNetwork / BannerSelectLayer / Presets / TopBar）

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <dlfcn.h>

#include "game.hpp"
#include "hook.hpp"
#include "offset.hpp"
#include "trampoline.hpp"

namespace
{
    static constexpr char PREF_KEY_FAKE_ONLINE[] = "fakeOnline";
    static constexpr char PREF_KEY_OFFLINE_USERNAME[] = "fakeUsername";
    static constexpr char PREF_KEY_OFFLINE_BANNER[] = "fakeBanner";
    static constexpr char PREF_KEY_OFFLINE_PRESETS[] = "fakeCharPresets";
    static constexpr char PREF_KEY_OFFLINE_AVATAR[] = "fakeAvatarChar";
    static constexpr char PREF_KEY_PROFILE_VISIBILITY[] = "fakeProfileVisibility";
    static constexpr char PREF_KEY_PROFILE_SHOW_PTT[] = "fakeProfilePotential";
    constexpr size_t kVtSetEnabled = 1368; // 0x558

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

    alignas(16) uint8_t g_fakeUser[0x200] = {0};
    alignas(16) uint8_t g_fakeAccount[0x40] = {0};
    bool g_fakeUserInited = false;

    Trampoline g_showNetworkMenu;
    Trampoline g_loggedOutNetworkInit;
    Trampoline g_loggedInNetworkInit;
    Trampoline g_loggedInNetworkLogout;
    Trampoline g_loggedInNetworkCloudSyncCb;
    Trampoline g_loggedInNetworkExtendFriendCb;
    Trampoline g_profileCardInit;
    Trampoline g_profileCardSetupUser;
    Trampoline g_profileCardOpenBannerSelect;
    Trampoline g_profileCardOnBannerSelected;
    Trampoline g_userCellInit;
    Trampoline g_userCellSetUser;
    Trampoline g_topBarUpdateUser;
    Trampoline g_topBarUpdateCurrencies;
    Trampoline g_registerSubmitOffline;
    Trampoline g_registerEnterNameBack;
    Trampoline g_sideDialogOpen;
    Trampoline g_mainMenuInit;
    Trampoline g_resultSceneInit;
    Trampoline g_topBarHasPresets;
    Trampoline g_topBarOpenPresetsDrawer;
    Trampoline g_topBarOnPresetSlotClick;
    Trampoline g_topBarSelectPresetChar;
    Trampoline g_onlineManagerLogout;
    Trampoline g_onlineManagerFetchScores;
    Trampoline g_rankingLayerSetSong;
    Trampoline g_rankingLayerOnTabClicked;
    Trampoline g_accountMgmtDelete;
    Trampoline g_aboutDownloads;
    Trampoline g_topBarMemoriesClick;
    Trampoline g_songSelectInit;
    Trampoline g_songSelectDisableMpBtn;
    Trampoline g_songSelectSceneSetup;
    Trampoline g_profileSaveOptions;
    bool g_inFakeLogout = false;

    __attribute__((used)) static uintptr_t g_aboutDownloads_cave __asm__("g_aboutDownloads_cave") = 0;

    __attribute__((used)) extern "C" int fakeOnlineIsOnlineHelper(void) __asm__("fakeOnlineIsOnlineHelper");
    __attribute__((used)) extern "C" int fakeOnlineIsOnlineHelper(void)
    {
        return fakeOnlineIsOnlineMode() ? 1 : 0;
    }

    __attribute__((naked)) static void onAboutContentsDownloadsEnable(void)
    {
        asm volatile(
            "stp x0, x30, [sp, #-0x10]!\n"
            "bl  fakeOnlineIsOnlineHelper\n"
            "mov w9, w0\n"
            "ldp x0, x30, [sp], #0x10\n"
            "orr w0, w0, w9\n"
            "adrp x16, g_aboutDownloads_cave\n"
            "ldr  x16, [x16, :lo12:g_aboutDownloads_cave]\n"
            "br   x16\n");
    }

    int g_presets[3] = {-1, -1, -1};
    bool g_presetsLoaded = false;

    static void loadPresets()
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

    static void savePresets()
    {
        char buf[64];
        snprintf(buf, sizeof(buf), "%d,%d,%d", g_presets[0], g_presets[1], g_presets[2]);
        gameSetString(PREF_KEY_OFFLINE_PRESETS, buf);
    }

    int g_avatarId = -1;
    bool g_avatarLoaded = false;

    static void loadAvatar()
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

    static void saveAvatar()
    {
        char buf[32];
        snprintf(buf, sizeof(buf), "%d", g_avatarId);
        gameSetString(PREF_KEY_OFFLINE_AVATAR, buf);
    }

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

    static void *profileOpNew(size_t size)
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

    static void clickNoop(void *) {}
    static void clickDestroyDealloc(void *self) { gameOperatorDelete(self); }
    static void clickCloneInto(const void *src, void *dst) { memcpy(dst, src, sizeof(ClickFuncImpl)); }

    static void *clickCloneAlloc(const void *src)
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

    static void *const kClickVtable[12] = {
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

    static void bindClick(void *widget, int tag, void (*fn)(int, void *))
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

    static void loadPrefs()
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

    static bool isFakeOnline()
    {
        loadPrefs();
        return g_fakeOnline && g_username[0] != 0;
    }

    static void setNodeVisible(void *node, int vis)
    {
        if (node)
            gameVcall<void (*)(void *, int)>(node, OFF_VT_SET_VISIBLE, vis);
    }

    static void setNodeEnabled(void *node, int en)
    {
        if (node)
            gameVcall<void (*)(void *, int)>(node, kVtSetEnabled, en);
    }

    static void setLabel(void *node, const char *text)
    {
        if (!node)
            return;
        withGameStr(text, [&](void *str)
                    {
        reinterpret_cast<void (*)(void *, void *)>(g_base + OFF_LabelSetString)(node, str);
        return true; });
    }

    static void updateMainMenuModeButtons(void *scene);

    static void refreshFakeOnlineUi()
    {
        if (g_lastUserRoot)
            fakeOnlineApplyToUserCell(nullptr, g_lastUserRoot);
        if (g_lastTopBar)
            reinterpret_cast<void (*)(void *)>(g_base + OFF_TopBar_updateUser)(g_lastTopBar);
        if (g_mainMenuScene)
            updateMainMenuModeButtons(g_mainMenuScene);
    }

    static void updateMainMenuModeButtons(void *scene)
    {
        if (!scene)
            return;
        void *menuRoot = *reinterpret_cast<void *const *>(static_cast<const char *>(scene) + 0x328);
        if (!menuRoot)
            return;

        const bool online = isFakeOnline();
        if (void *worldBtn = childByName(menuRoot, "worldButton"))
        {
            setNodeEnabled(worldBtn, 1);
            ScopedGameStr normal(online ? "layouts/1080/mainmenu/world.png"
                                        : "layouts/1080/mainmenu/world_offline.png");
            ScopedGameStr pressed(online ? "layouts/1080/mainmenu/world_pressed.png"
                                         : "layouts/1080/mainmenu/world_offline_pressed.png");
            ScopedGameStr disabled("layouts/1080/mainmenu/world_offline.png");
            reinterpret_cast<void (*)(void *, void *, void *, void *, int)>(
                g_base + OFF_Button_loadTextures)(
                worldBtn, normal.get(), pressed.get(), disabled.get(), 0);
            if (void *worldText = childByName(worldBtn, "world_text"))
            {
                ScopedGameStr tex(online ? "layouts/1080/mainmenu/world_text.png"
                                         : "layouts/1080/mainmenu/world_text_offline.png");
                reinterpret_cast<void (*)(void *, void *, int)>(
                    g_base + OFF_ImageView_loadTexture)(worldText, tex.get(), 0);
            }
        }

        if (void *courseBtn = childByName(menuRoot, "course_button"))
        {
            setNodeEnabled(courseBtn, 1);
            ScopedGameStr normal(online ? "layouts/1080/mainmenu/main_course.png"
                                        : "layouts/1080/mainmenu/main_course_disabled.png");
            ScopedGameStr pressed(online ? "layouts/1080/mainmenu/main_course_pressed.png"
                                         : "layouts/1080/mainmenu/main_course_disabled_pressed.png");
            ScopedGameStr disabled("layouts/1080/mainmenu/main_course_disabled.png");
            reinterpret_cast<void (*)(void *, void *, void *, void *, int)>(
                g_base + OFF_Button_loadTextures)(
                courseBtn, normal.get(), pressed.get(), disabled.get(), 0);
        }

        if (void *staminaNode = childByName(menuRoot, "stamina_node"))
        {
            setNodeVisible(staminaNode, online ? 1 : 0);
            if (online)
            {
                if (void *staminaCount = childByName(staminaNode, "staminaCount"))
                    setLabel(staminaCount, FAKE_STAMINA_STR);
                if (void *staminaPip = childByName(staminaNode, "staminaPip"))
                    gameVcall<void (*)(void *, int)>(staminaPip, OFF_VT_SET_OPACITY, 0xFF);
                if (void *staminaBg = childByName(staminaNode, "staminaBg"))
                    gameVcall<void (*)(void *, int)>(staminaBg, OFF_VT_SET_OPACITY, 0x7F);
            }
        }
    }

    // --- 跳转游戏原生 RegisterEnterName（仅输入用户名）---

    static void onOpenRegisterEnterName(int, void *)
    {
        void *sideDialog = g_loggedOutSideDialog;
        g_loggedOutSideDialog = nullptr;
        if (sideDialog)
        {
            reinterpret_cast<void (*)(void *, int)>(g_base + OFF_SideDialogLayer_close)(
                sideDialog, 0);
        }
        if (!g_mainMenuScene)
            return;

        g_offlineRegisterFlow = true;
        ScopedGameStr s1(""), s2(""), s3("");
        reinterpret_cast<void (*)(void *, void *, void *, void *, int)>(
            g_base + OFF_MainMenuScene_showUserRegisterEnterName)(
            g_mainMenuScene, s1.get(), s2.get(), s3.get(), 0);
    }

    static void onRegisterSubmitOffline(void *state)
    {
        if (!g_offlineRegisterFlow || !state)
        {
            reinterpret_cast<void (*)(void *)>(g_registerSubmitOffline.cave)(state);
            return;
        }

        g_offlineRegisterFlow = false;
        const auto *gs = reinterpret_cast<const GameStr *>(
            static_cast<const char *>(state) + 0x80);
        const char *raw = gs ? gameStrText(gs) : "";
        if (raw && raw[0] != 0)
        {
            snprintf(g_username, sizeof(g_username), "%s", raw);
            g_fakeOnline = true;
            g_loaded = true;
            gameSetString(PREF_KEY_OFFLINE_USERNAME, g_username);
            gameSetBool(PREF_KEY_FAKE_ONLINE, 1);
            skillSyncChar101Username(g_username);
            skillApplyActiveCharStats();
            refreshFakeOnlineUi();
        }

        void *sideDialog = *reinterpret_cast<void *const *>(
            static_cast<const char *>(state) + 0x20);
        if (sideDialog)
        {
            reinterpret_cast<void (*)(void *, int)>(g_base + OFF_SideDialogLayer_close)(
                sideDialog, 1);
        }
    }

    static void onRegisterEnterNameBack(void *fnObj, void *senderRef, const int *touchType)
    {
        if (g_offlineRegisterFlow && fnObj && touchType && *touchType == 2)
        {
            g_offlineRegisterFlow = false;
            void *scene = *reinterpret_cast<void *const *>(static_cast<const char *>(fnObj) + 0x8);
            void *sideDialog = *reinterpret_cast<void *const *>(static_cast<const char *>(fnObj) + 0x10);
            if (sideDialog)
            {
                reinterpret_cast<void (*)(void *, int)>(g_base + OFF_SideDialogLayer_close)(
                    sideDialog, 0);
            }
            if (scene)
            {
                g_skipNextSideDialogAnim = true;
                reinterpret_cast<void (*)(void *)>(g_base + OFF_MainMenuScene_showNetworkMenu)(scene);
            }
            return;
        }
        reinterpret_cast<void (*)(void *, void *, const int *)>(
            g_registerEnterNameBack.cave)(fnObj, senderRef, touchType);
    }

    static void onSideDialogOpen(void *sideDialog, int animate)
    {
        if (g_skipNextSideDialogAnim)
        {
            g_skipNextSideDialogAnim = false;
            animate = 0;
        }
        reinterpret_cast<void (*)(void *, int)>(g_sideDialogOpen.cave)(sideDialog, animate);
    }

    static void **onlineSubSlot(size_t offset)
    {
        auto *got = *reinterpret_cast<void ***>(g_base + OFF_GameManager_ptr);
        if (!got || !*got)
            return nullptr;
        auto *sub = *reinterpret_cast<void **>(static_cast<char *>(*got) + 0x80);
        if (!sub)
            return nullptr;
        return reinterpret_cast<void **>(static_cast<char *>(sub) + offset);
    }

    static void **onlineUserSlot()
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

    static void prepareFakeOnlineUser()
    {
        auto *codeStr = reinterpret_cast<GameStr *>(g_fakeUser + 0x10);
        auto *nameStr = reinterpret_cast<GameStr *>(g_fakeUser + 0x28);
        auto *strC0 = reinterpret_cast<GameStr *>(g_fakeUser + 0xC0);
        auto *strD8 = reinterpret_cast<GameStr *>(g_fakeUser + 0xD8);
        if (!g_allBannerStrsInited)
        {
            for (int i = 0; i < g_all_banner_count; ++i)
            {
                gameStrInit(&g_allBannerStrs[i], g_all_banner_names[i]);
            }
            g_allBannerStrsInited = true;
        }
        if (!g_fakeUserInited)
        {
            memset(g_fakeUser, 0, sizeof(g_fakeUser));
            *reinterpret_cast<void *const **>(g_fakeUser) = kFakeUserVtable;
            *reinterpret_cast<uint32_t *>(g_fakeUser + 0x08) = FAKE_USER_ID;
            gameStrInit(codeStr, FAKE_USER_CODE);
            gameStrInit(nameStr, g_username);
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
            gameStrInit(nameStr, g_username);
            gameStrFree(strC0);
            gameStrInit(strC0, g_banner);
        }
        *reinterpret_cast<int *>(g_fakeUser + 0x44) = potentialGetX1000();
    }

    static void syncFakeUserCharacter(void *srcUser)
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

    static void *onLoggedInNetworkInit(void *self, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6, void *a7)
    {
        loadPrefs();
        void **userSlot = onlineUserSlot();
        void *origUser = userSlot ? *userSlot : nullptr;
        bool swapped = false;
        if (userSlot && isFakeOnline())
        {
            prepareFakeOnlineUser();
            *userSlot = g_fakeUser;
            swapped = true;
        }

        typedef void *(*PFN_Init)(void *, void *, void *, void *, void *, void *, void *, void *);
        void *ret = reinterpret_cast<PFN_Init>(g_loggedInNetworkInit.cave)(
            self, a1, a2, a3, a4, a5, a6, a7);

        if (swapped)
            *userSlot = origUser;

        if (ret && self)
        {
            void *root = *reinterpret_cast<void **>(static_cast<char *>(self) + 0x2a8);
            if (root && isFakeOnline())
            {
                if (void *nameNode = childByName(root, "username"))
                {
                    setLabel(nameNode, g_username);
                    setNodeVisible(nameNode, 1);
                }
            }
        }
        return ret;
    }

    static void onLoggedInNetworkLogout(void *fnObj, void *senderRef, const int *touchType)
    {
        loadPrefs();
        bool isClick = (touchType && *touchType == 2);
        void **userSlot = onlineUserSlot();
        void **acctSlot = onlineSubSlot(0xC8);
        void *origUser = userSlot ? *userSlot : nullptr;
        void *origAcct = acctSlot ? *acctSlot : nullptr;
        bool swappedUser = false;
        bool swappedAcct = false;
        bool patchedEmail = false;
        GameStr savedEmail{};
        GameStr *emailSlot = nullptr;

        if (isClick && isFakeOnline())
        {
            if (userSlot)
            {
                syncFakeUserCharacter(origUser);
                *userSlot = g_fakeUser;
                swappedUser = true;
            }
            if (acctSlot && *acctSlot == nullptr)
            {
                *acctSlot = g_fakeAccount;
                swappedAcct = true;
            }
            auto *got = *reinterpret_cast<void ***>(g_base + OFF_GameManager_ptr);
            void *acctMgr = (got && *got) ? *reinterpret_cast<void **>(static_cast<char *>(*got) + 0x70) : nullptr;
            if (acctMgr)
            {
                emailSlot = reinterpret_cast<GameStr *>(static_cast<char *>(acctMgr) + 0x78);
                const char *curEmail = gameStrText(emailSlot);
                if (!curEmail || curEmail[0] == 0)
                {
                    savedEmail = *emailSlot;
                    gameStrInit(emailSlot, FAKE_OFFLINE_EMAIL);
                    patchedEmail = true;
                }
            }
            g_fakeOnline = false;
            g_loaded = true;
            gameSetBool(PREF_KEY_FAKE_ONLINE, 0);
            skillSyncChar101Username("");
            skillApplyActiveCharStats();
            g_inFakeLogout = true;
        }

        reinterpret_cast<void (*)(void *, void *, const int *)>(
            g_loggedInNetworkLogout.cave)(fnObj, senderRef, touchType);
        g_inFakeLogout = false;

        if (patchedEmail && emailSlot)
        {
            gameStrFree(emailSlot);
            *emailSlot = savedEmail;
        }
        if (swappedAcct)
            *acctSlot = origAcct;
        if (swappedUser)
            *userSlot = origUser;

        if (isClick && g_lastTopBar)
            reinterpret_cast<void (*)(void *)>(g_base + OFF_TopBar_updateUser)(g_lastTopBar);
        if (isClick && g_mainMenuScene)
            updateMainMenuModeButtons(g_mainMenuScene);
    }

    static void onAccountMgmtDelete(void *fnObj, void *senderRef, const int *touchType)
    {
        if (!fnObj)
            return;
        bool isClick = (touchType && *touchType == 2);
        void *net = *reinterpret_cast<void **>(static_cast<char *>(fnObj) + 0x08);
        void *dlg = *reinterpret_cast<void **>(static_cast<char *>(fnObj) + 0x10);
        void *logoutFnObj[5] = {nullptr, net, senderRef, senderRef, dlg};
        onLoggedInNetworkLogout(logoutFnObj, senderRef, touchType);
        if (isClick)
        {
            g_username[0] = 0;
            g_banner[0] = 0;
            g_presets[0] = -1;
            g_presets[1] = -1;
            g_presets[2] = -1;
            g_presetsLoaded = true;
            g_avatarId = -1;
            g_avatarLoaded = true;
            g_fakeOnline = false;
            g_profileVisibility = false;
            g_profileShowPtt = true;
            g_loaded = true;
            gameSetBool(PREF_KEY_FAKE_ONLINE, 0);
            gameSetString(PREF_KEY_OFFLINE_USERNAME, "");
            gameSetString(PREF_KEY_OFFLINE_BANNER, "");
            gameSetString(PREF_KEY_OFFLINE_PRESETS, "");
            gameSetString(PREF_KEY_OFFLINE_AVATAR, "");
            gameSetBool(PREF_KEY_PROFILE_VISIBILITY, 0);
            gameSetBool(PREF_KEY_PROFILE_SHOW_PTT, 1);
            skillSyncChar101Username("");
        }
    }

    static void onProfileSaveOptions(void *self)
    {
        reinterpret_cast<void (*)(void *)>(g_profileSaveOptions.cave)(self);
        if (self && isFakeOnline())
        {
            g_profileVisibility = *reinterpret_cast<const uint8_t *>(static_cast<const char *>(self) + 0x410) != 0;
            g_profileShowPtt = *reinterpret_cast<const uint8_t *>(static_cast<const char *>(self) + 0x411) != 0;
            gameSetBool(PREF_KEY_PROFILE_VISIBILITY, g_profileVisibility ? 1 : 0);
            gameSetBool(PREF_KEY_PROFILE_SHOW_PTT, g_profileShowPtt ? 1 : 0);
            g_fakeUser[0x108] = g_profileVisibility ? 1 : 0;
            g_fakeAccount[0x10] = g_profileShowPtt ? 0 : 1;
        }
    }

    static bool onProfileCardInit(void *self, void *user, int isSelf, void *cb)
    {
        loadPrefs();
        void **userSlot = onlineUserSlot();
        void **acctSlot = onlineSubSlot(0xC8);
        void *origUser = userSlot ? *userSlot : nullptr;
        void *origAcct = acctSlot ? *acctSlot : nullptr;
        bool swappedUser = false;
        bool swappedAcct = false;
        if (isSelf && isFakeOnline())
        {
            if (userSlot)
            {
                syncFakeUserCharacter(user ? user : origUser);
                *userSlot = g_fakeUser;
                swappedUser = true;
            }
            if (acctSlot && *acctSlot == nullptr)
            {
                memset(g_fakeAccount, 0, sizeof(g_fakeAccount));
                g_fakeAccount[0x10] = g_profileShowPtt ? 0 : 1;
                *acctSlot = g_fakeAccount;
                swappedAcct = true;
            }
        }

        typedef bool (*PFN_Init)(void *, void *, int, void *);
        bool ok = reinterpret_cast<PFN_Init>(g_profileCardInit.cave)(self, user, isSelf, cb);

        if (swappedUser)
            *userSlot = origUser;
        if (swappedAcct)
            *acctSlot = origAcct;

        if (ok && self)
        {
            void *root = *reinterpret_cast<void **>(static_cast<char *>(self) + 0x308);
            if (root)
            {
                if (isFakeOnline())
                {
                    if (void *nameNode = childByName(root, "username"))
                    {
                        setLabel(nameNode, g_username);
                        setNodeVisible(nameNode, 1);
                    }
                }
            }
        }
        return ok;
    }

    static void onProfileCardSetupUser(void *self, void *user)
    {
        loadPrefs();
        void **userSlot = onlineUserSlot();
        void *origUser = userSlot ? *userSlot : nullptr;
        bool swappedUser = false;
        if (isFakeOnline())
        {
            syncFakeUserCharacter(user ? user : origUser);
            user = g_fakeUser;
            if (userSlot)
            {
                *userSlot = g_fakeUser;
                swappedUser = true;
            }
        }
        if (!user)
            return;
        reinterpret_cast<void (*)(void *, void *)>(g_profileCardSetupUser.cave)(self, user);
        if (swappedUser)
            *userSlot = origUser;
    }

    static void onProfileCardOpenBannerSelect(void *fnObj, void *senderRef, const int *touchType)
    {
        loadPrefs();
        void **userSlot = onlineUserSlot();
        void *origUser = userSlot ? *userSlot : nullptr;
        bool swapped = false;
        if (userSlot && isFakeOnline())
        {
            prepareFakeOnlineUser();
            *userSlot = g_fakeUser;
            swapped = true;
        }
        reinterpret_cast<void (*)(void *, void *, const int *)>(
            g_profileCardOpenBannerSelect.cave)(fnObj, senderRef, touchType);
        if (swapped)
            *userSlot = origUser;
    }

    static void onProfileCardBannerSelected(void *self, const GameStr *bannerId)
    {
        loadPrefs();
        void **userSlot = onlineUserSlot();
        void *origUser = userSlot ? *userSlot : nullptr;
        if (isFakeOnline() && self)
        {
            const char *id = bannerId ? gameStrText(bannerId) : "";
            snprintf(g_banner, sizeof(g_banner), "%s", id ? id : "");
            g_loaded = true;
            gameSetString(PREF_KEY_OFFLINE_BANNER, g_banner);

            prepareFakeOnlineUser();
            auto *origBanner = reinterpret_cast<GameStr *>(static_cast<char *>(self) + 0x378);
            gameStrFree(origBanner);
            gameStrInit(origBanner, g_banner);
            auto *cardBanner = reinterpret_cast<GameStr *>(static_cast<char *>(self) + 0x3C8);
            gameStrFree(cardBanner);
            gameStrInit(cardBanner, g_banner);

            bool swapped = false;
            if (userSlot)
            {
                *userSlot = g_fakeUser;
                swapped = true;
            }
            reinterpret_cast<void (*)(void *)>(g_base + OFF_ProfileCardLayer_updateBanner)(self);
            if (swapped)
                *userSlot = origUser;

            refreshFakeOnlineUi();
            return;
        }

        bool swapped = false;
        if (userSlot && origUser == nullptr)
        {
            prepareFakeOnlineUser();
            *userSlot = g_fakeUser;
            swapped = true;
        }
        reinterpret_cast<void (*)(void *, const GameStr *)>(
            g_profileCardOnBannerSelected.cave)(self, bannerId);
        if (swapped)
            *userSlot = origUser;
    }

    static bool onUserCellInit(void *self, void *user, int kind, void *a3, void *a4, void *a5, void *a6, void *a7, uint64_t s0, uint64_t s1)
    {
        loadPrefs();
        const bool isTopBarCell = (kind == 2 || kind == 3);
        if (isFakeOnline() && isTopBarCell)
        {
            if (kind == 3)
                kind = 2; // 走在线分支以应用位置、颜色与描边
            syncFakeUserCharacter(user);
            user = g_fakeUser;
        }
        typedef bool (*PFN_Init)(void *, void *, int, void *, void *, void *, void *, void *, uint64_t, uint64_t);
        bool ok = reinterpret_cast<PFN_Init>(g_userCellInit.cave)(
            self, user, kind, a3, a4, a5, a6, a7, s0, s1);
        if (ok && self && isTopBarCell && isFakeOnline())
        {
            void *root = *reinterpret_cast<void **>(static_cast<char *>(self) + 0x4A8);
            if (root)
                fakeOnlineApplyToUserCell(self, root);
        }
        return ok;
    }

    static void onUserCellSetUser(void *self, void *user, int a2, int a3, int a4)
    {
        loadPrefs();
        bool isTopBarCell = false;
        if (isFakeOnline() && self)
        {
            int kind = *reinterpret_cast<int *>(static_cast<char *>(self) + 0x4A0);
            isTopBarCell = (kind == 2 || kind == 3);
            if (isTopBarCell)
            {
                if (kind == 3)
                    *reinterpret_cast<int *>(static_cast<char *>(self) + 0x4A0) = 2;
                syncFakeUserCharacter(user);
                user = g_fakeUser;
            }
        }
        reinterpret_cast<void (*)(void *, void *, int, int, int)>(g_userCellSetUser.cave)(
            self, user, a2, a3, a4);
        if (self && isTopBarCell && isFakeOnline())
        {
            void *root = *reinterpret_cast<void **>(static_cast<char *>(self) + 0x4A8);
            if (root)
                fakeOnlineApplyToUserCell(self, root);
        }
    }

    static void onTopBarUpdateUser(void *topBar)
    {
        g_lastTopBar = topBar;
        reinterpret_cast<void (*)(void *)>(g_topBarUpdateUser.cave)(topBar);
        loadPrefs();
        if (topBar)
        {
            void *root = *reinterpret_cast<void **>(static_cast<char *>(topBar) + 0x2B8);
            if (root)
            {
                if (isFakeOnline())
                {
                    setNodeVisible(childByName(root, "statusBg"), 0);
                    setNodeVisible(childByName(root, "statusLabel"), 0);
                    if (void *memLabel = childByName(root, "memoriesCountLabel"))
                        setLabel(memLabel, FAKE_MEMORIES_STR);
                }
                else
                {
                    if (void *memLabel = childByName(root, "memoriesCountLabel"))
                        setLabel(memLabel, "-");
                }
            }
        }
    }

    static void onTopBarUpdateCurrencies(void *topBar)
    {
        g_lastTopBar = topBar;
        reinterpret_cast<void (*)(void *)>(g_topBarUpdateCurrencies.cave)(topBar);
        loadPrefs();
        if (topBar)
        {
            void *root = *reinterpret_cast<void **>(static_cast<char *>(topBar) + 0x2B8);
            if (root)
            {
                if (void *memLabel = childByName(root, "memoriesCountLabel"))
                    setLabel(memLabel, isFakeOnline() ? FAKE_MEMORIES_STR : "-");
            }
        }
    }

    static void onMainMenuInit(void *self)
    {
        g_mainMenuScene = self;
        loadPrefs();
        reinterpret_cast<void (*)(void *)>(g_mainMenuInit.cave)(self);
        updateMainMenuModeButtons(self);
    }

    static void onMainMenuShowNetworkMenu(void *self)
    {
        g_mainMenuScene = self;
        loadPrefs();
        if (self && isFakeOnline())
        {
            reinterpret_cast<void (*)(void *, void *, void *)>(
                g_base + OFF_MainMenuScene_showLoggedInNetworkMenu)(
                self,
                static_cast<char *>(self) + 0x2f0,
                static_cast<char *>(self) + 0x3e0);
            return;
        }

        reinterpret_cast<void (*)(void *)>(g_showNetworkMenu.cave)(self);
    }

    static void dialogCloseInvoke(void *, void **dlgRef)
    {
        if (dlgRef && *dlgRef)
            reinterpret_cast<void (*)(void *)>(g_base + OFF_DialogLayer_close)(*dlgRef);
    }

    static void *const kDialogCloseVtable[12] = {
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

    static void playClickSound()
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

    static void onTopBarMemoriesClick(void *fnObj, void *senderRef, const int *touchType)
    {
        if (isFakeOnline() && fnObj && touchType && *touchType == 2)
        {
            if (reinterpret_cast<int (*)()>(g_base + OFF_IsAnyDialogOpen)())
                return;

            playClickSound();

            void *topBar = *reinterpret_cast<void *const *>(static_cast<const char *>(fnObj) + 0x08);
            if (topBar)
            {
                void *delegate = *reinterpret_cast<void *const *>(static_cast<const char *>(topBar) + 0x2C0);
                if (delegate)
                    gameVcall<void (*)(void *)>(delegate, 0x10);
            }

            LocalizedGameStr title = gameLocalize("Memories");
            LocalizedGameStr msg = gameLocalize("Memories are obtainable through the Arcaea website.");
            LocalizedGameStr ok = gameLocalize("OK");
            ScopedGameStr cancel("");
            ClickFunction emptyFn1{};
            emptyFn1.impl.vtable = kDialogCloseVtable;
            emptyFn1.impl.tag = 0;
            emptyFn1.impl.fn = nullptr;
            emptyFn1.bound = &emptyFn1.impl;
            ClickFunction emptyFn2 = emptyFn1;

            void *dlg = reinterpret_cast<void *(*)(void *, void *, void *, void *, void *, void *)>(
                g_base + OFF_DialogLayer_create)(
                &title.gs, &msg.gs, &ok.gs, cancel.get(), &emptyFn1, &emptyFn2);
            if (dlg)
            {
                *reinterpret_cast<uint8_t *>(static_cast<char *>(dlg) + 0x340) = 1;
                void *director = reinterpret_cast<void *(*)()>(g_base + OFF_Director_getInstance)();
                void *runningScene = director ? *reinterpret_cast<void **>(static_cast<char *>(director) + 0x140) : nullptr;
                if (runningScene)
                {
                    gameVcall<void (*)(void *, void *, int)>(runningScene, 0x1F0, dlg, 0x7FFFFFFF);
                    gameVcall<void (*)(void *)>(dlg, 0x628);
                }
            }
            return;
        }

        reinterpret_cast<void (*)(void *, void *, const int *)>(
            g_topBarMemoriesClick.cave)(fnObj, senderRef, touchType);
    }

    static void showSongSelectMpButton(void *self, bool setOpacity)
    {
        if (!self || !isFakeOnline())
            return;
        *reinterpret_cast<uint8_t *>(static_cast<char *>(self) + 0x579) = 1;
        void *mpBox = *reinterpret_cast<void *const *>(static_cast<const char *>(self) + 0x4a8);
        void *mpBtn = *reinterpret_cast<void *const *>(static_cast<const char *>(self) + 0x498);
        if (mpBox)
        {
            setNodeVisible(mpBox, 1);
            if (setOpacity)
                gameVcall<void (*)(void *, int)>(mpBox, OFF_VT_SET_OPACITY, 0xFF);
        }
        if (mpBtn)
        {
            setNodeVisible(mpBtn, 1);
            setNodeEnabled(mpBtn, 1);
            if (setOpacity)
                gameVcall<void (*)(void *, int)>(mpBtn, OFF_VT_SET_OPACITY, 0xFF);
        }
    }

    static void onSongSelectInit(void *self)
    {
        reinterpret_cast<void (*)(void *)>(g_songSelectInit.cave)(self);
        showSongSelectMpButton(self, true);
    }

    static void onSongSelectSceneSetupHook(void *self)
    {
        uintptr_t lr;
        asm volatile("mov %0, x30" : "=r"(lr));
        reinterpret_cast<void (*)(void *)>(g_songSelectSceneSetup.cave)(self);
        if ((lr - g_base) == OFF_SongSelect_setupCaller && self && isFakeOnline())
            reinterpret_cast<void (*)(void *)>(g_base + OFF_SongSelect_init)(self);
    }

    static void onSongSelectDisableMpBtn(void *self, int a1, int a2)
    {
        reinterpret_cast<void (*)(void *, int, int)>(g_songSelectDisableMpBtn.cave)(self, a1, a2);
        showSongSelectMpButton(self, false);
    }
} // namespace

void fakeOnlineApplyToUserCell(void *self, void *root)
{
    if (!root)
        return;
    if (self)
    {
        int kind = *reinterpret_cast<int *>(static_cast<char *>(self) + 0x4A0);
        if (kind != 2 && kind != 3)
            return;
    }

    loadPrefs();
    g_lastUserRoot = root;

    if (isFakeOnline())
    {
        if (void *nameNode = childByName(root, "username"))
        {
            setLabel(nameNode, g_username);
            setNodeVisible(nameNode, 1);
        }
    }
}

static void onFakeLoginClick(int, void *)
{
    loadPrefs();
    if (g_username[0] == 0)
    {
        onOpenRegisterEnterName(0, nullptr);
        return;
    }

    g_fakeOnline = true;
    gameSetBool(PREF_KEY_FAKE_ONLINE, 1);
    skillSyncChar101Username(g_username);
    skillApplyActiveCharStats();

    void *sideDialog = g_loggedOutSideDialog;
    g_loggedOutSideDialog = nullptr;
    if (sideDialog)
    {
        reinterpret_cast<void (*)(void *, int)>(g_base + OFF_SideDialogLayer_close)(
            sideDialog, 1);
    }

    refreshFakeOnlineUi();
}

void fakeOnlineSetupLoggedOutNetwork(void *root)
{
    if (!root)
        return;

    loadPrefs();

#if enableFakeOnline
    if (void *loginBtn = childByName(root, "login_button"))
    {
        setNodeVisible(loginBtn, 1);
        setNodeEnabled(loginBtn, 1);
        bindClick(loginBtn, 0, &onFakeLoginClick);
    }

    if (void *regBtn = childByName(root, "register_button"))
    {
        setNodeVisible(regBtn, 1);
        setNodeEnabled(regBtn, 1);
        bindClick(regBtn, 0, &onOpenRegisterEnterName);
    }
#else
    if (void *loginBtn = childByName(root, "login_button"))
    {
        setNodeVisible(loginBtn, 0);
        setNodeEnabled(loginBtn, 0);
    }

    if (void *regBtn = childByName(root, "register_button"))
    {
        setNodeVisible(regBtn, 0);
        setNodeEnabled(regBtn, 0);
    }

    if (void *hint = childByName(root, "login_hint"))
        setLabel(hint, " ");

    if (void *warn = childByName(root, "login_hint_warning"))
        setLabel(warn, "shhh... let's not leak our hard work");
#endif
}

void fakeOnlineOnLoggedOutNetworkLoaded(void *root)
{
    g_lastLoggedOutRoot = root;
}

struct SyncFinishFuncImpl
{
    void *const *vtable;
    void *loading;
    void *btn;
    void *btnLabel;
};

struct SyncFinishFunction
{
    SyncFinishFuncImpl impl;
    void *bound;
    uint64_t tail;
};

static void syncFinishNoop(void *) {}
static void syncFinishDestroyDealloc(void *self) { gameOperatorDelete(self); }
static void syncFinishCloneInto(const void *src, void *dst) { memcpy(dst, src, sizeof(SyncFinishFuncImpl)); }
static void *syncFinishCloneAlloc(const void *src)
{
    void *dst = profileOpNew(sizeof(SyncFinishFuncImpl));
    if (dst)
        memcpy(dst, src, sizeof(SyncFinishFuncImpl));
    return dst;
}

static void applySyncDisabledVisual(void *btn, void *btnLabel)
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

static void syncFinishInvoke(void *self)
{
    auto *f = static_cast<SyncFinishFuncImpl *>(self);
    if (!f)
        return;
    if (f->loading)
        reinterpret_cast<void (*)(void *)>(g_base + OFF_LoadingLayer_close)(f->loading);
    applySyncDisabledVisual(f->btn, f->btnLabel);
}

static void syncClickDisable(void *self, void *, void *)
{
    playClickSound();
    auto *f = static_cast<ClickFuncImpl *>(self);
    if (!f)
        return;
    void *btn = reinterpret_cast<void *>(f->fn);
    void *btnLabel = reinterpret_cast<void *>(static_cast<uintptr_t>(f->pad));
    if (btn)
        setNodeEnabled(btn, 0);

    void *loading = nullptr;
    if (g_lastResultScene)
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

    if (loading && g_lastResultScene)
    {
        gameVcall<void (*)(void *, void *, int)>(g_lastResultScene, 0x1F0, loading, 0x7FFFFFFF);
        reinterpret_cast<void (*)(void *)>(g_base + OFF_LoadingLayer_show)(loading);

        static void *const kSyncFinishVt[12] = {
            reinterpret_cast<void *>(&syncFinishNoop),
            reinterpret_cast<void *>(&syncFinishNoop),
            reinterpret_cast<void *>(&syncFinishCloneAlloc),
            reinterpret_cast<void *>(&syncFinishCloneInto),
            reinterpret_cast<void *>(&syncFinishNoop),
            reinterpret_cast<void *>(&syncFinishDestroyDealloc),
            reinterpret_cast<void *>(&syncFinishInvoke),
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
        };
        SyncFinishFunction finishFn{};
        finishFn.impl.vtable = kSyncFinishVt;
        finishFn.impl.loading = loading;
        finishFn.impl.btn = btn;
        finishFn.impl.btnLabel = btnLabel;
        finishFn.bound = &finishFn.impl;

        void *delay = reinterpret_cast<void *(*)(float)>(g_base + OFF_MakeDelayTime)(
            gameRandomTruncNormal(FAKE_SYNC_LOADING_MU, FAKE_SYNC_LOADING_SIGMA, FAKE_SYNC_LOADING_HALF_RANGE));
        void *cb = reinterpret_cast<void *(*)(const void *)>(g_base + OFF_MakeCallFunc)(&finishFn);
        void *seq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(delay, cb, nullptr);
        if (seq)
        {
            gameVcall<void (*)(void *, void *)>(g_lastResultScene, OFF_VT_RUN_ACTION, seq);
            return;
        }
        reinterpret_cast<void (*)(void *)>(g_base + OFF_LoadingLayer_close)(loading);
    }

    applySyncDisabledVisual(btn, btnLabel);
}

struct FakeNetCbFnImpl
{
    void *const *vtable;
    void *net;
    void *loading;
    bool isCloudSync;
};

struct FakeNetCbFunction
{
    FakeNetCbFnImpl impl;
    void *bound;
    uint64_t tail;
};

struct FakeNetCapture
{
    void *vtable;
    void *net;
    void *loading;
    int prevMax;
};

static void fakeNetCbNoop(void *) {}
static void fakeNetCbDestroyDealloc(void *self) { gameOperatorDelete(self); }
static void fakeNetCbCloneInto(const void *src, void *dst) { memcpy(dst, src, sizeof(FakeNetCbFnImpl)); }
static void *fakeNetCbCloneAlloc(const void *src)
{
    void *dst = profileOpNew(sizeof(FakeNetCbFnImpl));
    if (dst)
        memcpy(dst, src, sizeof(FakeNetCbFnImpl));
    return dst;
}

static void fakeNetCbInvoke(void *self)
{
    auto *f = static_cast<FakeNetCbFnImpl *>(self);
    if (!f)
        return;
    FakeNetCapture cap{nullptr, f->net, f->loading, 0};
    bool fakeOk = true;
    int fakeErr = 0;
    ScopedGameStr emptyStr("");
    if (f->isCloudSync)
    {
        int fakeMode = 2;
        void *emptyA5 = nullptr;
        reinterpret_cast<void (*)(void *, const bool *, const int *, const int *, void *, void *)>(
            g_loggedInNetworkCloudSyncCb.cave)(&cap, &fakeOk, &fakeErr, &fakeMode, emptyStr.get(), &emptyA5);
    }
    else
    {
        int fakeA3 = 0;
        int fakeA4 = 0;
        reinterpret_cast<void (*)(void *, const bool *, const int *, void *, void *, void *)>(
            g_loggedInNetworkExtendFriendCb.cave)(&cap, &fakeOk, &fakeErr, &fakeA3, &fakeA4, emptyStr.get());
    }
}

static bool scheduleFakeNetCbDelay(void *fnObj, bool isCloudSync)
{
    if (!fnObj)
        return false;
    void *director = reinterpret_cast<void *(*)()>(g_base + OFF_Director_getInstance)();
    void *runningScene = director ? *reinterpret_cast<void **>(static_cast<char *>(director) + 0x140) : nullptr;
    if (!runningScene)
        return false;

    static void *const kFakeNetCbVt[12] = {
        reinterpret_cast<void *>(&fakeNetCbNoop),
        reinterpret_cast<void *>(&fakeNetCbNoop),
        reinterpret_cast<void *>(&fakeNetCbCloneAlloc),
        reinterpret_cast<void *>(&fakeNetCbCloneInto),
        reinterpret_cast<void *>(&fakeNetCbNoop),
        reinterpret_cast<void *>(&fakeNetCbDestroyDealloc),
        reinterpret_cast<void *>(&fakeNetCbInvoke),
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
    };

    FakeNetCbFunction cbFn{};
    cbFn.impl.vtable = kFakeNetCbVt;
    cbFn.impl.net = *reinterpret_cast<void *const *>(static_cast<const char *>(fnObj) + 0x08);
    cbFn.impl.loading = *reinterpret_cast<void *const *>(static_cast<const char *>(fnObj) + 0x10);
    cbFn.impl.isCloudSync = isCloudSync;
    cbFn.bound = &cbFn.impl;

    void *delay = reinterpret_cast<void *(*)(float)>(g_base + OFF_MakeDelayTime)(
        gameRandomTruncNormal(FAKE_SYNC_LOADING_MU, FAKE_SYNC_LOADING_SIGMA, FAKE_SYNC_LOADING_HALF_RANGE));
    void *cb = reinterpret_cast<void *(*)(const void *)>(g_base + OFF_MakeCallFunc)(&cbFn);
    void *seq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(delay, cb, nullptr);
    if (!seq)
        return false;
    gameVcall<void (*)(void *, void *)>(runningScene, OFF_VT_RUN_ACTION, seq);
    return true;
}

static void onLoggedInNetworkCloudSyncCb(
    void *fnObj, const bool *ok, const int *err, const int *mode, void *a4, void *a5)
{
    bool fakeOk = true;
    int fakeErr = 0;
    int fakeMode = 2;
    if (isFakeOnline() && ok && !*ok)
    {
        if (scheduleFakeNetCbDelay(fnObj, true))
            return;
        ok = &fakeOk;
        err = &fakeErr;
        if (!mode || *mode == 0)
            mode = &fakeMode;
    }
    reinterpret_cast<void (*)(void *, const bool *, const int *, const int *, void *, void *)>(
        g_loggedInNetworkCloudSyncCb.cave)(fnObj, ok, err, mode, a4, a5);
}

static void onLoggedInNetworkExtendFriendCb(
    void *fnObj, const bool *ok, void *a2, void *a3, void *a4, void *a5)
{
    bool fakeOk = true;
    if (isFakeOnline() && ok && !*ok)
    {
        if (scheduleFakeNetCbDelay(fnObj, false))
            return;
        ok = &fakeOk;
    }
    reinterpret_cast<void (*)(void *, const bool *, void *, void *, void *, void *)>(
        g_loggedInNetworkExtendFriendCb.cave)(fnObj, ok, a2, a3, a4, a5);
}

static int onOnlineManagerGetMaxFriends()
{
    if (isFakeOnline())
        return FAKE_MAX_FRIENDS;
    void **slot = onlineSubSlot(0x130);
    return slot ? *reinterpret_cast<const int *>(slot) : FAKE_MAX_FRIENDS;
}

void fakeOnlineOnTopBarInit(void *topBar, const void *title, int a2, int a3, int a4, void *delegate, int a6)
{
    loadPrefs();
    if (!topBar || !isFakeOnline())
        return;

    if (a2 != 1 || a3 != 0 || a4 != 1 || delegate != nullptr || a6 != 0)
        return;

    LocalizedGameStr resultTitle = gameLocalize("Result");
    const auto *titleGs = static_cast<const GameStr *>(title);
    const char *t = titleGs ? gameStrText(titleGs) : "";
    const char *rt = gameStrText(&resultTitle.gs);
    if (!t || !rt || strcmp(t, rt) != 0)
        return;

    void *btn = nullptr;
    void *btnLabel = nullptr;
    if (void *topRoot = *reinterpret_cast<void *const *>(reinterpret_cast<uintptr_t>(topBar) + 0x2B8))
    {
        if (void *lbc = childByName(topRoot, "leftButtonContainer"))
        {
            btn = childByName(lbc, "leftButton");
            btnLabel = childByName(lbc, "leftButtonLabel");
        }
    }

    LocalizedGameStr syncText = gameLocalize("Sync");
    static void *const kNoopVt[12] = {
        reinterpret_cast<void *>(&clickNoop),
        reinterpret_cast<void *>(&clickNoop),
        reinterpret_cast<void *>(&clickCloneAlloc),
        reinterpret_cast<void *>(&clickCloneInto),
        reinterpret_cast<void *>(&clickNoop),
        reinterpret_cast<void *>(&clickDestroyDealloc),
        reinterpret_cast<void *>(&syncClickDisable),
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
    };
    ClickFunction noopFn{};
    noopFn.impl.vtable = kNoopVt;
    noopFn.impl.tag = 0;
    noopFn.impl.fn = reinterpret_cast<void (*)(int, void *)>(btn);
    noopFn.impl.pad = reinterpret_cast<uint64_t>(btnLabel);
    noopFn.bound = &noopFn.impl;

    withGameStr("layouts/1080/topbar/top_button_settings.png", [&](void *bgStr)
                {
        withGameStr("layouts/topbar/cloud_sync.png", [&](void *iconStr) {
            reinterpret_cast<void (*)(void *, void *, void *, void *, const void *)>(
                g_base + OFF_TopBar_addButton)(topBar, bgStr, iconStr, &syncText.gs, &noopFn);
            return true;
        });
        return true; });
}

bool fakeOnlineIsOnlineMode(void)
{
    return isFakeOnline();
}

static bool onResultSceneInit(void *self)
{
    if (isFakeOnline())
        skillApplyActiveCharStats();
    bool ok = reinterpret_cast<bool (*)(void *)>(g_resultSceneInit.cave)(self);
    if (ok)
        g_lastResultScene = self;
    if (ok && isFakeOnline() && !securityIsNotSaved())
    {
        reinterpret_cast<void (*)(void *)>(g_base + OFF_ResultScene_showSending)(self);
        void **sendingSlot = reinterpret_cast<void **>(static_cast<char *>(self) + 0x3D8);
        if (void *sendingNode = *sendingSlot)
        {
            void *delay = reinterpret_cast<void *(*)(float)>(g_base + OFF_MakeDelayTime)(
                0.7f + gameRandomTruncNormal(FAKE_SENDING_DELAY_MU, FAKE_SENDING_DELAY_SIGMA, FAKE_SENDING_DELAY_HALF_RANGE));
            void *fadeOut = reinterpret_cast<void *(*)(float)>(g_base + OFF_MakeFadeOut)(0.7f);
            void *removeSelf = reinterpret_cast<void *(*)(int)>(g_base + OFF_MakeRemoveSelf)(1);
            void *seq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(
                delay, fadeOut, removeSelf, nullptr);
            if (seq)
                gameVcall<void (*)(void *, void *)>(sendingNode, OFF_VT_RUN_ACTION, seq);
            *sendingSlot = nullptr;
        }
    }
    return ok;
}

static int64_t onOnlineManagerFetchScores(
    void *self, const GameStr *songId, int diff, int fetchType, const void *cbFn, int a5)
{
    static int64_t s_fakeReqId = 1;
    loadPrefs();
    if (isFakeOnline() && cbFn)
    {
        prepareFakeOnlineUser();
        syncFakeUserCharacter(nullptr);
        const char *sid = songId ? gameStrText(songId) : "";
        SongBestScore best{};
        void *gr = nullptr;
        if (sid && sid[0] && potentialGetSongBestScore(sid, diff, best))
        {
            typedef void *(*PFN_GameResultCreate)(
                int, int, float,
                int, int, int, int, int, int,
                int64_t, const GameStr *, int, int,
                void *, void *, uint8_t, int64_t, uint8_t, void *);
            gr = reinterpret_cast<PFN_GameResultCreate>(g_base + OFF_GameResult_create)(
                best.health, best.score, static_cast<float>(best.health),
                best.shinyPure, best.pure, best.far, best.lost, 0, best.modifier,
                best.date, songId, diff, 0,
                g_fakeUser, nullptr, 0, -1, 0, nullptr);
            if (gr)
            {
                auto *grBytes = static_cast<char *>(gr);
                *reinterpret_cast<int *>(grBytes + 0x10) = best.score;
                *reinterpret_cast<int *>(grBytes + 0x5C) = best.clearType;
                *reinterpret_cast<uint8_t *>(grBytes + 0xB5) = 1;
                *reinterpret_cast<int *>(grBytes + 0xE0) = 1;
                *reinterpret_cast<void **>(grBytes + 0xE8) = nullptr;
            }
        }

        void *vec[3] = {nullptr, nullptr, nullptr};
        if (gr)
        {
            reinterpret_cast<void (*)(void *)>(g_base + OFF_RefAdd)(gr);
            void **buf = static_cast<void **>(profileOpNew(sizeof(void *)));
            if (buf)
            {
                buf[0] = gr;
                vec[0] = buf;
                vec[1] = buf + 1;
                vec[2] = buf + 1;
            }
        }

        bool ok = true;
        uint8_t err[32] = {};
        void *bound = *reinterpret_cast<void *const *>(static_cast<const char *>(cbFn) + 0x20);
        if (bound)
        {
            void *const *vt = *reinterpret_cast<void *const *const *>(bound);
            auto invoke = reinterpret_cast<void (*)(void *, const bool *, const void *, void *)>(vt[6]);
            if (invoke)
                invoke(bound, &ok, err, vec);
        }
        if (vec[0])
            gameOperatorDelete(vec[0]);
        return s_fakeReqId++;
    }
    return reinterpret_cast<int64_t (*)(void *, const GameStr *, int, int, const void *, int)>(
        g_onlineManagerFetchScores.cave)(self, songId, diff, fetchType, cbFn, a5);
}

static uintptr_t onRankingLayerSetSong(
    void *self, uintptr_t a1, uintptr_t a2, uintptr_t a3,
    uintptr_t a4, uintptr_t a5, uintptr_t a6, uintptr_t a7)
{
    loadPrefs();
    void **userSlot = onlineUserSlot();
    void *origUser = userSlot ? *userSlot : nullptr;
    bool swapped = false;
    if (userSlot && isFakeOnline())
    {
        prepareFakeOnlineUser();
        syncFakeUserCharacter(origUser);
        *userSlot = g_fakeUser;
        swapped = true;
    }
    typedef uintptr_t (*PFN_SetSong)(
        void *, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
    uintptr_t ret = reinterpret_cast<PFN_SetSong>(g_rankingLayerSetSong.cave)(
        self, a1, a2, a3, a4, a5, a6, a7);
    if (swapped)
        *userSlot = origUser;
    return ret;
}

static void onRankingLayerOnTabClicked(void *fnObj)
{
    loadPrefs();
    void **userSlot = onlineUserSlot();
    void *origUser = userSlot ? *userSlot : nullptr;
    bool swapped = false;
    if (userSlot && isFakeOnline())
    {
        prepareFakeOnlineUser();
        syncFakeUserCharacter(origUser);
        *userSlot = g_fakeUser;
        swapped = true;
    }
    reinterpret_cast<void (*)(void *)>(g_rankingLayerOnTabClicked.cave)(fnObj);
    if (swapped)
        *userSlot = origUser;
}

static void *onLoggedOutNetworkInit(void *self, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6, void *a7)
{
    typedef void *(*PFN_Init)(void *, void *, void *, void *, void *, void *, void *, void *);
    void *ret = reinterpret_cast<PFN_Init>(g_loggedOutNetworkInit.cave)(
        self, a1, a2, a3, a4, a5, a6, a7);
    g_loggedOutSideDialog = ret;
    if (ret && g_lastLoggedOutRoot)
        fakeOnlineSetupLoggedOutNetwork(g_lastLoggedOutRoot);
    return ret;
}

namespace anomaly
{
    Trampoline g_tempestUpdate;
    Trampoline g_singularityInit;
    Trampoline g_grievousUpdate;
    Trampoline g_fractureUpdate;

    // 伪在线期间临时伪装 OnlineManager::isLoggedIn (+0x124) 与当前用户 (+0xD0)
    class ScopedOnlineSpoof
    {
    public:
        explicit ScopedOnlineSpoof(bool withUser)
        {
            loadPrefs();
            if (!isFakeOnline())
                return;
            loggedInPtr_ = reinterpret_cast<uint8_t *>(onlineSubSlot(0x124));
            if (loggedInPtr_)
            {
                origLoggedIn_ = *loggedInPtr_;
                *loggedInPtr_ = 1;
            }
            if (withUser)
            {
                userSlot_ = onlineUserSlot();
                if (userSlot_)
                {
                    origUser_ = *userSlot_;
                    prepareFakeOnlineUser();
                    syncFakeUserCharacter(origUser_);
                    *userSlot_ = g_fakeUser;
                }
            }
        }

        ~ScopedOnlineSpoof()
        {
            if (userSlot_)
                *userSlot_ = origUser_;
            if (loggedInPtr_)
                *loggedInPtr_ = origLoggedIn_;
        }

    private:
        uint8_t *loggedInPtr_ = nullptr;
        uint8_t origLoggedIn_ = 0;
        void **userSlot_ = nullptr;
        void *origUser_ = nullptr;
    };

    static void onTempestissimoUpdate(void *self, void *gameScene)
    {
        ScopedOnlineSpoof spoof(false);
        reinterpret_cast<void (*)(void *, void *)>(g_tempestUpdate.cave)(self, gameScene);
    }

    static bool onSingularityInit(void *self)
    {
        ScopedOnlineSpoof spoof(true);
        return reinterpret_cast<bool (*)(void *)>(g_singularityInit.cave)(self);
    }

    static void onGrievousLadyUpdate(void *self, void *gameScene)
    {
        ScopedOnlineSpoof spoof(false);
        reinterpret_cast<void (*)(void *, void *)>(g_grievousUpdate.cave)(self, gameScene);
    }

    static void onFractureRayUpdate(void *self, void *gameScene)
    {
        ScopedOnlineSpoof spoof(false);
        reinterpret_cast<void (*)(void *, void *)>(g_fractureUpdate.cave)(self, gameScene);
    }

    static void installHooks()
    {
        g_tempestUpdate = installTrampoline(
            g_base + OFF_Anomaly_Tempestissimo_update,
            reinterpret_cast<void *>(&onTempestissimoUpdate));
        g_singularityInit = installTrampoline(
            g_base + OFF_Anomaly_Singularity_init,
            reinterpret_cast<void *>(&onSingularityInit));
        g_grievousUpdate = installTrampoline(
            g_base + OFF_Anomaly_GrievousLady_update,
            reinterpret_cast<void *>(&onGrievousLadyUpdate));
        g_fractureUpdate = installTrampoline(
            g_base + OFF_Anomaly_FractureRay_update,
            reinterpret_cast<void *>(&onFractureRayUpdate));
    }
} // namespace anomaly

void installFakeOnlineHook()
{
    g_showNetworkMenu = installTrampoline(
        g_base + OFF_MainMenuScene_showNetworkMenu,
        reinterpret_cast<void *>(&onMainMenuShowNetworkMenu));
    g_loggedOutNetworkInit = installTrampoline(
        g_base + OFF_LoggedOutNetwork_init,
        reinterpret_cast<void *>(&onLoggedOutNetworkInit));
    g_loggedInNetworkInit = installTrampoline(
        g_base + OFF_LoggedInNetwork_init,
        reinterpret_cast<void *>(&onLoggedInNetworkInit));
    g_loggedInNetworkLogout = installTrampoline(
        g_base + OFF_LoggedInNetwork_logout,
        reinterpret_cast<void *>(&onLoggedInNetworkLogout));
    g_loggedInNetworkCloudSyncCb = installTrampoline(
        g_base + OFF_LoggedInNetwork_cloudSyncCb,
        reinterpret_cast<void *>(&onLoggedInNetworkCloudSyncCb));
    g_loggedInNetworkExtendFriendCb = installTrampoline(
        g_base + OFF_LoggedInNetwork_extendFriendCb,
        reinterpret_cast<void *>(&onLoggedInNetworkExtendFriendCb));
    replaceFunction(
        g_base + OFF_OnlineManager_getMaxFriends,
        reinterpret_cast<void *>(&onOnlineManagerGetMaxFriends));
    g_profileCardInit = installTrampoline(
        g_base + OFF_ProfileCardLayer_init,
        reinterpret_cast<void *>(&onProfileCardInit));
    g_profileCardSetupUser = installTrampoline(
        g_base + OFF_ProfileCardLayer_setupUser,
        reinterpret_cast<void *>(&onProfileCardSetupUser));
    g_profileCardOpenBannerSelect = installTrampoline(
        g_base + OFF_ProfileCardLayer_openBannerSelect,
        reinterpret_cast<void *>(&onProfileCardOpenBannerSelect));
    g_profileCardOnBannerSelected = installTrampoline(
        g_base + OFF_ProfileCardLayer_onBannerSelected,
        reinterpret_cast<void *>(&onProfileCardBannerSelected));
    g_userCellInit = installTrampoline(
        g_base + OFF_UserCell_init,
        reinterpret_cast<void *>(&onUserCellInit));
    g_userCellSetUser = installTrampoline(
        g_base + OFF_UserCell_setUser,
        reinterpret_cast<void *>(&onUserCellSetUser));
    g_topBarUpdateUser = installTrampoline(
        g_base + OFF_TopBar_updateUser,
        reinterpret_cast<void *>(&onTopBarUpdateUser));
    g_topBarUpdateCurrencies = installTrampoline(
        g_base + OFF_TopBar_updateCurrencies,
        reinterpret_cast<void *>(&onTopBarUpdateCurrencies));
    g_registerSubmitOffline = installTrampoline(
        g_base + OFF_RegisterEnterName_submitOffline,
        reinterpret_cast<void *>(&onRegisterSubmitOffline));
    g_registerEnterNameBack = installTrampoline(
        g_base + OFF_RegisterEnterName_back,
        reinterpret_cast<void *>(&onRegisterEnterNameBack));
    g_sideDialogOpen = installTrampoline(
        g_base + OFF_SideDialogLayer_open,
        reinterpret_cast<void *>(&onSideDialogOpen));
    g_accountMgmtDelete = installTrampoline(
        g_base + OFF_AccountMgmt_deleteLambda,
        reinterpret_cast<void *>(&onAccountMgmtDelete));
    g_aboutDownloads = installTrampoline(
        g_base + OFF_AboutContents_downloadsSetEnabled,
        reinterpret_cast<void *>(&onAboutContentsDownloadsEnable));
    g_aboutDownloads_cave = reinterpret_cast<uintptr_t>(g_aboutDownloads.cave);
    g_topBarMemoriesClick = installTrampoline(
        g_base + OFF_TopBar_memoriesClick,
        reinterpret_cast<void *>(&onTopBarMemoriesClick));
    g_songSelectInit = installTrampoline(
        g_base + OFF_SongSelect_init,
        reinterpret_cast<void *>(&onSongSelectInit));
    g_songSelectDisableMpBtn = installTrampoline(
        g_base + OFF_SongSelect_disableMpBtn,
        reinterpret_cast<void *>(&onSongSelectDisableMpBtn));
    g_songSelectSceneSetup = installTrampoline(
        g_base + OFF_SongSelect_sceneSetup,
        reinterpret_cast<void *>(&onSongSelectSceneSetupHook));
    patchWord(g_base + OFF_ProfileCard_skipSaveLoading, 0x14000008); // b #0x12c3b3c（跳过 Profile 选项保存时的 Loading 与网络请求）
    g_profileSaveOptions = installTrampoline(
        g_base + OFF_ProfileCard_saveOptions,
        reinterpret_cast<void *>(&onProfileSaveOptions));
    g_mainMenuInit = installTrampoline(
        g_base + OFF_MainMenuScene_init,
        reinterpret_cast<void *>(&onMainMenuInit));
    g_resultSceneInit = installTrampoline(
        g_base + OFF_ResultScene_init,
        reinterpret_cast<void *>(&onResultSceneInit));
    g_topBarHasPresets = installTrampoline(
        g_base + OFF_TopBar_hasPresets,
        reinterpret_cast<void *>(+[](void *topBar) -> int
                                 {
                                     if (fakeOnlineIsOnlineMode())
                                     {
                                         loadPresets();
                                         return (g_presets[0] >= 0 || g_presets[1] >= 0 || g_presets[2] >= 0) ? 1 : 0;
                                     }
                                     return reinterpret_cast<int (*)(void *)>(g_topBarHasPresets.cave)(topBar);
                                 }));
    g_topBarOpenPresetsDrawer = installTrampoline(
        g_base + OFF_TopBar_openPresetsDrawer,
        reinterpret_cast<void *>(+[](void *topBar)
                                 {
                                     if (fakeOnlineIsOnlineMode())
                                     {
                                         prepareFakeOnlineUser();
                                         void **slot = onlineUserSlot();
                                         void *orig = slot ? *slot : nullptr;
                                         if (slot)
                                             *slot = g_fakeUser;
                                         reinterpret_cast<void (*)(void *)>(g_topBarOpenPresetsDrawer.cave)(topBar);
                                         if (slot)
                                             *slot = orig;
                                         return;
                                     }
                                     reinterpret_cast<void (*)(void *)>(g_topBarOpenPresetsDrawer.cave)(topBar);
                                 }));
    g_topBarOnPresetSlotClick = installTrampoline(
        g_base + OFF_TopBar_onPresetSlotClick,
        reinterpret_cast<void *>(+[](void *closure)
                                 {
                                     if (fakeOnlineIsOnlineMode())
                                     {
                                         prepareFakeOnlineUser();
                                         void **slot = onlineUserSlot();
                                         void *orig = slot ? *slot : nullptr;
                                         if (slot)
                                             *slot = g_fakeUser;
                                         reinterpret_cast<void (*)(void *)>(g_topBarOnPresetSlotClick.cave)(closure);
                                         if (slot)
                                             *slot = orig;
                                         return;
                                     }
                                     reinterpret_cast<void (*)(void *)>(g_topBarOnPresetSlotClick.cave)(closure);
                                 }));
    g_topBarSelectPresetChar = installTrampoline(
        g_base + OFF_TopBar_selectPresetCharacter,
        reinterpret_cast<void *>(+[](void *topBar, int cid)
                                 {
                                     if (fakeOnlineIsOnlineMode())
                                     {
                                         if (cid < 0)
                                             return;
                                         void *cm = reinterpret_cast<void *(*)()>(g_base + OFF_CharacterManager_getInstance)();
                                         if (!cm)
                                             return;
                                         void **begin = *reinterpret_cast<void ***>(static_cast<char *>(cm) + 0x18);
                                         void **end = *reinterpret_cast<void ***>(static_cast<char *>(cm) + 0x20);
                                         void *targetCh = nullptr;
                                         if (begin && end && begin <= end)
                                         {
                                             for (void **it = begin; it != end; ++it)
                                             {
                                                 if (*it && *reinterpret_cast<int *>(static_cast<char *>(*it) + 0xC) == cid)
                                                 {
                                                     targetCh = *it;
                                                     break;
                                                 }
                                             }
                                         }
                                         if (!targetCh)
                                             return;
                                         *reinterpret_cast<void **>(static_cast<char *>(cm) + 0x58) = targetCh;
                                         *reinterpret_cast<int *>(static_cast<char *>(cm) + 0x60) = cid;
                                         reinterpret_cast<void (*)(void *, int)>(g_base + OFF_CharacterManager_saveSelected)(cm, cid);
                                         skillApplyActiveCharStats();
                                         void *delegate = *reinterpret_cast<void **>(static_cast<char *>(topBar) + 0x2C0);
                                         if (delegate && *reinterpret_cast<void ***>(delegate))
                                         {
                                             int uncap = *reinterpret_cast<uint8_t *>(static_cast<char *>(targetCh) + 0xC9);
                                             gameVcall<void (*)(void *, int, int, int)>(delegate, 0x28, cid, uncap, 0);
                                         }
                                         reinterpret_cast<void (*)(void *)>(g_base + OFF_TopBar_updateUser)(topBar);
                                         reinterpret_cast<void (*)(void *, int)>(g_base + OFF_TopBar_updateCurrencies)(topBar, 0);
                                         return;
                                     }
                                     reinterpret_cast<void (*)(void *, int)>(g_topBarSelectPresetChar.cave)(topBar, cid);
                                 }));
    g_onlineManagerLogout = installTrampoline(
        g_base + OFF_OnlineManager_logout,
        reinterpret_cast<void *>(+[](void *self)
                                 {
                                     if (g_inFakeLogout)
                                         return;
                                     reinterpret_cast<void (*)(void *)>(g_onlineManagerLogout.cave)(self);
                                 }));
    g_onlineManagerFetchScores = installTrampoline(
        g_base + OFF_OnlineManager_fetchScores,
        reinterpret_cast<void *>(&onOnlineManagerFetchScores));
    g_rankingLayerSetSong = installTrampoline(
        g_base + OFF_RankingLayer_setSong,
        reinterpret_cast<void *>(&onRankingLayerSetSong));
    g_rankingLayerOnTabClicked = installTrampoline(
        g_base + OFF_RankingLayer_onTabClicked,
        reinterpret_cast<void *>(&onRankingLayerOnTabClicked));
    anomaly::installHooks();
}

void fakeOnlineLoadPresets(int out3[3])
{
    loadPresets();
    out3[0] = g_presets[0];
    out3[1] = g_presets[1];
    out3[2] = g_presets[2];
}

void fakeOnlineSavePresets(const int in3[3])
{
    g_presets[0] = in3[0];
    g_presets[1] = in3[1];
    g_presets[2] = in3[2];
    g_presetsLoaded = true;
    savePresets();
}

int fakeOnlineLoadAvatar(void)
{
    loadAvatar();
    return g_avatarId;
}

void fakeOnlineSaveAvatar(int charId)
{
    g_avatarId = charId;
    g_avatarLoaded = true;
    saveAvatar();
}
