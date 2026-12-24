// 结算 Sending... / 选曲页左侧排行榜 / 异象在线触发

#include "online/shared.hpp"
#include "../shared.hpp"

#include <algorithm>
#include <cstring>

namespace fakeonline
{
    namespace
    {
        Trampoline g_resultSceneInit;
        Trampoline g_worldResultSceneInit;
        Trampoline g_beyondResultSceneInit;
        Trampoline g_onlineManagerFetchScores;
        Trampoline g_rankingLayerSetSong;
        Trampoline g_rankingLayerOnTabClicked;
        Trampoline g_gameResultCreate;
        Trampoline g_resultSceneSyncClicks[7];
        void *g_lastGameResult = nullptr;
        bool g_inFakeFetchScores = false;

        void *onGameResultCreate(
            int a0, int a1, float f2,
            int a3, int a4, int a5, int a6, int a7, int a8,
            int64_t a9, const GameStr *a10, int a11, int a12,
            void *a13, void *a14, uint8_t a15, int64_t a16, uint8_t a17, void *a18)
        {
            typedef void *(*PFN_GameResultCreate)(
                int, int, float,
                int, int, int, int, int, int,
                int64_t, const GameStr *, int, int,
                void *, void *, uint8_t, int64_t, uint8_t, void *);
            void *gr = reinterpret_cast<PFN_GameResultCreate>(g_gameResultCreate.cave)(
                a0, a1, f2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18);
            if (gr && !g_inFakeFetchScores)
            {
                const uint8_t isCached = *reinterpret_cast<const uint8_t *>(static_cast<const char *>(gr) + 0xB5);
                if (isCached == 0)
                {
                    g_lastGameResult = gr;
                    g_lastResultScene = nullptr;
                }
            }
            return gr;
        }

        void showFakeSendingOnScene(void *scene)
        {
            if (!scene)
                return;
            void *sendingNode = reinterpret_cast<void *(*)()>(g_base + OFF_SendingNode_create)();
            if (!sendingNode)
                return;
            gameVcall<void (*)(void *, int)>(sendingNode, OFF_VT_SET_CASCADE_OPACITY, 1);

            struct Size2
            {
                float w;
                float h;
            } vis{1280.0f, 720.0f};
            callGetVisibleSize(&vis, reinterpret_cast<void *>(g_base + OFF_GetVisibleSize));
            struct Vec2
            {
                float x;
                float y;
            } pos{vis.w - 50.0f, 60.0f};
            gameVcall<void (*)(void *, const Vec2 *)>(sendingNode, OFF_VT_SET_POSITION, &pos);
            gameVcall<void (*)(void *, int)>(sendingNode, OFF_VT_SET_OPACITY, 0);

            if (void *icon = reinterpret_cast<void *(*)(float)>(g_base + OFF_SendingIcon_create)(0.5f))
                gameVcall<void (*)(void *, void *)>(sendingNode, OFF_VT_ADD_CHILD, icon);

            const uintptr_t gmGot = gameManagerGotAddr();
            void *const *gmSlot = gmGot ? *reinterpret_cast<void *const *const *>(gmGot) : nullptr;
            void *gm = gmSlot ? *gmSlot : nullptr;
            void *fontMgr = gm ? *reinterpret_cast<void *const *>(static_cast<const char *>(gm) + 0x18) : nullptr;
            if (fontMgr)
            {
                LocalizedGameStr sendingText = gameLocalize("Sending...");
                const char *txt = gameStrText(&sendingText.gs);
                if (void *label = reinterpret_cast<void *(*)(void *, const char *, int, int, int, int)>(
                        g_base + OFF_FontManager_createLabel)(fontMgr, txt ? txt : "Sending...", 18, 3, 0, 1))
                {
                    Vec2 labelPos{-80.0f, -10.0f};
                    gameVcall<void (*)(void *, const Vec2 *)>(label, OFF_VT_SET_POSITION, &labelPos);
                    gameVcall<void (*)(void *, void *)>(sendingNode, OFF_VT_ADD_CHILD, label);
                }
            }

            gameVcall<void (*)(void *, void *, int)>(scene, OFF_VT_ADD_CHILD_Z, sendingNode, 0x7FFFFFFF);

            void *fadeIn = reinterpret_cast<void *(*)(float)>(g_base + OFF_MakeFadeIn)(0.7f);
            void *delay = reinterpret_cast<void *(*)(float)>(g_base + OFF_MakeDelayTime)(
                0.7f + gameRandomTruncNormal(FAKE_SENDING_DELAY_MU, FAKE_SENDING_DELAY_SIGMA, FAKE_SENDING_DELAY_HALF_RANGE));
            void *fadeOut = reinterpret_cast<void *(*)(float)>(g_base + OFF_MakeFadeOut)(0.7f);
            void *removeSelf = reinterpret_cast<void *(*)(int)>(g_base + OFF_MakeRemoveSelf)(1);
            void *seq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(
                fadeIn, delay, fadeOut, removeSelf, nullptr);
            if (seq)
                gameVcall<void (*)(void *, void *)>(sendingNode, OFF_VT_RUN_ACTION, seq);
        }

        template <Trampoline &Cave>
        bool onExtraResultSceneInit(void *self)
        {
            if (isFakeOnline())
            {
                skillApplyActiveCharStats();
                refreshPreferredSongIfActive();
            }
            void *prevScene = g_lastResultScene;
            g_lastResultScene = self;
            bool ok = reinterpret_cast<bool (*)(void *)>(Cave.cave)(self);
            if (!ok)
                g_lastResultScene = prevScene;
            if (ok && isFakeOnline() && !securityIsNotSaved())
                showFakeSendingOnScene(self);
            return ok;
        }

        bool onResultSceneInit(void *self)
        {
            if (isFakeOnline())
            {
                skillApplyActiveCharStats();
                refreshPreferredSongIfActive();
            }
            void *prevScene = g_lastResultScene;
            g_lastResultScene = self;
            bool ok = reinterpret_cast<bool (*)(void *)>(g_resultSceneInit.cave)(self);
            if (!ok)
                g_lastResultScene = prevScene;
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
                    g_inFakeFetchScores = true;
                    gr = reinterpret_cast<PFN_GameResultCreate>(
                        g_gameResultCreate.cave ? g_gameResultCreate.cave
                                                : (g_base + OFF_GameResult_create))(
                        best.health, best.score, static_cast<float>(best.health),
                        best.shinyPure, best.pure, best.far, best.lost, 0, best.modifier,
                        best.date, songId, diff, 0,
                        g_fakeUser, nullptr, 0, -1, 0, nullptr);
                    g_inFakeFetchScores = false;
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
                refreshPreferredSongIfActive();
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
                refreshPreferredSongIfActive();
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

        template <size_t Index>
        void onNativeResultSyncClick(void *fnObj, void *btnRef, void *btnLabelRef)
        {
            if (isFakeOnline() && fnObj)
            {
                void *scene = *reinterpret_cast<void *const *>(static_cast<const char *>(fnObj) + 0x08);
                void *btn = btnRef ? *reinterpret_cast<void *const *>(btnRef) : nullptr;
                void *btnLabel = btnLabelRef ? *reinterpret_cast<void *const *>(btnLabelRef) : nullptr;
                runFakeSyncOnScene(scene, btn, btnLabel);
                return;
            }
            reinterpret_cast<void (*)(void *, void *, void *)>(
                g_resultSceneSyncClicks[Index].cave)(fnObj, btnRef, btnLabelRef);
        }
    } // namespace

    const void *getLastGameResult()
    {
        return g_lastGameResult;
    }

    bool getPlayResultSnapshot(const char *songId, int diff, PlayResultSnapshot &out)
    {
        out = {};
        const char *res = nullptr;
        if (g_lastResultScene)
        {
            const char *wrapper = *reinterpret_cast<const char *const *>(
                static_cast<const char *>(g_lastResultScene) + 0x2E8);
            if (wrapper)
                res = *reinterpret_cast<const char *const *>(wrapper + 0x18);
        }
        if (!res)
            res = static_cast<const char *>(g_lastGameResult);
        if (!res)
            return false;
        const char *resSid = gameStrText(reinterpret_cast<const GameStr *>(res + 0x38));
        const char *useSid = (resSid && resSid[0]) ? resSid : (songId ? songId : "");
        std::snprintf(out.song_id, sizeof(out.song_id), "%s", useSid);
        out.difficulty = (resSid && resSid[0])
                             ? *reinterpret_cast<const int32_t *>(res + 0x50)
                             : diff;
        const uint8_t isCached = *reinterpret_cast<const uint8_t *>(res + 0xB5);
        out.health = *reinterpret_cast<const int32_t *>(res + 0x0C);
        if (isCached == 0 || out.health <= 0 || out.health > 100)
        {
            const float hf = *reinterpret_cast<const float *>(res + 0x74);
            if (hf >= 0.0f && hf <= 100.0f)
                out.health = static_cast<int32_t>(hf + 0.5f);
        }
        out.score = reinterpret_cast<int (*)(const void *)>(g_base + OFF_GameResult_getScore)(res);
        out.far = *reinterpret_cast<const int32_t *>(res + 0x1C);
        out.clear_type = *reinterpret_cast<const int32_t *>(res + 0x5C);
        if (out.clear_type == 0 &&
            reinterpret_cast<int (*)(const void *)>(g_base + OFF_GameResult_isClear)(res) != 0)
        {
            out.clear_type = 1;
        }
        out.highest_health = *reinterpret_cast<const int32_t *>(res + 0x78);
        out.lowest_health = *reinterpret_cast<const int32_t *>(res + 0x7C);
        out.combo_interval_bonus = *reinterpret_cast<const int32_t *>(res + 0x90);
        out.hp_interval_bonus = *reinterpret_cast<const int32_t *>(res + 0x94);
        out.fever_bonus = *reinterpret_cast<const int32_t *>(res + 0x98);
        out.rank_bonus = *reinterpret_cast<const int32_t *>(res + 0xA0);
        out.maya_gauge = *reinterpret_cast<const int32_t *>(res + 0xA4);
        out.nextstage_bonus = *reinterpret_cast<const uint8_t *>(res + 0xAC);
        out.sp_lp_win_bonus = *reinterpret_cast<const int32_t *>(res + 0xB0);
        out.rating = std::max(0.0, potentialGetPlayRating(out.song_id, out.difficulty, out.score, out.clear_type));
        return true;
    }

    void installResultHooks()
    {
        auto hookIf = [](uintptr_t addr, void *fn) -> Trampoline
        {
            return addr ? installTrampoline(addr, fn) : Trampoline{};
        };
        g_gameResultCreate = installTrampoline(
            g_base + OFF_GameResult_create,
            reinterpret_cast<void *>(&onGameResultCreate));
        g_resultSceneInit = hookIf(
            rtti::vmethod("21NormalGameResultScene", 0x4D8),
            reinterpret_cast<void *>(&onResultSceneInit));
        g_worldResultSceneInit = hookIf(
            rtti::vmethod("20WorldGameResultScene", 0x4D8),
            reinterpret_cast<void *>(&onExtraResultSceneInit<g_worldResultSceneInit>));
        g_beyondResultSceneInit = hookIf(
            rtti::vmethod("21BeyondGameResultScene", 0x4D8),
            reinterpret_cast<void *>(&onExtraResultSceneInit<g_beyondResultSceneInit>));
        g_onlineManagerFetchScores = hookIf(
            rtti::vmethod("13OnlineManager", 0x60),
            reinterpret_cast<void *>(&onOnlineManagerFetchScores));
        g_rankingLayerSetSong = installTrampoline(
            g_base + OFF_RankingLayer_setSong,
            reinterpret_cast<void *>(&onRankingLayerSetSong));
        g_rankingLayerOnTabClicked = installTrampoline(
            g_base + OFF_RankingLayer_onTabClicked,
            reinterpret_cast<void *>(&onRankingLayerOnTabClicked));
        static constexpr const char *kResultSyncClasses[7] = {
            "21NormalGameResultScene4initEv",
            "23LinkPlayGameResultScene4initEv",
            "31ParallelLinkPlayGameResultScene4initEv",
            "23BreachedGameResultScene4initEv",
            "20WorldGameResultScene4initEv",
            "23ParallelGameResultScene4initEv",
            "21BeyondGameResultScene4initEv",
        };
        static void (*const kResultSyncHandlers[7])(void *, void *, void *) = {
            &onNativeResultSyncClick<0>,
            &onNativeResultSyncClick<1>,
            &onNativeResultSyncClick<2>,
            &onNativeResultSyncClick<3>,
            &onNativeResultSyncClick<4>,
            &onNativeResultSyncClick<5>,
            &onNativeResultSyncClick<6>,
        };
        for (size_t i = 0; i < 7; ++i)
        {
            g_resultSceneSyncClicks[i] = hookIf(
                rtti::stdFunc(kResultSyncClasses[i], "6ButtonEPNS7_4TextE"),
                reinterpret_cast<void *>(kResultSyncHandlers[i]));
        }
    }

    namespace anomaly
    {
        namespace
        {
            Trampoline g_tempestUpdate;
            Trampoline g_singularityInit;
            Trampoline g_grievousUpdate;
            Trampoline g_fractureUpdate;

            void onTempestissimoUpdate(void *self, void *gameScene)
            {
                ScopedOnlineSpoof spoof(OnlineSpoofOptions{false, false, false, false, false});
                reinterpret_cast<void (*)(void *, void *)>(g_tempestUpdate.cave)(self, gameScene);
            }

            bool onSingularityInit(void *self)
            {
                ScopedOnlineSpoof spoof(OnlineSpoofOptions{true, false, false, false, false});
                return reinterpret_cast<bool (*)(void *)>(g_singularityInit.cave)(self);
            }

            void onGrievousLadyUpdate(void *self, void *gameScene)
            {
                ScopedOnlineSpoof spoof(OnlineSpoofOptions{false, false, false, false, false});
                reinterpret_cast<void (*)(void *, void *)>(g_grievousUpdate.cave)(self, gameScene);
            }

            void onFractureRayUpdate(void *self, void *gameScene)
            {
                ScopedOnlineSpoof spoof(OnlineSpoofOptions{false, false, false, false, false});
                reinterpret_cast<void (*)(void *, void *)>(g_fractureUpdate.cave)(self, gameScene);
            }
        } // namespace

        void installHooks()
        {
            g_tempestUpdate = installTrampoline(
                g_base + OFF_Anomaly_Tempestissimo_update,
                reinterpret_cast<void *>(&onTempestissimoUpdate));
            if (uintptr_t singInit = rtti::vmethod("32SpecialSceneSingularityChallenge", 0x4D8))
            {
                g_singularityInit = installTrampoline(
                    singInit,
                    reinterpret_cast<void *>(&onSingularityInit));
            }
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
