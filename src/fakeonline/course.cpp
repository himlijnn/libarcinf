// 段位挑战（Course Mode）：主菜单入口 / course/me / score/token/course / 通关本地持久化

#include "fakeonline/shared.hpp"

#include <cstdio>
#include <cstring>
#include <string>

namespace fakeonline
{
    namespace
    {
        Trampoline g_mainMenuCourseClick;
        Trampoline g_mainMenuCourseBtnLambda;
        Trampoline g_courseSelectInit;
        Trampoline g_courseMeCb;
        Trampoline g_startCourse;
        Trampoline g_courseTokenCb;
        Trampoline g_scoreSongCb;
        Trampoline g_purchaseStaminaFragCb;
        Trampoline g_purchaseStaminaCb;
        Trampoline g_resultsCourseInit;
        Trampoline g_resultsCourseSyncClick;

        char g_activeCourseId[16] = {0};
        char g_pendingCourseRewardId[16] = {0};
        bool g_pendingCourseConsumeStamina = false;
        bool g_pendingCourseUseBypass = false;

        struct SavedCourseOnlineState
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
            void **userSlot = nullptr;
            void *origUser = nullptr;
            void **acctSlot = nullptr;
            void *origAcct = nullptr;
            bool valid = false;
        };

        SavedCourseOnlineState g_savedCourseState;
        int g_courseSpoofDepth = 0;
        bool g_courseModeSpoofActive = false;
        bool g_inCourseMode = false;

        void syncCourseEffectsState(bool suppress)
        {
#if enableSecurityHook
            if (suppress)
            {
                autoplayApply(0);
                securityApply(0);
            }
            else
            {
                autoplayApply(settingsIsAutoPlay());
                securityApply(0);
            }
#else
            (void)suppress;
#endif
        }

        void saveCourseOnlineState()
        {
            if (g_savedCourseState.valid)
                return;
            g_savedCourseState.loggedInPtr = reinterpret_cast<uint8_t *>(onlineSubSlot(0x124));
            if (g_savedCourseState.loggedInPtr)
                g_savedCourseState.origLoggedIn = *g_savedCourseState.loggedInPtr;
            g_savedCourseState.offlinePtr = reinterpret_cast<uint8_t *>(onlineSubSlot(0x125));
            if (g_savedCourseState.offlinePtr)
                g_savedCourseState.origOffline = *g_savedCourseState.offlinePtr;
            g_savedCourseState.staminaIntervalPtr = reinterpret_cast<int32_t *>(onlineSubSlot(0x180));
            if (g_savedCourseState.staminaIntervalPtr)
                g_savedCourseState.origStaminaInterval = *g_savedCourseState.staminaIntervalPtr;
            g_savedCourseState.maxStaminaPtr = reinterpret_cast<int32_t *>(onlineSubSlot(0x184));
            if (g_savedCourseState.maxStaminaPtr)
                g_savedCourseState.origMaxStamina = *g_savedCourseState.maxStaminaPtr;
            g_savedCourseState.nextFragStamTsPtr = reinterpret_cast<int64_t *>(onlineSubSlot(0x1C8));
            if (g_savedCourseState.nextFragStamTsPtr)
                g_savedCourseState.origNextFragStamTs = *g_savedCourseState.nextFragStamTsPtr;
            g_savedCourseState.userSlot = onlineUserSlot();
            if (g_savedCourseState.userSlot)
                g_savedCourseState.origUser = *g_savedCourseState.userSlot;
            g_savedCourseState.acctSlot = onlineSubSlot(0xC8);
            if (g_savedCourseState.acctSlot)
                g_savedCourseState.origAcct = *g_savedCourseState.acctSlot;
            g_savedCourseState.valid = true;
        }

        void applyCourseOnlineSpoof(bool withUser)
        {
            if (g_savedCourseState.loggedInPtr)
                *g_savedCourseState.loggedInPtr = 1;
            if (g_savedCourseState.offlinePtr)
                *g_savedCourseState.offlinePtr = 0;
            if (g_savedCourseState.staminaIntervalPtr)
                *g_savedCourseState.staminaIntervalPtr = 1800000;
            if (g_savedCourseState.maxStaminaPtr)
                *g_savedCourseState.maxStaminaPtr = FAKE_INITIAL_STAMINA;
            if (g_savedCourseState.nextFragStamTsPtr)
                *g_savedCourseState.nextFragStamTsPtr = getFakeUserNextFragStamTs();
            if (withUser)
            {
                if (g_savedCourseState.userSlot)
                {
                    prepareFakeOnlineUser();
                    syncFakeUserCharacter(g_savedCourseState.origUser);
                    *g_savedCourseState.userSlot = g_fakeUser;
                }
                if (g_savedCourseState.acctSlot && *g_savedCourseState.acctSlot == nullptr)
                {
                    memset(g_fakeAccount, 0, sizeof(g_fakeAccount));
                    g_fakeAccount[0x10] = g_profileShowPtt ? 0 : 1;
                    *g_savedCourseState.acctSlot = g_fakeAccount;
                }
            }
        }

        void restoreCourseOnlineState()
        {
            if (!g_savedCourseState.valid)
                return;
            if (g_savedCourseState.acctSlot)
                *g_savedCourseState.acctSlot = g_savedCourseState.origAcct;
            if (g_savedCourseState.userSlot)
                *g_savedCourseState.userSlot = g_savedCourseState.origUser;
            if (g_savedCourseState.nextFragStamTsPtr)
                *g_savedCourseState.nextFragStamTsPtr = g_savedCourseState.origNextFragStamTs;
            if (g_savedCourseState.maxStaminaPtr)
                *g_savedCourseState.maxStaminaPtr = g_savedCourseState.origMaxStamina;
            if (g_savedCourseState.staminaIntervalPtr)
                *g_savedCourseState.staminaIntervalPtr = g_savedCourseState.origStaminaInterval;
            if (g_savedCourseState.offlinePtr)
                *g_savedCourseState.offlinePtr = g_savedCourseState.origOffline;
            if (g_savedCourseState.loggedInPtr)
                *g_savedCourseState.loggedInPtr = g_savedCourseState.origLoggedIn;
            g_savedCourseState = SavedCourseOnlineState{};
        }

        class ScopedCourseSpoof
        {
        public:
            explicit ScopedCourseSpoof(bool withUser)
            {
                loadPrefs();
                if (!isFakeOnline())
                    return;
                active_ = true;
                if (g_courseSpoofDepth == 0 && !g_courseModeSpoofActive)
                    saveCourseOnlineState();
                ++g_courseSpoofDepth;
                applyCourseOnlineSpoof(withUser);
            }

            ~ScopedCourseSpoof()
            {
                if (!active_)
                    return;
                --g_courseSpoofDepth;
                if (g_courseSpoofDepth == 0 && !g_courseModeSpoofActive)
                    restoreCourseOnlineState();
            }

        private:
            bool active_ = false;
        };

        bool isCourseCompleted(const char *courseId)
        {
            if (!courseId || !courseId[0])
                return false;
            char key[48];
            snprintf(key, sizeof(key), "%s%sCompleted", PREF_KEY_COURSE_PREFIX, courseId);
            return gameGetBool(key, 0) != 0;
        }

        int getCourseHighScore(const char *courseId)
        {
            if (!courseId || !courseId[0])
                return 0;
            char key[48];
            snprintf(key, sizeof(key), "%s%sScore", PREF_KEY_COURSE_PREFIX, courseId);
            int val = gameGetInt(key, 0);
            return val > 0 ? val : 0;
        }

        int clearTypeRank(int clearType)
        {
            switch (clearType)
            {
            case 3:
                return 5; // Pure Memory
            case 2:
                return 4; // Full Recall
            case 5:
                return 3; // Hard Clear
            case 1:
                return 2; // Normal Clear
            case 4:
                return 1; // Easy Clear
            default:
                return 0; // Track Lost
            }
        }

        int getCourseBestClearType(const char *courseId, bool completed)
        {
            if (!courseId || !courseId[0])
                return -1;
            char key[48];
            snprintf(key, sizeof(key), "%s%sClearType", PREF_KEY_COURSE_PREFIX, courseId);
            int val = gameGetInt(key, -1);
            if (val < 0 && completed)
                return 1;
            return (val >= 0 && val <= 5) ? val : -1;
        }

        int computeCourseClearType(void *const *tracks, size_t trackCount, bool lastCleared)
        {
            if (!tracks || trackCount < 4 || !lastCleared)
                return 0;
            int minCt = 3;
            int minRank = clearTypeRank(minCt);
            for (size_t i = 0; i < 4; ++i)
            {
                void *trackGr = tracks[i];
                if (!trackGr)
                    return 0;
                if (reinterpret_cast<int (*)(void *)>(g_base + OFF_GameResult_isClear)(trackGr) == 0)
                    return 0;
                int pure = *reinterpret_cast<const int *>(static_cast<const char *>(trackGr) + 0x18);
                int far = *reinterpret_cast<const int *>(static_cast<const char *>(trackGr) + 0x1C);
                int lost = *reinterpret_cast<const int *>(static_cast<const char *>(trackGr) + 0x20);
                int ct = *reinterpret_cast<const int *>(static_cast<const char *>(trackGr) + 0x5C);
                if (pure > 0 && far == 0 && lost == 0)
                    ct = 3;
                else if (pure > 0 && lost == 0 && ct != 3)
                    ct = 2;
                else if (ct <= 0 || ct > 5)
                    ct = 1;
                int rank = clearTypeRank(ct);
                if (rank < minRank)
                {
                    minRank = rank;
                    minCt = ct;
                }
            }
            return minCt;
        }

        void saveCourseResult(const char *courseId, int score, bool completed, int clearType)
        {
            if (!courseId || !courseId[0])
                return;
            if (completed)
            {
                char doneKey[48];
                snprintf(doneKey, sizeof(doneKey), "%s%sCompleted", PREF_KEY_COURSE_PREFIX, courseId);
                gameSetBool(doneKey, 1);
            }

            int prevScore = getCourseHighScore(courseId);
            if (score > prevScore)
            {
                char scoreKey[48];
                snprintf(scoreKey, sizeof(scoreKey), "%s%sScore", PREF_KEY_COURSE_PREFIX, courseId);
                gameSetInt(scoreKey, score);
            }

            char clearKey[48];
            snprintf(clearKey, sizeof(clearKey), "%s%sClearType", PREF_KEY_COURSE_PREFIX, courseId);
            int prevClear = gameGetInt(clearKey, -1);
            if (prevClear < 0 || clearTypeRank(clearType) > clearTypeRank(prevClear))
                gameSetInt(clearKey, clearType);
        }

        void buildCourseRewardsJson(const char *courseId, std::string &out)
        {
            out = "[";
            if (!courseId || !courseId[0])
            {
                out += "]";
                return;
            }
            const CourseDef *def = nullptr;
            for (int i = 0; i < kCourseDefCount; ++i)
            {
                if (strcmp(kCourseDefs[i].courseId, courseId) == 0)
                {
                    def = &kCourseDefs[i];
                    break;
                }
            }
            if (!def)
            {
                out += "]";
                return;
            }
            char buf[256];
            bool first = true;
            if (def->rewardFragments > 0)
            {
                snprintf(buf, sizeof(buf), "{\"type\":\"fragment\",\"id\":\"\",\"amount\":%d}", def->rewardFragments);
                out += buf;
                first = false;
            }
            if (def->rewardEtherDrops > 0)
            {
                if (!first)
                    out += ',';
                snprintf(buf, sizeof(buf), "{\"type\":\"core\",\"id\":\"core_generic\",\"amount\":%d}", def->rewardEtherDrops);
                out += buf;
                first = false;
            }
            if (def->rewardBanner && def->rewardBanner[0])
            {
                if (!first)
                    out += ',';
                snprintf(buf, sizeof(buf), "{\"type\":\"course_banner\",\"id\":\"%s\",\"amount\":1}", def->rewardBanner);
                out += buf;
            }
            out += "]";
        }

        void appendJsonEscaped(std::string &out, const char *s)
        {
            if (!s)
                return;
            for (const unsigned char *p = reinterpret_cast<const unsigned char *>(s); *p; ++p)
            {
                if (*p == '"' || *p == '\\')
                    out += '\\';
                out += static_cast<char>(*p);
            }
        }

        void buildCourseMeJson(std::string &out)
        {
            out.reserve(8192);
            out = "{\"success\":true,\"value\":{\"courses\":[";
            char buf[512];
            for (int i = 0; i < kCourseDefCount; ++i)
            {
                const CourseDef &c = kCourseDefs[i];
                const bool completed = isCourseCompleted(c.courseId);
                const int bestClearType = getCourseBestClearType(c.courseId, completed);
                const int highScore = getCourseHighScore(c.courseId);
                if (i > 0)
                    out += ',';

                LocalizedGameStr courseNameLoc = gameLocalize(c.courseName);
                const char *courseName = gameStrText(&courseNameLoc.gs);

                out += "{\"course_id\":\"";
                appendJsonEscaped(out, c.courseId);
                out += "\",\"course_name\":\"";
                appendJsonEscaped(out, (courseName && courseName[0]) ? courseName : c.courseName);
                out += "\",\"dan_name\":\"";
                appendJsonEscaped(out, c.danName);
                out += "\",";

                snprintf(buf, sizeof(buf),
                         "\"style\":%d,\"gauge_requirement\":\"default\","
                         "\"flag_as_hidden_when_requirements_not_met\":false,"
                         "\"is_bypass_purchases_allowed\":false,"
                         "\"can_start\":true,\"is_completed\":%s,\"best_clear_type\":%d,"
                         "\"high_score\":%d,\"songs\":[",
                         i + 1,
                         completed ? "true" : "false",
                         bestClearType,
                         highScore);
                out += buf;

                for (int s = 0; s < 4; ++s)
                {
                    if (s > 0)
                        out += ',';
                    snprintf(buf, sizeof(buf),
                             "{\"id\":\"%s\",\"difficulty\":%d,\"flag_as_hidden\":false,"
                             "\"requirement_not_met_hidden\":false}",
                             c.songs[s].songId, c.songs[s].difficulty);
                    out += buf;
                }

                out += "],\"requirements\":[],\"rewards\":[";
                if (c.rewardFragments > 0)
                {
                    snprintf(buf, sizeof(buf), "\"fragment%d\",", c.rewardFragments);
                    out += buf;
                }
                if (c.rewardEtherDrops > 0)
                {
                    snprintf(buf, sizeof(buf), "\"core_generic_%d\",", c.rewardEtherDrops);
                    out += buf;
                }
                snprintf(buf, sizeof(buf), "\"%s\"]}", c.rewardBanner);
                out += buf;
            }

            snprintf(buf, sizeof(buf),
                     "],\"stamina\":%d,\"max_stamina\":%d,\"stamina_cost\":%d,"
                     "\"course_skip_purchase_ticket\":%d,\"course_banners\":[",
                     getFakeUserStamina(), FAKE_INITIAL_STAMINA, 4,
                     getFakeCourseBypassTicket());
            out += buf;
            bool firstBanner = true;
            for (int i = 0; i < kCourseDefCount; ++i)
            {
                if (!isCourseCompleted(kCourseDefs[i].courseId))
                    continue;
                if (!firstBanner)
                    out += ',';
                firstBanner = false;
                out += '"';
                out += kCourseDefs[i].rewardBanner;
                out += '"';
            }
            out += "]}}";
        }

        template <typename Fn>
        void callWithFakeHttpJson(void *resp, const char *json, size_t len, Fn &&fn)
        {
            if (!resp || !json)
            {
                fn();
                return;
            }
            auto *base = static_cast<char *>(resp);
            auto *beginSlot = reinterpret_cast<const char **>(base + 0x20);
            auto *endSlot = reinterpret_cast<const char **>(base + 0x28);
            auto *codeSlot = reinterpret_cast<int64_t *>(base + 0x50);

            if (*codeSlot == 200)
            {
                fn();
                return;
            }

            const char *origBegin = *beginSlot;
            const char *origEnd = *endSlot;
            int64_t origCode = *codeSlot;

            *beginSlot = json;
            *endSlot = json + len;
            *codeSlot = 200;

            fn();

            *beginSlot = origBegin;
            *endSlot = origEnd;
            *codeSlot = origCode;
        }

        void onMainMenuCourseClick(void *fnObj, void *senderRef, const int *touchType)
        {
            ScopedCourseSpoof spoof(true);
            reinterpret_cast<void (*)(void *, void *, const int *)>(
                g_mainMenuCourseClick.cave)(fnObj, senderRef, touchType);
        }

        void onMainMenuCourseBtnLambda(void *fnObj, void *senderRef, const int *touchType)
        {
            ScopedCourseSpoof spoof(true);
            reinterpret_cast<void (*)(void *, void *, const int *)>(
                g_mainMenuCourseBtnLambda.cave)(fnObj, senderRef, touchType);
        }

        bool onCourseSelectInit(void *self)
        {
            loadPrefs();
            g_inCourseMode = true;
            syncCourseEffectsState(true);
            if (isFakeOnline())
            {
                if (g_courseSpoofDepth == 0 && !g_courseModeSpoofActive)
                    saveCourseOnlineState();
                g_courseModeSpoofActive = true;
                applyCourseOnlineSpoof(true);
            }
            ScopedCourseSpoof spoof(true);
            return reinterpret_cast<bool (*)(void *)>(g_courseSelectInit.cave)(self);
        }

        void onCourseMeCb(void *fnObj, void *client, void *const *respRef)
        {
            if (isFakeOnline() && respRef && *respRef)
            {
                ScopedCourseSpoof spoof(true);
                std::string json;
                buildCourseMeJson(json);
                callWithFakeHttpJson(*respRef, json.data(), json.size(), [&]()
                                     { reinterpret_cast<void (*)(void *, void *, void *const *)>(
                                           g_courseMeCb.cave)(fnObj, client, respRef); });
                return;
            }
            reinterpret_cast<void (*)(void *, void *, void *const *)>(
                g_courseMeCb.cave)(fnObj, client, respRef);
        }

        void onStartCourse(void *self, const GameStr *courseId, void *a2, void *a3, int useBypass, const void *cbFn)
        {
            loadPrefs();
            g_inCourseMode = true;
            syncCourseEffectsState(true);
            g_pendingCourseRewardId[0] = 0;
            if (isFakeOnline() && courseId)
            {
                const char *cid = gameStrText(courseId);
                if (cid && cid[0])
                    snprintf(g_activeCourseId, sizeof(g_activeCourseId), "%s", cid);
                const char *tokenText = a3 ? gameStrText(reinterpret_cast<const GameStr *>(a3)) : "";
                const bool isNewCourse = (!tokenText || tokenText[0] == 0);
                g_pendingCourseConsumeStamina = isNewCourse && (useBypass == 0);
                g_pendingCourseUseBypass = isNewCourse && (useBypass != 0);
            }
            ScopedCourseSpoof spoof(true);
            reinterpret_cast<void (*)(void *, const GameStr *, void *, void *, int, const void *)>(
                g_startCourse.cave)(self, courseId, a2, a3, useBypass, cbFn);
        }

        void onCourseTokenCb(void *fnObj, void *client, void *const *respRef)
        {
            if (isFakeOnline() && respRef && *respRef)
            {
                if (g_pendingCourseConsumeStamina)
                {
                    consumeFakeUserStamina(4);
                    g_pendingCourseConsumeStamina = false;
                }
                if (g_pendingCourseUseBypass)
                {
                    consumeFakeCourseBypassTicket(1);
                    g_pendingCourseUseBypass = false;
                }
                ScopedCourseSpoof spoof(true);
                char tokenJson[256];
                int len = snprintf(
                    tokenJson, sizeof(tokenJson),
                    "{\"success\":true,\"value\":{\"token\":\"fake_course_token\","
                    "\"status\":\"created\",\"rewards\":[],\"stamina\":%d,\"max_stamina_ts\":%lld}}",
                    getFakeUserStamina(), static_cast<long long>(getFakeUserMaxStaminaTs()));
                callWithFakeHttpJson(*respRef, tokenJson, static_cast<size_t>(len), [&]()
                                     { reinterpret_cast<void (*)(void *, void *, void *const *)>(
                                           g_courseTokenCb.cave)(fnObj, client, respRef); });
                return;
            }
            reinterpret_cast<void (*)(void *, void *, void *const *)>(
                g_courseTokenCb.cave)(fnObj, client, respRef);
        }

        void onScoreSongCb(void *ctx, void *resp, void *const *respRef)
        {
            void *targetResp = resp ? resp : (respRef ? *respRef : nullptr);
            if (isFakeOnline() && targetResp)
            {
                ScopedCourseSpoof spoof(true);
                const int newPtt = potentialRefreshX1000();
                potentialSetShownPtt(newPtt);
                std::string rewardsJson = "[]";
                if (g_inCourseMode && g_pendingCourseRewardId[0] != 0)
                {
                    buildCourseRewardsJson(g_pendingCourseRewardId, rewardsJson);
                    g_pendingCourseRewardId[0] = 0;
                }
                std::string json;
                json.reserve(256 + rewardsJson.size());
                char head[96];
                snprintf(head, sizeof(head), "{\"success\":true,\"value\":{\"user_rating\":%d,\"rewards\":", newPtt);
                json = head;
                json += rewardsJson;
                json += ",\"cores\":[]}}";
                callWithFakeHttpJson(targetResp, json.data(), json.size(), [&]()
                                     { reinterpret_cast<void (*)(void *, void *, void *const *)>(
                                           g_scoreSongCb.cave)(ctx, resp, respRef); });
                return;
            }
            reinterpret_cast<void (*)(void *, void *, void *const *)>(
                g_scoreSongCb.cave)(ctx, resp, respRef);
        }

        void *g_courseSendingTarget = nullptr;

        void proxyAddChild(void *, void *child)
        {
            if (g_courseSendingTarget && child)
                gameVcall<void (*)(void *, void *)>(g_courseSendingTarget, 0x1E8, child);
        }

        void showCourseSending(void *scene)
        {
            if (!scene)
                return;
            static void *proxyVt[0x200 / sizeof(void *)] = {};
            proxyVt[0x1E8 / sizeof(void *)] = reinterpret_cast<void *>(&proxyAddChild);

            uint8_t proxy[0x3E0] = {};
            *reinterpret_cast<void **>(proxy) = proxyVt;
            g_courseSendingTarget = scene;
            reinterpret_cast<void (*)(void *)>(g_base + OFF_ResultScene_showSending)(proxy);
            g_courseSendingTarget = nullptr;

            void *sendingNode = *reinterpret_cast<void *const *>(proxy + 0x3D8);
            if (!sendingNode)
                return;

            void *delay = reinterpret_cast<void *(*)(float)>(g_base + OFF_MakeDelayTime)(
                0.7f + gameRandomTruncNormal(
                           FAKE_SENDING_DELAY_MU, FAKE_SENDING_DELAY_SIGMA, FAKE_SENDING_DELAY_HALF_RANGE));
            void *fadeOut = reinterpret_cast<void *(*)(float)>(g_base + OFF_MakeFadeOut)(0.7f);
            void *removeSelf = reinterpret_cast<void *(*)(int)>(g_base + OFF_MakeRemoveSelf)(1);
            void *seq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(
                delay, fadeOut, removeSelf, nullptr);
            if (seq)
                gameVcall<void (*)(void *, void *)>(sendingNode, OFF_VT_RUN_ACTION, seq);
        }

        bool onResultsCourseSceneInit(void *self)
        {
            g_inCourseMode = true;
            syncCourseEffectsState(true);
            ScopedCourseSpoof spoof(true);
            bool ok = reinterpret_cast<bool (*)(void *)>(g_resultsCourseInit.cave)(self);
            if (ok && self && isFakeOnline())
            {
                if (!securityIsNotSaved())
                    showCourseSending(self);
                void *playState = *reinterpret_cast<void *const *>(static_cast<const char *>(self) + 0x2F0);
                bool allTracksDone = false;
                int totalScore = 0;
                void *const *tracksBegin = nullptr;
                size_t trackCount = 0;
                if (playState)
                {
                    if (g_activeCourseId[0] == 0)
                    {
                        const auto *cidGs = reinterpret_cast<const GameStr *>(
                            static_cast<const char *>(playState) + 0x10);
                        const char *cid = gameStrText(cidGs);
                        if (cid && cid[0])
                            snprintf(g_activeCourseId, sizeof(g_activeCourseId), "%s", cid);
                    }
                    tracksBegin = *reinterpret_cast<void *const *const *>(
                        static_cast<const char *>(playState) + 0xA0);
                    auto *const *tracksEnd = *reinterpret_cast<void *const *const *>(
                        static_cast<const char *>(playState) + 0xA8);
                    trackCount = (tracksBegin && tracksEnd && tracksEnd >= tracksBegin)
                                     ? static_cast<size_t>(tracksEnd - tracksBegin)
                                     : 0;
                    allTracksDone = (trackCount >= 4);
                    for (size_t i = 0; i < trackCount; ++i)
                    {
                        if (tracksBegin[i])
                            totalScore += reinterpret_cast<int (*)(void *)>(
                                g_base + OFF_GameResult_getScore)(tracksBegin[i]);
                    }
                }
                void *gr = *reinterpret_cast<void *const *>(static_cast<const char *>(self) + 0x2E8);
                if (gr)
                {
                    bool cleared = reinterpret_cast<int (*)(void *)>(
                                       g_base + OFF_GameResult_isClear)(gr) != 0;
                    uint8_t notSaved = *reinterpret_cast<const uint8_t *>(static_cast<const char *>(gr) + 0xB4);
                    if (notSaved != 0)
                    {
                        int isMidwayClear = (!allTracksDone && cleared) ? 1 : 0;
                        int isCourseEnd = isMidwayClear ^ 1;
                        reinterpret_cast<void (*)(void *, int, int)>(
                            g_base + OFF_ResultsCourseScene_showContinue)(self, isCourseEnd, isMidwayClear);
                    }
                    bool courseEnded = allTracksDone || !cleared;
                    if (courseEnded && g_activeCourseId[0] != 0)
                    {
                        bool wasCompleted = isCourseCompleted(g_activeCourseId);
                        int runClearType = computeCourseClearType(tracksBegin, trackCount, cleared);
                        bool runCompleted = (allTracksDone && cleared && runClearType > 0);
                        saveCourseResult(g_activeCourseId, totalScore, runCompleted, runClearType);
                        if (runCompleted && !wasCompleted)
                            snprintf(g_pendingCourseRewardId, sizeof(g_pendingCourseRewardId), "%s", g_activeCourseId);
                    }
                }
            }
            return ok;
        }

        void onPurchaseStaminaFragCb(void *ctx, void *client, void *const *respRef)
        {
            if (isFakeOnline() && respRef && *respRef)
            {
                ScopedCourseSpoof spoof(true);
                int64_t nowMs = getFakeNowEpochMs();
                int64_t nextFragTs = getFakeUserNextFragStamTs();
                if (nextFragTs <= nowMs)
                {
                    addFakeUserStamina(6);
                    nextFragTs = nowMs + 23LL * 3600000LL;
                    setFakeUserNextFragStamTs(nextFragTs);
                }
                char json[256];
                int len = snprintf(
                    json, sizeof(json),
                    "{\"success\":true,\"value\":{\"user_id\":1000001,\"stamina\":%d,"
                    "\"max_stamina_ts\":%lld,\"next_fragstam_ts\":%lld,\"world_mode_locked_end_ts\":-1}}",
                    getFakeUserStamina(),
                    static_cast<long long>(getFakeUserMaxStaminaTs()),
                    static_cast<long long>(nextFragTs));
                callWithFakeHttpJson(*respRef, json, static_cast<size_t>(len), [&]()
                                     { reinterpret_cast<void (*)(void *, void *, void *const *)>(
                                           g_purchaseStaminaFragCb.cave)(ctx, client, respRef); });
                return;
            }
            reinterpret_cast<void (*)(void *, void *, void *const *)>(
                g_purchaseStaminaFragCb.cave)(ctx, client, respRef);
        }

        void onPurchaseStaminaCb(void *ctx, void *client, void *const *respRef)
        {
            if (isFakeOnline() && respRef && *respRef)
            {
                ScopedCourseSpoof spoof(true);
                constexpr int kMemoriesStaminaCost = 50;
                char json[256];
                int len = 0;
                if (getFakeUserMemories() >= kMemoriesStaminaCost)
                {
                    consumeFakeUserMemories(kMemoriesStaminaCost);
                    addFakeUserStamina(6);
                    len = snprintf(
                        json, sizeof(json),
                        "{\"success\":true,\"value\":{\"user_id\":1000001,\"stamina\":%d,"
                        "\"max_stamina_ts\":%lld,\"ticket\":%d,\"world_mode_locked_end_ts\":-1}}",
                        getFakeUserStamina(),
                        static_cast<long long>(getFakeUserMaxStaminaTs()),
                        getFakeUserMemories());
                }
                else
                {
                    len = snprintf(json, sizeof(json), "{\"success\":false,\"error_code\":105}");
                }
                callWithFakeHttpJson(*respRef, json, static_cast<size_t>(len), [&]()
                                     { reinterpret_cast<void (*)(void *, void *, void *const *)>(
                                           g_purchaseStaminaCb.cave)(ctx, client, respRef); });
                return;
            }
            reinterpret_cast<void (*)(void *, void *, void *const *)>(
                g_purchaseStaminaCb.cave)(ctx, client, respRef);
        }

        void onResultsCourseSyncClick(void *fnObj, void *btnRef, void *btnLabelRef)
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
                g_resultsCourseSyncClick.cave)(fnObj, btnRef, btnLabelRef);
        }
    } // namespace

    void exitCourseModeSpoof()
    {
        if (g_inCourseMode)
        {
            g_inCourseMode = false;
            syncCourseEffectsState(false);
        }
        if (!g_courseModeSpoofActive)
            return;
        g_courseModeSpoofActive = false;
        if (g_courseSpoofDepth == 0)
            restoreCourseOnlineState();
    }

    void installCourseHooks()
    {
        g_mainMenuCourseClick = installTrampoline(
            g_base + OFF_MainMenuScene_onCourseClick,
            reinterpret_cast<void *>(&onMainMenuCourseClick));
        uintptr_t courseBtnInvoke = *reinterpret_cast<const uintptr_t *>(
            g_base + OFF_MainMenuScene_courseBtnVtable + 0x30);
        if (courseBtnInvoke && courseBtnInvoke != g_base + OFF_MainMenuScene_onCourseClick)
        {
            g_mainMenuCourseBtnLambda = installTrampoline(
                courseBtnInvoke,
                reinterpret_cast<void *>(&onMainMenuCourseBtnLambda));
        }
        g_courseSelectInit = installTrampoline(
            g_base + OFF_CourseSelectScene_init,
            reinterpret_cast<void *>(&onCourseSelectInit));
        g_courseMeCb = installTrampoline(
            g_base + OFF_OnlineManager_courseMeCb,
            reinterpret_cast<void *>(&onCourseMeCb));
        g_startCourse = installTrampoline(
            g_base + OFF_OnlineManager_startCourse,
            reinterpret_cast<void *>(&onStartCourse));
        g_courseTokenCb = installTrampoline(
            g_base + OFF_OnlineManager_courseTokenCb,
            reinterpret_cast<void *>(&onCourseTokenCb));
        g_scoreSongCb = installTrampoline(
            g_base + OFF_OnlineManager_scoreSongCb,
            reinterpret_cast<void *>(&onScoreSongCb));
        g_purchaseStaminaFragCb = installTrampoline(
            g_base + OFF_OnlineManager_purchaseStaminaFragCb,
            reinterpret_cast<void *>(&onPurchaseStaminaFragCb));
        g_purchaseStaminaCb = installTrampoline(
            g_base + OFF_OnlineManager_purchaseStaminaCb,
            reinterpret_cast<void *>(&onPurchaseStaminaCb));
        g_resultsCourseInit = installTrampoline(
            g_base + OFF_ResultsCourseScene_init,
            reinterpret_cast<void *>(&onResultsCourseSceneInit));
        g_resultsCourseSyncClick = installTrampoline(
            g_base + OFF_ResultsCourseScene_syncClick,
            reinterpret_cast<void *>(&onResultsCourseSyncClick));
        patchWord(g_base + OFF_ResultsCourseScene_skipNullBtn, 0x14000019);
        patchWord(g_base + OFF_CourseSelect_skipDownloadCheck, 0x17FFFFF8);
    }
} // namespace fakeonline

bool fakeOnlineIsInCourseMode(void)
{
#if enableFakeOnlineHook
    return fakeonline::g_inCourseMode;
#else
    return false;
#endif
}
