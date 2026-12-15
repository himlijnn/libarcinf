// 结算 Sending... / 选曲页左侧排行榜 / 异象在线触发

#include "fakeonline/shared.hpp"

#include <cstring>

namespace fakeonline
{
    namespace
    {
        Trampoline g_resultSceneInit;
        Trampoline g_onlineManagerFetchScores;
        Trampoline g_rankingLayerSetSong;
        Trampoline g_rankingLayerOnTabClicked;

        bool onResultSceneInit(void *self)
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

        int64_t onOnlineManagerFetchScores(
            void *self, const GameStr *songId, int diff, int fetchType, const void *cbFn, int a5)
        {
            static int64_t s_fakeReqId = 1;
            loadPrefs();
            if (isFakeOnline() && cbFn)
            {
                prepareFakeOnlineUser();
                syncFakeUserCharacter(nullptr, true);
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

        uintptr_t onRankingLayerSetSong(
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
                syncFakeUserCharacter(origUser, true);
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

        void onRankingLayerOnTabClicked(void *fnObj)
        {
            loadPrefs();
            void **userSlot = onlineUserSlot();
            void *origUser = userSlot ? *userSlot : nullptr;
            bool swapped = false;
            if (userSlot && isFakeOnline())
            {
                prepareFakeOnlineUser();
                syncFakeUserCharacter(origUser, true);
                *userSlot = g_fakeUser;
                swapped = true;
            }
            reinterpret_cast<void (*)(void *)>(g_rankingLayerOnTabClicked.cave)(fnObj);
            if (isFakeOnline() && fnObj)
            {
                void *rankingLayer = *reinterpret_cast<void *const *>(static_cast<const char *>(fnObj) + 0x08);
                if (rankingLayer)
                {
                    int state = *reinterpret_cast<const int *>(static_cast<const char *>(rankingLayer) + 0x3F4);
                    static const char *const kScTypes[4] = {"global", "rank", "friend", "none"};
                    if (state >= 0 && state < 4)
                        gameSetString("on_sc_type", kScTypes[state]);
                }
            }
            if (swapped)
                *userSlot = origUser;
        }
        void syncClickDisable(void *self, void *, void *)
        {
            auto *f = static_cast<ClickFuncImpl *>(self);
            if (!f)
                return;
            void *btn = reinterpret_cast<void *>(f->fn);
            void *btnLabel = reinterpret_cast<void *>(static_cast<uintptr_t>(f->pad));
            runFakeSyncOnScene(g_lastResultScene, btn, btnLabel);
        }
    } // namespace

    void installResultHooks()
    {
        g_resultSceneInit = installTrampoline(
            g_base + OFF_ResultScene_init,
            reinterpret_cast<void *>(&onResultSceneInit));
        g_onlineManagerFetchScores = installTrampoline(
            g_base + OFF_OnlineManager_fetchScores,
            reinterpret_cast<void *>(&onOnlineManagerFetchScores));
        g_rankingLayerSetSong = installTrampoline(
            g_base + OFF_RankingLayer_setSong,
            reinterpret_cast<void *>(&onRankingLayerSetSong));
        g_rankingLayerOnTabClicked = installTrampoline(
            g_base + OFF_RankingLayer_onTabClicked,
            reinterpret_cast<void *>(&onRankingLayerOnTabClicked));
    }

    namespace anomaly
    {
        namespace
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

            void onTempestissimoUpdate(void *self, void *gameScene)
            {
                ScopedOnlineSpoof spoof(false);
                reinterpret_cast<void (*)(void *, void *)>(g_tempestUpdate.cave)(self, gameScene);
            }

            bool onSingularityInit(void *self)
            {
                ScopedOnlineSpoof spoof(true);
                return reinterpret_cast<bool (*)(void *)>(g_singularityInit.cave)(self);
            }

            void onGrievousLadyUpdate(void *self, void *gameScene)
            {
                ScopedOnlineSpoof spoof(false);
                reinterpret_cast<void (*)(void *, void *)>(g_grievousUpdate.cave)(self, gameScene);
            }

            void onFractureRayUpdate(void *self, void *gameScene)
            {
                ScopedOnlineSpoof spoof(false);
                reinterpret_cast<void (*)(void *, void *)>(g_fractureUpdate.cave)(self, gameScene);
            }
        } // namespace

        void installHooks()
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
} // namespace fakeonline

void fakeOnlineOnTopBarInit(void *topBar, const void *title, int a2, int a3, int a4, void *delegate, int a6)
{
    fakeonline::loadPrefs();
    if (!topBar || !fakeonline::isFakeOnline())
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
        reinterpret_cast<void *>(&fakeonline::clickNoop),
        reinterpret_cast<void *>(&fakeonline::clickNoop),
        reinterpret_cast<void *>(&fakeonline::clickCloneAlloc),
        reinterpret_cast<void *>(&fakeonline::clickCloneInto),
        reinterpret_cast<void *>(&fakeonline::clickNoop),
        reinterpret_cast<void *>(&fakeonline::clickDestroyDealloc),
        reinterpret_cast<void *>(&fakeonline::syncClickDisable),
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
    };
    fakeonline::ClickFunction noopFn{};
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
