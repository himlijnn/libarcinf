// 名片（ProfileCard）、UserCell、顶栏（TopBar）与预设抽屉

#include "online/shared.hpp"
#include "../shared.hpp"

#include <cstdio>
#include <cstring>

namespace fakeonline
{
    namespace
    {
        Trampoline g_profileCardInit;
        Trampoline g_profileCardSetupUser;
        Trampoline g_profileCardOpenBannerSelect;
        Trampoline g_profileCardOnBannerSelected;
        Trampoline g_profileSaveOptions;
        Trampoline g_userCellInit;
        Trampoline g_userCellSetUser;
        Trampoline g_topBarUpdateUser;
        Trampoline g_topBarUpdateCurrencies;
        Trampoline g_topBarHasPresets;
        Trampoline g_topBarOpenPresetsDrawer;
        Trampoline g_topBarOnPresetSlotClick;
        Trampoline g_topBarSelectPresetChar;

        void onProfileSaveOptions(void *self)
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

        bool onProfileCardInit(void *self, void *user, int isSelf, void *cb)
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
                    syncFakeUserCharacter(user ? user : origUser, true);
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
                    if (isSelf && isFakeOnline())
                    {
                        if (void *nExpand = childByName(root, "n_expand_internal"))
                            setNodeVisible(nExpand, 1);
                    }
                    else if (isSelf && !isFakeOnline())
                    {
                        if (void *nExpand = childByName(root, "n_expand_internal"))
                            setNodeVisible(nExpand, 0);
                    }
                }
            }
            return ok;
        }

        void onProfileCardSetupUser(void *self, void *user)
        {
            loadPrefs();
            void **userSlot = onlineUserSlot();
            void *origUser = userSlot ? *userSlot : nullptr;
            bool swappedUser = false;
            if (isFakeOnline())
            {
                syncFakeUserCharacter(user ? user : origUser, true);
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

        void onProfileCardOpenBannerSelect(void *fnObj, void *senderRef, const int *touchType)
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

        void onProfileCardBannerSelected(void *self, const GameStr *bannerId)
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

        bool onUserCellInit(void *self, void *user, int kind, void *a3, void *a4, void *a5, void *a6, void *a7, uint64_t s0, uint64_t s1)
        {
            loadPrefs();
            const bool isWorldStepCell = isInWorldMode() && (kind == 3);
            const bool isTopBarCell = !isWorldStepCell && (kind == 2 || kind == 3);
            if (isFakeOnline() && (isTopBarCell || isWorldStepCell))
            {
                if (isTopBarCell && kind == 3)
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

        void onUserCellSetUser(void *self, void *user, int a2, int a3, int a4)
        {
            loadPrefs();
            bool isTopBarCell = false;
            bool isWorldStepCell = false;
            if (isFakeOnline() && self)
            {
                int kind = *reinterpret_cast<int *>(static_cast<char *>(self) + 0x4A0);
                isWorldStepCell = isInWorldMode() && (kind == 3);
                isTopBarCell = !isWorldStepCell && (kind == 2 || kind == 3);
                if (isTopBarCell || isWorldStepCell)
                {
                    if (isTopBarCell && kind == 3)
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

        int onGetUserMemories()
        {
            loadPrefs();
            if (isFakeOnline())
                return getFakeUserMemories();
            auto *loggedInPtr = reinterpret_cast<uint8_t *>(onlineSubSlot(0x124));
            if (!loggedInPtr || *loggedInPtr == 0)
                return 0;
            auto *memoriesPtr = reinterpret_cast<int32_t *>(onlineSubSlot(0x12C));
            return memoriesPtr ? *memoriesPtr : 0;
        }

        void onTopBarUpdateUser(void *topBar)
        {
            g_lastTopBar = topBar;
            reinterpret_cast<void (*)(void *)>(g_topBarUpdateUser.cave)(topBar);
            loadPrefs();
            if (topBar)
            {
                void *root = *reinterpret_cast<void **>(static_cast<char *>(topBar) + 0x2B8);
                if (root && isFakeOnline())
                {
                    setNodeVisible(childByName(root, "statusBg"), 0);
                    setNodeVisible(childByName(root, "statusLabel"), 0);
                }
                reinterpret_cast<void (*)(void *, int)>(g_base + OFF_TopBar_updateCurrencies)(topBar, 0);
            }
        }

        void onTopBarUpdateCurrencies(void *topBar, int animated)
        {
            g_lastTopBar = topBar;
            loadPrefs();
            if (isFakeOnline())
            {
                auto *loggedInPtr = reinterpret_cast<uint8_t *>(onlineSubSlot(0x124));
                auto *offlinePtr = reinterpret_cast<uint8_t *>(onlineSubSlot(0x125));
                auto *memoriesPtr = reinterpret_cast<int32_t *>(onlineSubSlot(0x12C));
                void **acctSlot = onlineSubSlot(0xC8);
                uint8_t origLoggedIn = loggedInPtr ? *loggedInPtr : 0;
                uint8_t origOffline = offlinePtr ? *offlinePtr : 0;
                int32_t origMemories = memoriesPtr ? *memoriesPtr : 0;
                void *origAcct = acctSlot ? *acctSlot : nullptr;
                if (loggedInPtr)
                    *loggedInPtr = 1;
                if (offlinePtr)
                    *offlinePtr = 0;
                if (memoriesPtr)
                    *memoriesPtr = getFakeUserMemories();
                if (acctSlot && *acctSlot == nullptr)
                {
                    memset(g_fakeAccount, 0, sizeof(g_fakeAccount));
                    g_fakeAccount[0x10] = g_profileShowPtt ? 0 : 1;
                    *acctSlot = g_fakeAccount;
                }
                reinterpret_cast<void (*)(void *, int)>(g_topBarUpdateCurrencies.cave)(topBar, animated);
                if (acctSlot)
                    *acctSlot = origAcct;
                if (memoriesPtr)
                    *memoriesPtr = origMemories;
                if (offlinePtr)
                    *offlinePtr = origOffline;
                if (loggedInPtr)
                    *loggedInPtr = origLoggedIn;
                return;
            }
            reinterpret_cast<void (*)(void *, int)>(g_topBarUpdateCurrencies.cave)(topBar, animated);
        }

    } // namespace

    void installProfileHooks()
    {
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
        patchWord(g_base + OFF_ProfileCard_skipSaveLoading, 0x14000008); // b +0x20 跳过 LoadingLayer
        g_profileSaveOptions = installTrampoline(
            g_base + OFF_ProfileCard_saveOptions,
            reinterpret_cast<void *>(&onProfileSaveOptions));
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
        (void)replaceFunction(
            g_base + OFF_User_getMemories,
            reinterpret_cast<void *>(&onGetUserMemories));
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
    }
} // namespace fakeonline

void fakeOnlineApplyToUserCell(void *self, void *root)
{
#if enableFakeOnlineHook
    if (!root)
        return;
    if (self)
    {
        int kind = *reinterpret_cast<int *>(static_cast<char *>(self) + 0x4A0);
        if (kind != 2 && kind != 3)
            return;
        if (fakeonline::isInWorldMode() && kind == 3)
            return;
    }

    fakeonline::loadPrefs();
    fakeonline::g_lastUserRoot = root;

    if (fakeonline::isFakeOnline())
    {
        if (void *nameNode = childByName(root, "username"))
        {
            fakeonline::setLabel(nameNode, fakeonline::displayUsername());
            fakeonline::setNodeVisible(nameNode, 1);
        }
    }
#else
    (void)self;
    (void)root;
#endif
}
