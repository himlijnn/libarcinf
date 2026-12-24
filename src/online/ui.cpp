// 登录 / 登出 / 注册 / 主菜单 / 网络弹窗 / 好友位与云存档

#include "online/shared.hpp"
#include "../shared.hpp"

#include <cstdio>

namespace fakeonline
{
    namespace
    {
        Trampoline g_showNetworkMenu;
        Trampoline g_loggedOutNetworkInit;
        Trampoline g_loggedInNetworkInit;
        Trampoline g_loggedInNetworkLogout;
        Trampoline g_loggedInNetworkCloudSyncCb;
        Trampoline g_loggedInNetworkExtendFriendCb;
        Trampoline g_registerSubmitOffline;
        Trampoline g_registerEnterNameBack;
        Trampoline g_sideDialogOpen;
        Trampoline g_mainMenuInit;
        Trampoline g_mainMenuEnter;
        Trampoline g_onlineManagerLogout;
        Trampoline g_accountMgmtDelete;
        Trampoline g_aboutDownloads;
        Trampoline g_topBarMemoriesClick;
        Trampoline g_topBarShowPurchaseMemories;
        Trampoline g_topBarPurchaseMemoryPack;
        Trampoline g_topBarRestorePurchasesClick;
        Trampoline g_iapGetFormattedPrice;
        Trampoline g_songSelectInit;
        Trampoline g_songSelectDisableMpBtn;
        Trampoline g_songSelectSceneSetup;
        void *g_songSelectInstance = nullptr;

        __attribute__((used)) uintptr_t g_aboutDownloads_cave __asm__("g_aboutDownloads_cave") = 0;
        __attribute__((used)) uintptr_t g_songSelectSetup_onlineAddr __asm__("g_songSelectSetup_onlineAddr") = 0;
        __attribute__((used)) uintptr_t g_songSelectSetup_offlineAddr __asm__("g_songSelectSetup_offlineAddr") = 0;

        // setupCaller + 0x08 为 PC 相对分支 `tbz w0, #0`，原地替换为跳板按在线状态分流到 +0x18 / +0x44。
        __attribute__((naked)) void onSongSelectSetupCaller()
        {
            asm volatile(
                "stp x0, x30, [sp, #-0x10]!\n"
                "bl  fakeOnlineIsOnlineHelper\n"
                "mov w9, w0\n"
                "ldp x0, x30, [sp], #0x10\n"
                "orr w0, w0, w9\n"
                "tbz w0, #0, 1f\n"
                "ldr x8, [sp, #0xc8]\n"
                "ldr x8, [x8]\n"
                "ldr x8, [x8]\n"
                "adrp x16, g_songSelectSetup_onlineAddr\n"
                "ldr  x16, [x16, :lo12:g_songSelectSetup_onlineAddr]\n"
                "br   x16\n"
                "1:\n"
                "adrp x16, g_songSelectSetup_offlineAddr\n"
                "ldr  x16, [x16, :lo12:g_songSelectSetup_offlineAddr]\n"
                "br   x16\n");
        }

        __attribute__((naked)) void onAboutContentsDownloadsEnable()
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

        void onOpenRegisterEnterName(int, void *)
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

        void onRegisterSubmitOffline(void *state)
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
                potentialRefreshGate();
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

        void onRegisterEnterNameBack(void *fnObj, void *senderRef, const int *touchType)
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

        void onSideDialogOpen(void *sideDialog, int animate)
        {
            if (g_skipNextSideDialogAnim)
            {
                g_skipNextSideDialogAnim = false;
                animate = 0;
            }
            reinterpret_cast<void (*)(void *, int)>(g_sideDialogOpen.cave)(sideDialog, animate);
        }

        void *onLoggedInNetworkInit(void *self, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6, void *a7)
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
            return ret;
        }

        void onLoggedInNetworkLogout(void *fnObj, void *senderRef, const int *touchType)
        {
            loadPrefs();
            const bool isClick = (touchType && *touchType == 2);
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
                const uintptr_t gmGot = gameManagerGotAddr();
                auto *got = gmGot ? *reinterpret_cast<void ***>(gmGot) : nullptr;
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
                g_presets[0] = -1;
                g_presets[1] = -1;
                g_presets[2] = -1;
                g_presetsLoaded = false;
                g_avatarId = -1;
                g_avatarLoaded = false;
                g_fakeUserInited = false;
                g_lastUserRoot = nullptr;
                g_lastResultScene = nullptr;
                gameSetBool(PREF_KEY_FAKE_ONLINE, 0);
                resetFakeWorldRuntimeState();
                resetFakeCourseRuntimeState();
                skillSyncChar101Username("");
                potentialRefreshGate();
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

        void onAccountMgmtDelete(void *fnObj, void *senderRef, const int *touchType)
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
                gameSetInt(PREF_KEY_COURSE_BYPASS_TICKET, FAKE_INITIAL_BYPASS_TICKET);
                gameSetInt(PREF_KEY_MEMORIES, FAKE_INITIAL_MEMORIES);
                potentialRefreshGate();
                resetFakeUserStamina();
                gameSetString(PREF_KEY_NEXT_FRAG_STAM_TS, "");
                gameSetInt(PREF_KEY_BEYOND_BOOST_GAUGE, 0);
                setFakeMayaSkillFlag(false);
                gameSetInt(PREF_KEY_INSIGHT_STATE, 0);
                setFakeKanaeStoredProg(0.0);
                resetFakeWorldData();
                resetFakeCourseData();
                g_fakeUserInited = false;
                skillSyncChar101Username("");
            }
        }

        void fakeNetCbInvoke(void *net, void *loading, void *isCloudPtr)
        {
            struct
            {
                void *vtable;
                void *net;
                void *loading;
                int prevMax;
            } cap{nullptr, net, loading, 0};
            bool fakeOk = true;
            int fakeErr = 0;
            ScopedGameStr emptyStr("");
            if (isCloudPtr)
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

        bool scheduleFakeNetCbDelay(void *fnObj, bool isCloudSync)
        {
            if (!fnObj)
                return false;
            void *director = reinterpret_cast<void *(*)()>(g_base + OFF_Director_getInstance)();
            void *runningScene = director ? *reinterpret_cast<void **>(static_cast<char *>(director) + 0x140) : nullptr;
            void *net = *reinterpret_cast<void *const *>(static_cast<const char *>(fnObj) + 0x08);
            void *loading = *reinterpret_cast<void *const *>(static_cast<const char *>(fnObj) + 0x10);
            return runDelayedCall(
                runningScene, 0.4f, &fakeNetCbInvoke, net, loading, reinterpret_cast<void *>(isCloudSync ? 1 : 0));
        }

        void onLoggedInNetworkCloudSyncCb(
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

        void onLoggedInNetworkExtendFriendCb(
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

        int onOnlineManagerGetMaxFriends()
        {
            if (isFakeOnline())
                return FAKE_MAX_FRIENDS;
            void **slot = onlineSubSlot(0x130);
            return slot ? *reinterpret_cast<const int *>(slot) : FAKE_MAX_FRIENDS;
        }

        void onMainMenuInit(void *self)
        {
            exitCourseModeSpoof();
            exitWorldModeSpoof();
            g_mainMenuScene = self;
            loadPrefs();
            reinterpret_cast<void (*)(void *)>(g_mainMenuInit.cave)(self);
            updateMainMenuModeButtons(self);
        }

        void onMainMenuEnter(void *self)
        {
            exitCourseModeSpoof();
            exitWorldModeSpoof();
            g_mainMenuScene = self;
            loadPrefs();
            reinterpret_cast<void (*)(void *)>(g_mainMenuEnter.cave)(self);
            updateMainMenuModeButtons(self);
        }

        void onMainMenuShowNetworkMenu(void *self)
        {
            exitCourseModeSpoof();
            exitWorldModeSpoof();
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

        void *onLoggedOutNetworkInit(void *self, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6, void *a7)
        {
            typedef void *(*PFN_Init)(void *, void *, void *, void *, void *, void *, void *, void *);
            void *ret = reinterpret_cast<PFN_Init>(g_loggedOutNetworkInit.cave)(
                self, a1, a2, a3, a4, a5, a6, a7);
            g_loggedOutSideDialog = ret;
            if (ret && g_lastLoggedOutRoot)
                fakeOnlineSetupLoggedOutNetwork(g_lastLoggedOutRoot);
            return ret;
        }

        void showFakeLocalizedDialog(const char *titleKey, const char *msgKey)
        {
            LocalizedGameStr title = gameLocalize(titleKey);
            LocalizedGameStr msg = gameLocalize(msgKey);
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
        }

        void onTopBarMemoriesClick(void *fnObj, void *senderRef, const int *touchType)
        {
            if (isFakeOnline() && touchType && *touchType == 2)
            {
                if (reinterpret_cast<int (*)()>(g_base + OFF_IsAnyDialogOpen)())
                    return;
                playClickSound();
                void *topBar = fnObj ? *reinterpret_cast<void **>(static_cast<char *>(fnObj) + 0x08) : nullptr;
                void *delegate = topBar ? *reinterpret_cast<void **>(static_cast<char *>(topBar) + 0x2C0) : nullptr;
                if (delegate)
                    gameVcall<void (*)(void *)>(delegate, 0x10);
                if (topBar)
                {
                    reinterpret_cast<void (*)(void *)>(g_base + OFF_TopBar_showPurchaseMemories)(topBar);
                    return;
                }
                showFakeLocalizedDialog("Memories", "Memories are obtainable through the Arcaea website.");
                return;
            }

            reinterpret_cast<void (*)(void *, void *, const int *)>(
                g_topBarMemoriesClick.cave)(fnObj, senderRef, touchType);
        }

        void onTopBarShowPurchaseMemories(void *topBar)
        {
            if (isFakeOnline())
            {
                const uintptr_t gmGot = gameManagerGotAddr();
                auto *const *gmSlot = gmGot ? *reinterpret_cast<void *const *const *>(gmGot) : nullptr;
                void *gm = gmSlot ? *gmSlot : nullptr;
                void *iapMgr = gm ? *reinterpret_cast<void *const *>(static_cast<const char *>(gm) + 0x38) : nullptr;
                uint8_t *availPtr = iapMgr ? reinterpret_cast<uint8_t *>(static_cast<char *>(iapMgr) + 0x80) : nullptr;
                uint8_t origAvail = availPtr ? *availPtr : 0;
                if (availPtr)
                    *availPtr = 1;
                reinterpret_cast<void (*)(void *)>(g_topBarShowPurchaseMemories.cave)(topBar);
                if (availPtr)
                    *availPtr = origAvail;
                return;
            }
            reinterpret_cast<void (*)(void *)>(g_topBarShowPurchaseMemories.cave)(topBar);
        }

        void onTopBarPurchaseMemoryPack(void *capturePtr, int amount)
        {
            if (isFakeOnline())
            {
                playClickSound();
                const int gain = (amount == 500) ? 510 : ((amount == 1000) ? 1020 : amount);
                addFakeUserMemories(gain);
                void *topBar = capturePtr ? *reinterpret_cast<void *const *>(capturePtr) : g_lastTopBar;
                if (topBar)
                {
                    const int newMem = getFakeUserMemories();
                    auto *prevSlot = reinterpret_cast<int32_t *>(static_cast<char *>(topBar) + 0x2D4);
                    if (static_cast<int64_t>(newMem) - static_cast<int64_t>(*prevSlot) != gain)
                        *prevSlot = newMem - gain;
                    reinterpret_cast<void (*)(void *, int)>(g_base + OFF_TopBar_updateCurrencies)(topBar, 1);
                }
                showFakeLocalizedDialog(
                    "Thank You",
                    "Thank you for your purchase!\nYour continued support helps the Arcaea project.");
                return;
            }
            reinterpret_cast<void (*)(void *, int)>(g_topBarPurchaseMemoryPack.cave)(capturePtr, amount);
        }

        void onTopBarRestorePurchasesClick(void *fnObj, void *senderRef, const int *touchType)
        {
            if (isFakeOnline() && touchType && *touchType == 2)
            {
                if (reinterpret_cast<int (*)()>(g_base + OFF_IsAnyDialogOpen)())
                    return;
                void *sideDlg = fnObj ? *reinterpret_cast<void **>(static_cast<char *>(fnObj) + 0x18) : nullptr;
                if (sideDlg)
                    setNodeVisible(sideDlg, 0);
                showFakeLocalizedDialog("Complete Purchase", "No incomplete purchases found.");
                return;
            }
            reinterpret_cast<void (*)(void *, void *, const int *)>(
                g_topBarRestorePurchasesClick.cave)(fnObj, senderRef, touchType);
        }

        GameStr onGetFormattedPrice(void *self, int amount)
        {
            if (isFakeOnline())
                return reinterpret_cast<GameStr (*)(const char *)>(g_base + OFF_Localize)("Free");
            return reinterpret_cast<GameStr (*)(void *, int)>(g_iapGetFormattedPrice.cave)(self, amount);
        }

        void showSongSelectMpButton(void *self, bool setOpacity)
        {
            if (!self || !isFakeOnline())
                return;
            *reinterpret_cast<uint8_t *>(static_cast<char *>(self) + 0x581) = 1;
            void *mpBox = *reinterpret_cast<void *const *>(static_cast<const char *>(self) + 0x4b0);
            void *mpBtn = *reinterpret_cast<void *const *>(static_cast<const char *>(self) + 0x4a0);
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

        void onSongSelectInit(void *self)
        {
            exitCourseModeSpoof();
            g_songSelectInstance = self;
            reinterpret_cast<void (*)(void *)>(g_songSelectInit.cave)(self);
            showSongSelectMpButton(self, true);
        }

        void onSongSelectSceneSetupHook(void *self)
        {
            reinterpret_cast<void (*)(void *)>(g_songSelectSceneSetup.cave)(self);
            if (self && self == g_songSelectInstance)
                showSongSelectMpButton(self, true);
        }

        void onSongSelectDisableMpBtn(void *self, int a1, int a2)
        {
            g_songSelectInstance = self;
            reinterpret_cast<void (*)(void *, int, int)>(g_songSelectDisableMpBtn.cave)(self, a1, a2);
            showSongSelectMpButton(self, false);
        }

        void onContinueBadgeClick(int, void *sender)
        {
            if (!g_mainMenuScene)
                return;
            void *menuRoot = *reinterpret_cast<void *const *>(
                static_cast<const char *>(g_mainMenuScene) + 0x328);
            void *worldBtn = menuRoot ? childByName(menuRoot, "worldButton") : nullptr;
            void *contNode = worldBtn ? childByName(worldBtn, "continue_node") : nullptr;
            struct FakeContinueClickFn
            {
                void *vtable;
                void *scene;
                void *contNode;
                void *contBtn;
            } fakeFn{nullptr, g_mainMenuScene, contNode, sender};
            int touchType = 2;
            reinterpret_cast<void (*)(void *, void *, const int *)>(
                g_base + OFF_MainMenuScene_onContinueClick)(&fakeFn, sender, &touchType);
        }

        void onFakeLoginClick(int, void *)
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
            potentialRefreshGate();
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
    } // namespace

    void updateMainMenuModeButtons(void *scene)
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
            if (void *contNode = childByName(worldBtn, "continue_node"))
            {
                const char *savedMap = getSavedWorldMapId();
                const bool showCont = online && savedMap && savedMap[0] != 0;
                setNodeVisible(contNode, showCont ? 1 : 0);
                if (showCont)
                {
                    if (void *text = childByName(contNode, "text"))
                    {
                        LocalizedGameStr contText = gameLocalize("Continue");
                        reinterpret_cast<void (*)(void *, void *)>(
                            g_base + OFF_LabelSetString)(text, &contText.gs);
                        uint8_t outlineColor[4] = {0x44, 0x44, 0x4B, 0xFF};
                        reinterpret_cast<void (*)(void *, const uint8_t *, int)>(
                            g_base + OFF_LabelSetColor)(text, outlineColor, 2);
                    }
                    if (void *btn = childByName(contNode, "button"))
                    {
                        bindClick(btn, 0, onContinueBadgeClick);
                    }
                }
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
                const int stamina = getFakeUserStamina();
                if (void *staminaCount = childByName(staminaNode, "staminaCount"))
                {
                    char stamBuf[16];
                    snprintf(stamBuf, sizeof(stamBuf), "%d", stamina);
                    setLabel(staminaCount, stamBuf);
                }
                if (void *staminaPip = childByName(staminaNode, "staminaPip"))
                    gameVcall<void (*)(void *, int)>(staminaPip, OFF_VT_SET_OPACITY, stamina > 0 ? 0xFF : 0x64);
                if (void *staminaBg = childByName(staminaNode, "staminaBg"))
                    gameVcall<void (*)(void *, int)>(staminaBg, OFF_VT_SET_OPACITY, stamina > 0 ? 0x7F : 0x3F);
            }
        }
    }

    void installUiHooks()
    {
        g_loggedOutNetworkInit = installTrampoline(
            g_base + OFF_LoggedOutNetwork_init,
            reinterpret_cast<void *>(&onLoggedOutNetworkInit));
#if enableFakeOnlineHook
        g_showNetworkMenu = installTrampoline(
            g_base + OFF_MainMenuScene_showNetworkMenu,
            reinterpret_cast<void *>(&onMainMenuShowNetworkMenu));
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
        g_topBarShowPurchaseMemories = installTrampoline(
            g_base + OFF_TopBar_showPurchaseMemories,
            reinterpret_cast<void *>(&onTopBarShowPurchaseMemories));
        g_topBarPurchaseMemoryPack = installTrampoline(
            g_base + OFF_TopBar_purchaseMemoryPack,
            reinterpret_cast<void *>(&onTopBarPurchaseMemoryPack));
        g_topBarRestorePurchasesClick = installTrampoline(
            g_base + OFF_TopBar_restorePurchasesClick,
            reinterpret_cast<void *>(&onTopBarRestorePurchasesClick));
        g_iapGetFormattedPrice = installTrampoline(
            g_base + OFF_IAPManager_getFormattedPrice,
            reinterpret_cast<void *>(&onGetFormattedPrice));
        g_songSelectInit = installTrampoline(
            g_base + OFF_SongSelect_init,
            reinterpret_cast<void *>(&onSongSelectInit));
        g_songSelectDisableMpBtn = installTrampoline(
            g_base + OFF_SongSelect_disableMpBtn,
            reinterpret_cast<void *>(&onSongSelectDisableMpBtn));
        g_songSelectSceneSetup = installTrampoline(
            g_base + OFF_SongSelect_sceneSetup,
            reinterpret_cast<void *>(&onSongSelectSceneSetupHook));
        g_songSelectSetup_onlineAddr = g_base + OFF_SongSelect_setupCaller + 0x18;
        g_songSelectSetup_offlineAddr = g_base + OFF_SongSelect_setupCaller + 0x44;
        (void)replaceFunction(
            g_base + OFF_SongSelect_setupCaller + 8,
            reinterpret_cast<void *>(&onSongSelectSetupCaller));
        g_mainMenuInit = installTrampoline(
            g_base + OFF_MainMenuScene_init,
            reinterpret_cast<void *>(&onMainMenuInit));
        if (uintptr_t mainEnter = rtti::vmethod("13MainMenuScene", 0x4D8))
        {
            g_mainMenuEnter = installTrampoline(
                mainEnter,
                reinterpret_cast<void *>(&onMainMenuEnter));
        }
        if (uintptr_t omLogout = rtti::vmethod("13OnlineManager", 0x70))
        {
            g_onlineManagerLogout = installTrampoline(
                omLogout,
                reinterpret_cast<void *>(+[](void *self)
                                         {
                                             if (g_inFakeLogout)
                                                 return;
                                             reinterpret_cast<void (*)(void *)>(g_onlineManagerLogout.cave)(self);
                                         }));
        }
#endif
    }
} // namespace fakeonline

void fakeOnlineSetupLoggedOutNetwork(void *root)
{
    if (!root)
        return;

    fakeonline::loadPrefs();

#if enableFakeOnlineHook
    if (void *loginBtn = childByName(root, "login_button"))
    {
        fakeonline::setNodeVisible(loginBtn, 1);
        fakeonline::setNodeEnabled(loginBtn, 1);
        fakeonline::bindClick(loginBtn, 0, &fakeonline::onFakeLoginClick);
    }

    if (void *regBtn = childByName(root, "register_button"))
    {
        fakeonline::setNodeVisible(regBtn, 1);
        fakeonline::setNodeEnabled(regBtn, 1);
        fakeonline::bindClick(regBtn, 0, &fakeonline::onOpenRegisterEnterName);
    }
#else
    if (void *loginBtn = childByName(root, "login_button"))
    {
        fakeonline::setNodeVisible(loginBtn, 0);
        fakeonline::setNodeEnabled(loginBtn, 0);
    }

    if (void *regBtn = childByName(root, "register_button"))
    {
        fakeonline::setNodeVisible(regBtn, 0);
        fakeonline::setNodeEnabled(regBtn, 0);
    }

    if (void *hint = childByName(root, "login_hint"))
        fakeonline::setLabel(hint, " ");

    if (void *warn = childByName(root, "login_hint_warning"))
        fakeonline::setLabel(warn, "shhh... let's not leak our hard work");
#endif
}

void fakeOnlineOnLoggedOutNetworkLoaded(void *root)
{
    fakeonline::g_lastLoggedOutRoot = root;
}
