// 世界模式（World Mode）：主菜单入口 / world/map/me（compose/aggregate）假数据注入

#include "online/shared.hpp"
#include "../shared.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include <string>
#include <utility>
#include <vector>

namespace fakeonline
{
    namespace
    {
        Trampoline g_mainMenuWorldClick;
        Trampoline g_mainMenuContinueClick;
        Trampoline g_continueCb;
        Trampoline g_worldSelectInit;
        Trampoline g_worldMapMeCb;
        Trampoline g_selectWorldMapCb;
        Trampoline g_worldMapStepsCb;
        Trampoline g_worldTokenCb;
        Trampoline g_selectCharacterCb;
        Trampoline g_selectCharacterAltCb;
        Trampoline g_selectCharacterIdCb;
        Trampoline g_progBoostCb;
        Trampoline g_charSelectExit;
        Trampoline g_onlineScoreSong;
        Trampoline g_insightCompleteCb;

        bool g_worldMapIdLoaded = false;
        char g_activeWorldMapId[64] = {0};
        int g_activeWorldStepCount = 51;
        int g_activeWorldCurrPos = 0;
        double g_activeWorldCurrCapture = 0.0;
        int g_activeWorldStaminaCost = 2;
        int g_staminaBeforeLastPlay = -1;
        int64_t g_continueClickMs = 0;
        int g_lastInvasionFlag = 0;
        bool g_progBoostActive = false;
        int g_lastStaminaMult = 1;
        char g_lastScoreSongId[64] = {0};
        int g_lastScoreDiff = 2;

        int64_t onOnlineScoreSong(
            void *self, void *a1, const GameStr *songId, int diff, void *payload, void *a5, int a6)
        {
            const char *sid = songId ? gameStrText(songId) : nullptr;
            if (sid && sid[0])
                snprintf(g_lastScoreSongId, sizeof(g_lastScoreSongId), "%s", sid);
            else
                g_lastScoreSongId[0] = 0;
            g_lastScoreDiff = diff;
            g_lastStaminaMult = 1;
            if (payload)
            {
                const int sm = *reinterpret_cast<const int32_t *>(payload);
                if (sm > 1 && sm <= 6)
                    g_lastStaminaMult = sm;
            }
            typedef int64_t (*PFN_ScoreSong)(void *, void *, const GameStr *, int, void *, void *, int);
            return reinterpret_cast<PFN_ScoreSong>(g_onlineScoreSong.cave)(
                self, a1, songId, diff, payload, a5, a6);
        }

        void loadMapProgress(const char *mapId, int defaultPos, int stepCount, int &outPos, double &outCap)
        {
            outPos = defaultPos;
            outCap = 0.0;
            if (!mapId || !mapId[0])
                return;
            char posKey[96];
            char capKey[96];
            snprintf(posKey, sizeof(posKey), "%s%s", PREF_KEY_WORLD_CURR_POSITION_PREFIX, mapId);
            snprintf(capKey, sizeof(capKey), "%s%s", PREF_KEY_WORLD_CURR_CAPTURE_PREFIX, mapId);
            int p = gameGetInt(posKey, -1);
            if (p >= 0)
                outPos = (stepCount > 0 && p >= stepCount) ? (stepCount - 1) : p;
            int cX100 = gameGetInt(capKey, 0);
            if (cX100 > 0)
                outCap = static_cast<double>(cX100) / 100.0;
            if (stepCount > 0 && outPos + 1 >= stepCount)
            {
                char pat[96];
                snprintf(pat, sizeof(pat), "\"map_id\":\"%s\"", mapId);
                if (const char *entry = std::strstr(kWorldMapsJson, pat))
                {
                    const char *nextEntry = std::strstr(entry + std::strlen(pat), "\"map_id\":\"");
                    const char *limit = nextEntry ? nextEntry : (kWorldMapsJson + sizeof(kWorldMapsJson) - 1);
                    const char *rep = std::strstr(entry, "\"is_repeatable\":true");
                    if (rep && rep < limit)
                    {
                        outPos = 0;
                        outCap = 0.0;
                        gameSetInt(posKey, 0);
                        gameSetInt(capKey, 0);
                    }
                }
            }
        }

        void saveMapProgress(const char *mapId, int pos, double cap)
        {
            if (!mapId || !mapId[0])
                return;
            char posKey[96];
            char capKey[96];
            snprintf(posKey, sizeof(posKey), "%s%s", PREF_KEY_WORLD_CURR_POSITION_PREFIX, mapId);
            snprintf(capKey, sizeof(capKey), "%s%s", PREF_KEY_WORLD_CURR_CAPTURE_PREFIX, mapId);
            gameSetInt(posKey, pos);
            gameSetInt(capKey, static_cast<int>(cap * 100.0 + 0.5));
        }

        void ensureWorldMapIdLoaded()
        {
            if (!isFakeOnline())
            {
                g_activeWorldMapId[0] = 0;
                g_worldMapIdLoaded = false;
                return;
            }
            if (g_worldMapIdLoaded)
                return;
            g_worldMapIdLoaded = true;
            gameGetString(PREF_KEY_WORLD_CURRENT_MAP, "", g_activeWorldMapId, sizeof(g_activeWorldMapId));
        }

        void saveWorldMapId(const char *mapId)
        {
            if (!mapId || !mapId[0])
                return;
            ensureWorldMapIdLoaded();
            if (std::strcmp(g_activeWorldMapId, mapId) == 0)
                return;
            snprintf(g_activeWorldMapId, sizeof(g_activeWorldMapId), "%s", mapId);
            gameSetString(PREF_KEY_WORLD_CURRENT_MAP, g_activeWorldMapId);
        }

        bool g_worldModeSpoofActive = false;

        OnlineSpoofOptions worldSpoofOptions(bool withUser)
        {
            return OnlineSpoofOptions{withUser, true, true, g_progBoostActive, withUser};
        }

        void enterWorldModeSpoof()
        {
            if (!g_worldModeSpoofActive)
            {
                g_worldModeSpoofActive = true;
                enterPersistentOnlineSpoof(worldSpoofOptions(true));
            }
        }

        class ScopedWorldSpoof
        {
        public:
            explicit ScopedWorldSpoof(bool withUser)
                : spoof_(worldSpoofOptions(withUser))
            {
            }

        private:
            ScopedOnlineSpoof spoof_;
        };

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

        void buildWorldMapMeJson(std::string &out)
        {
            ensureWorldMapIdLoaded();
            const char *curMap = g_activeWorldMapId;
            out.reserve(sizeof(kWorldMapsJson) + 256);
            const int64_t nowMs = getFakeNowEpochMs();
            const int64_t lockedTs = getFakeWorldLockedEndTs();
            const int64_t lockedEndTs = (lockedTs > nowMs) ? lockedTs : -1;
            char head[192];
            snprintf(head, sizeof(head),
                     "{\"success\":true,\"value\":{\"beyond_boost_gauge\":%.2f,"
                     "\"world_mode_locked_end_ts\":%lld,\"current_map\":\"",
                     getFakeBeyondBoostGauge(), static_cast<long long>(lockedEndTs));
            out = head;
            appendJsonEscaped(out, curMap);
            out += "\",\"maps\":";

            const char *src = kWorldMapsJson;
            const char *end = kWorldMapsJson + sizeof(kWorldMapsJson) - 1;
            while (src < end)
            {
                const char *idKey = std::strstr(src, "\"map_id\":\"");
                if (!idKey || idKey >= end)
                {
                    out.append(src, static_cast<size_t>(end - src));
                    break;
                }
                const char *idStart = idKey + 10;
                const char *idEnd = std::strchr(idStart, '"');
                if (!idEnd || idEnd >= end)
                {
                    out.append(src, static_cast<size_t>(end - src));
                    break;
                }
                std::string mapId(idStart, static_cast<size_t>(idEnd - idStart));
                char posKey[96];
                snprintf(posKey, sizeof(posKey), "%s%s", PREF_KEY_WORLD_CURR_POSITION_PREFIX, mapId.c_str());
                const int savedPos = gameGetInt(posKey, -1);

                const char *nextMap = std::strstr(idEnd, "\"map_id\":\"");
                const char *limit = nextMap ? nextMap : end;
                int dispPos = savedPos;
                if (dispPos >= 0)
                {
                    const char *rep = std::strstr(idEnd, "\"is_repeatable\":true");
                    if (rep && rep < limit)
                    {
                        int sc = 0;
                        if (const char *scKey = std::strstr(idEnd, "\"step_count\":"); scKey && scKey < limit)
                        {
                            const char *s = scKey + 13;
                            while (s < limit && *s >= '0' && *s <= '9')
                            {
                                sc = sc * 10 + (*s - '0');
                                ++s;
                            }
                        }
                        if (sc > 0 && dispPos + 1 >= sc)
                        {
                            dispPos = 0;
                            saveMapProgress(mapId.c_str(), 0, 0.0);
                        }
                    }
                }
                const char *cpKey = (dispPos >= 0) ? std::strstr(idEnd, "\"curr_position\":") : nullptr;
                if (cpKey && cpKey < limit)
                {
                    const char *valStart = cpKey + 16;
                    const char *valEnd = valStart;
                    while (valEnd < limit && *valEnd >= '0' && *valEnd <= '9')
                        ++valEnd;
                    out.append(src, static_cast<size_t>(valStart - src));
                    char posBuf[16];
                    snprintf(posBuf, sizeof(posBuf), "%d", dispPos);
                    out += posBuf;
                    src = valEnd;
                }
                else
                {
                    out.append(src, static_cast<size_t>(limit - src));
                    src = limit;
                }
            }
            out += "}}";
        }

        bool extractIntFieldNear(const char *start, const char *limit, const char *key, int &outVal)
        {
            if (!start || !limit || start >= limit)
                return false;
            const char *p = std::strstr(start, key);
            if (!p || p >= limit)
                return false;
            p += std::strlen(key);
            char *endPtr = nullptr;
            long v = std::strtol(p, &endPtr, 10);
            if (endPtr == p)
                return false;
            outVal = static_cast<int>(v);
            return true;
        }

        const char *findMatchingBracket(const char *openBracket, const char *limit)
        {
            if (!openBracket || openBracket >= limit || *openBracket != '[')
                return nullptr;
            int depth = 0;
            bool inStr = false;
            for (const char *p = openBracket; p < limit; ++p)
            {
                char c = *p;
                if (c == '"' && (p == openBracket || *(p - 1) != '\\'))
                    inStr = !inStr;
                else if (!inStr)
                {
                    if (c == '[')
                        ++depth;
                    else if (c == ']' && --depth == 0)
                        return p;
                }
            }
            return nullptr;
        }

        const InfiniteMapStepsDef *findInfiniteMapDef(const char *mapId)
        {
            if (!mapId || !mapId[0])
                return nullptr;
            for (const auto &def : kInfiniteMaps)
            {
                if (std::strcmp(mapId, def.map_id) == 0)
                    return &def;
            }
            return nullptr;
        }

        double getWorldStepCapture(const char *mapId, int pos, int stepCount)
        {
            if (stepCount <= 1 || pos + 1 >= stepCount)
                return 0.0;
            if (const InfiniteMapStepsDef *def = findInfiniteMapDef(mapId))
            {
                if (pos >= 0 && pos < def->step_count && def->steps_json)
                {
                    char key[32];
                    snprintf(key, sizeof(key), "\"position\":%d,", pos);
                    const char *s = def->steps_json;
                    const char *end = s + std::strlen(s);
                    const char *p = std::strstr(s, key);
                    if (p && p < end)
                    {
                        const char *objEnd = std::strchr(p, '}');
                        if (!objEnd || objEnd > end)
                            objEnd = end;
                        int cap = 10;
                        if (extractIntFieldNear(p, objEnd, "\"capture\":", cap))
                            return static_cast<double>(cap);
                    }
                }
            }
            return 10.0;
        }

        void buildWorldMapStepsJson(const char *mapId, std::string &out)
        {
            int stepCount = 30;
            int currPos = 0;
            int staminaCost = 2;
            double currCap = 0.0;
            std::vector<std::pair<int, std::string>> stepItems;
            if (mapId && mapId[0])
            {
                saveWorldMapId(mapId);
                std::string needle = "\"map_id\":\"";
                needle += mapId;
                needle += "\"";
                const char *entry = std::strstr(kWorldMapsJson, needle.c_str());
                if (entry)
                {
                    const char *nextMap = std::strstr(entry + needle.size(), "\"map_id\":\"");
                    const char *limit = nextMap ? nextMap : (kWorldMapsJson + sizeof(kWorldMapsJson) - 1);
                    int sc = 0;
                    if (extractIntFieldNear(entry, limit, "\"step_count\":", sc) && sc > 0)
                        stepCount = sc > 500 ? 500 : sc;
                    int cp = 0;
                    if (extractIntFieldNear(entry, limit, "\"curr_position\":", cp) && cp >= 0)
                        currPos = cp >= stepCount ? (stepCount - 1) : cp;
                    int st = 0;
                    if (extractIntFieldNear(entry, limit, "\"stamina_cost\":", st) && st > 0)
                        staminaCost = st;

                    const char *rwKey = std::strstr(entry, "\"rewards\":[");
                    if (rwKey && rwKey < limit)
                    {
                        const char *rwStart = rwKey + 10; // points to '['
                        const char *rwEnd = findMatchingBracket(rwStart, limit);
                        if (rwEnd)
                        {
                            const char *cur = rwStart;
                            while (cur < rwEnd)
                            {
                                const char *itemsKey = std::strstr(cur, "\"items\":[");
                                if (!itemsKey || itemsKey >= rwEnd)
                                    break;
                                const char *arrStart = itemsKey + 8; // '['
                                const char *arrEnd = findMatchingBracket(arrStart, rwEnd);
                                if (!arrEnd)
                                    break;
                                int posVal = -1;
                                if (extractIntFieldNear(arrEnd, rwEnd, "\"position\":", posVal) && posVal >= 0)
                                {
                                    stepItems.emplace_back(posVal, std::string(arrStart, arrEnd + 1));
                                }
                                cur = arrEnd + 1;
                            }
                        }
                    }
                }
            }
            loadMapProgress(mapId, currPos, stepCount, currPos, currCap);
            g_activeWorldStepCount = stepCount;
            g_activeWorldCurrPos = currPos;
            g_activeWorldCurrCapture = currCap;
            g_activeWorldStaminaCost = staminaCost;

            out.reserve(256 + static_cast<size_t>(stepCount) * 64);
            char head[192];
            snprintf(head, sizeof(head),
                     "{\"success\":true,\"value\":{\"beyond_boost_gauge\":%.2f,\"memory_boost_ticket\":0,"
                     "\"maps\":[{\"curr_capture\":%.2f,\"curr_position\":%d,\"steps\":[",
                     getFakeBeyondBoostGauge(), currCap, currPos);
            out = head;
            if (const InfiniteMapStepsDef *inf = findInfiniteMapDef(mapId))
            {
                const char *s = inf->steps_json;
                const char *sEnd = s + std::strlen(s);
                int idx = 0;
                const char *cur = s;
                while (cur < sEnd)
                {
                    const char *objStart = std::strchr(cur, '{');
                    if (!objStart || objStart >= sEnd)
                        break;
                    int depth = 0;
                    const char *objEnd = objStart;
                    while (objEnd < sEnd)
                    {
                        if (*objEnd == '{')
                            ++depth;
                        else if (*objEnd == '}')
                        {
                            --depth;
                            if (depth == 0)
                                break;
                        }
                        ++objEnd;
                    }
                    if (objEnd >= sEnd || *objEnd != '}')
                        break;
                    if (idx > 0)
                        out += ",";
                    out.append(objStart, static_cast<size_t>(objEnd - objStart));
                    int posVal = idx;
                    extractIntFieldNear(objStart, objEnd, "\"position\":", posVal);
                    for (const auto &kv : stepItems)
                    {
                        if (kv.first == posVal)
                        {
                            out += ",\"items\":";
                            out += kv.second;
                            break;
                        }
                    }
                    out += "}";
                    ++idx;
                    cur = objEnd + 1;
                }
            }
            else
            {
                for (int i = 0; i < stepCount; ++i)
                {
                    const double stepCap = getWorldStepCapture(mapId, i, stepCount);
                    char stepBuf[64];
                    int n = snprintf(stepBuf, sizeof(stepBuf), "%s{\"position\":%d,\"capture\":%.2f", i == 0 ? "" : ",", i, stepCap);
                    out.append(stepBuf, static_cast<size_t>(n));
                    for (const auto &kv : stepItems)
                    {
                        if (kv.first == i)
                        {
                            out += ",\"items\":";
                            out += kv.second;
                            break;
                        }
                    }
                    out += "}";
                }
            }
            out += "]}]}}";
        }

        bool onWorldSelectInit(void *self)
        {
            const bool ok = reinterpret_cast<bool (*)(void *)>(g_worldSelectInit.cave)(self);
            if (ok && self)
            {
                void *root = *reinterpret_cast<void *const *>(static_cast<const char *>(self) + 0x350);
                if (root)
                {
                    if (void *eventNode = childByName(root, "event_node"))
                    {
                        ccNodeSetVisible(eventNode, false);
                        ccNodeSetOpacity(eventNode, 0);
                    }
                    if (void *divEvent = childByName(root, "divider_event"))
                        ccNodeSetVisible(divEvent, false);
                }
            }
            return ok;
        }

        void onMainMenuWorldClick(void *fnObj, void *senderRef, const int *touchType)
        {
            loadPrefs();
            if (isFakeOnline())
            {
                enterWorldModeSpoof();
#if enableSecurityHook
                autoplayApply(0);
                securityApply(0);
#endif
            }
            ScopedWorldSpoof spoof(true);
            reinterpret_cast<void (*)(void *, void *, const int *)>(
                g_mainMenuWorldClick.cave)(fnObj, senderRef, touchType);
        }

        struct DelayedContinueCtx
        {
            uint8_t fnBuf[0x28];
            uint8_t a1Val;
            int32_t a2Val;
            GameStr a3Val;
        };

        void runDelayedContinueCb(void *ctxVoid, void *, void *)
        {
            auto *ctx = static_cast<DelayedContinueCtx *>(ctxVoid);
            if (!ctx)
                return;
            ScopedWorldSpoof spoof(true);
            reinterpret_cast<void (*)(void *, uint8_t *, int32_t *, GameStr *)>(
                g_continueCb.cave)(ctx->fnBuf, &ctx->a1Val, &ctx->a2Val, &ctx->a3Val);
            gameStrFree(&ctx->a3Val);
            gameOperatorDelete(ctx);
        }

        void onContinueCb(void *fnObj, uint8_t *a1, int32_t *a2, GameStr *a3)
        {
            if (isFakeOnline() && fnObj && a1 && a2 && a3 && g_continueClickMs > 0)
            {
                const int64_t elapsedMs = getFakeNowEpochMs() - g_continueClickMs;
                g_continueClickMs = 0;
                const float delaySec = 0.4f - static_cast<float>(elapsedMs) / 1000.0f;
                if (delaySec > 0.01f)
                {
                    void *director = reinterpret_cast<void *(*)()>(g_base + OFF_Director_getInstance)();
                    void *runningScene = director
                                             ? *reinterpret_cast<void *const *>(static_cast<const char *>(director) + 0x140)
                                             : nullptr;
                    if (runningScene)
                    {
                        auto *ctx = static_cast<DelayedContinueCtx *>(profileOpNew(sizeof(DelayedContinueCtx)));
                        if (ctx)
                        {
                            memcpy(ctx->fnBuf, fnObj, sizeof(ctx->fnBuf));
                            ctx->a1Val = *a1;
                            ctx->a2Val = *a2;
                            ctx->a3Val = *a3;
                            memset(a3, 0, sizeof(GameStr));
                            if (runDelayedCall(runningScene, delaySec, &runDelayedContinueCb, ctx, nullptr, nullptr))
                                return;
                            *a3 = ctx->a3Val;
                            gameOperatorDelete(ctx);
                        }
                    }
                }
            }
            ScopedWorldSpoof spoof(true);
            reinterpret_cast<void (*)(void *, uint8_t *, int32_t *, GameStr *)>(
                g_continueCb.cave)(fnObj, a1, a2, a3);
        }

        void onMainMenuContinueClick(void *fnObj, void *senderRef, const int *touchType)
        {
            loadPrefs();
            if (isFakeOnline())
            {
                g_continueClickMs = getFakeNowEpochMs();
                enterWorldModeSpoof();
#if enableSecurityHook
                autoplayApply(0);
                securityApply(0);
#endif
            }
            ScopedWorldSpoof spoof(true);
            reinterpret_cast<void (*)(void *, void *, const int *)>(
                g_mainMenuContinueClick.cave)(fnObj, senderRef, touchType);
        }

        void onWorldMapMeCb(void *fnObj, void *client, void *const *respRef)
        {
            if (isFakeOnline() && respRef && *respRef)
            {
                ScopedWorldSpoof spoof(true);
                std::string json;
                buildWorldMapMeJson(json);
                callWithFakeHttpJson(*respRef, json.data(), json.size(), [&]()
                                     { reinterpret_cast<void (*)(void *, void *, void *const *)>(
                                           g_worldMapMeCb.cave)(fnObj, client, respRef); });
                return;
            }
            reinterpret_cast<void (*)(void *, void *, void *const *)>(
                g_worldMapMeCb.cave)(fnObj, client, respRef);
        }

        void onSelectWorldMapCb(void *fnObj, void *client, void *const *respRef)
        {
            if (isFakeOnline() && respRef && *respRef)
            {
                ScopedWorldSpoof spoof(true);
                static constexpr char kOkJson[] = "{\"success\":true,\"value\":{}}";
                callWithFakeHttpJson(*respRef, kOkJson, sizeof(kOkJson) - 1, [&]()
                                     { reinterpret_cast<void (*)(void *, void *, void *const *)>(
                                           g_selectWorldMapCb.cave)(fnObj, client, respRef); });
                return;
            }
            reinterpret_cast<void (*)(void *, void *, void *const *)>(
                g_selectWorldMapCb.cave)(fnObj, client, respRef);
        }

        void onWorldMapStepsCb(void *fnObj, void *client, void *const *respRef)
        {
            if (isFakeOnline() && respRef && *respRef)
            {
                ScopedWorldSpoof spoof(true);
                const char *mapId = nullptr;
                if (fnObj)
                {
                    const auto *mapGs = reinterpret_cast<const GameStr *>(
                        static_cast<const char *>(fnObj) + 0x50);
                    mapId = gameStrText(mapGs);
                }
                std::string json;
                buildWorldMapStepsJson(mapId, json);
                callWithFakeHttpJson(*respRef, json.data(), json.size(), [&]()
                                     { reinterpret_cast<void (*)(void *, void *, void *const *)>(
                                           g_worldMapStepsCb.cave)(fnObj, client, respRef); });
                return;
            }
            reinterpret_cast<void (*)(void *, void *, void *const *)>(
                g_worldMapStepsCb.cave)(fnObj, client, respRef);
        }

        void onWorldTokenCb(void *fnObj, void *client, void *const *respRef)
        {
            if (isFakeOnline() && respRef && *respRef)
            {
                int activeCharId = 0;
                if (void *cm = reinterpret_cast<void *(*)()>(g_base + OFF_CharacterManager_getInstance)())
                {
                    if (void *ch = *reinterpret_cast<void *const *>(static_cast<const char *>(cm) + 0x58))
                        activeCharId = *reinterpret_cast<const int32_t *>(static_cast<const char *>(ch) + 0xC);
                }
                if (activeCharId <= 0)
                {
                    if (void **uSlot = onlineUserSlot(); uSlot && *uSlot)
                        activeCharId = *reinterpret_cast<const int32_t *>(static_cast<const char *>(*uSlot) + 0x88);
                }
                g_staminaBeforeLastPlay = getFakeUserStamina();
                consumeFakeUserStamina(activeCharId == 55 ? 4 : 2);

                CharEffectiveStats stats{};
                computeEffectiveCharStats(activeCharId, "", nullptr, stats);
                char playParamsJson[256] = "{}";
                g_lastInvasionFlag = 0;
                const bool isCytus = (std::strcmp(stats.skill_id, "skill_ilith_ivy") == 0 ||
                                      std::strcmp(stats.skill_id, "skill_hikari_vanessa") == 0);
                const bool isChinatsu = (std::strcmp(stats.skill_id, "skill_chinatsu") == 0);
                if (isCytus || isChinatsu)
                {
                    static constexpr const char *kEnums[3] = {"frag", "prog", "over"};
                    static std::mt19937 s_ppRng(static_cast<uint32_t>(getFakeNowEpochMs()));
                    std::uniform_int_distribution<int> dist(0, 2);
                    const int count = isChinatsu ? 7 : 5;
                    int pos = snprintf(playParamsJson, sizeof(playParamsJson), "{\"%s\":[", stats.skill_id);
                    for (int i = 0; i < count; ++i)
                    {
                        const char *val = kEnums[dist(s_ppRng)];
                        pos += snprintf(playParamsJson + pos, sizeof(playParamsJson) - static_cast<size_t>(pos),
                                        "%s\"%s\"", (i > 0) ? "," : "", val);
                    }
                    snprintf(playParamsJson + pos, sizeof(playParamsJson) - static_cast<size_t>(pos), "]}");
                }
                else
                {
                    const int insightState = gameGetInt(PREF_KEY_INSIGHT_STATE, 0);
                    const bool insightEnabled = (insightState == 3 || insightState == 5);
                    if (insightEnabled)
                    {
                        if (std::strcmp(stats.skill_id, "skill_intruder") == 0)
                        {
                            g_lastInvasionFlag = 1;
                            snprintf(playParamsJson, sizeof(playParamsJson), "{\"invasion_start\":true}");
                        }
                        else if (std::strcmp(stats.skill_id, "skill_insight_konzetsu") != 0)
                        {
                            static std::mt19937 s_invRng(static_cast<uint32_t>(getFakeNowEpochMs() ^ 0x5A5A5A5A));
                            std::uniform_int_distribution<int> roll(0, 99);
                            const int r = roll(s_invRng);
                            if (r < 15)
                            {
                                g_lastInvasionFlag = 1;
                                snprintf(playParamsJson, sizeof(playParamsJson), "{\"invasion_start\":true}");
                            }
                            else if (r < 30)
                            {
                                g_lastInvasionFlag = 2;
                                snprintf(playParamsJson, sizeof(playParamsJson), "{\"invasion_hard\":true}");
                            }
                        }
                    }
                }

                ScopedWorldSpoof spoof(true);
                char tokenJson[512];
                int len = snprintf(
                    tokenJson, sizeof(tokenJson),
                    "{\"success\":true,\"value\":{\"token\":\"fake_world_token\","
                    "\"stamina\":%d,\"max_stamina_ts\":%lld,\"play_parameters\":%s}}",
                    getFakeUserStamina(), static_cast<long long>(getFakeUserMaxStaminaTs()), playParamsJson);
                callWithFakeHttpJson(*respRef, tokenJson, static_cast<size_t>(len), [&]()
                                     { reinterpret_cast<void (*)(void *, void *, void *const *)>(
                                           g_worldTokenCb.cave)(fnObj, client, respRef); });
                return;
            }
            reinterpret_cast<void (*)(void *, void *, void *const *)>(
                g_worldTokenCb.cave)(fnObj, client, respRef);
        }

        void onSelectCharacterCb(void *fnObj, void *client, void *const *respRef)
        {
            if (isFakeOnline() && respRef && *respRef)
            {
                ScopedWorldSpoof spoof(true);
                static constexpr char kOkJson[] = "{\"success\":true,\"value\":{}}";
                callWithFakeHttpJson(*respRef, kOkJson, sizeof(kOkJson) - 1, [&]()
                                     { reinterpret_cast<void (*)(void *, void *, void *const *)>(
                                           g_selectCharacterCb.cave)(fnObj, client, respRef); });
                return;
            }
            reinterpret_cast<void (*)(void *, void *, void *const *)>(
                g_selectCharacterCb.cave)(fnObj, client, respRef);
        }

        void onSelectCharacterAltCb(void *fnObj, void *client, void *const *respRef)
        {
            if (isFakeOnline() && respRef && *respRef)
            {
                ScopedWorldSpoof spoof(true);
                static constexpr char kOkJson[] = "{\"success\":true,\"value\":{}}";
                callWithFakeHttpJson(*respRef, kOkJson, sizeof(kOkJson) - 1, [&]()
                                     { reinterpret_cast<void (*)(void *, void *, void *const *)>(
                                           g_selectCharacterAltCb.cave)(fnObj, client, respRef); });
                return;
            }
            reinterpret_cast<void (*)(void *, void *, void *const *)>(
                g_selectCharacterAltCb.cave)(fnObj, client, respRef);
        }

        void onSelectCharacterIdCb(void *fnObj, void *client, void *const *respRef)
        {
            if (isFakeOnline() && respRef && *respRef)
            {
                ScopedWorldSpoof spoof(true);
                static constexpr char kOkJson[] = "{\"success\":true,\"value\":{}}";
                callWithFakeHttpJson(*respRef, kOkJson, sizeof(kOkJson) - 1, [&]()
                                     { reinterpret_cast<void (*)(void *, void *, void *const *)>(
                                           g_selectCharacterIdCb.cave)(fnObj, client, respRef); });
                return;
            }
            reinterpret_cast<void (*)(void *, void *, void *const *)>(
                g_selectCharacterIdCb.cave)(fnObj, client, respRef);
        }

        void onProgBoostCb(void *fnObj, void *client, void *const *respRef)
        {
            if (isFakeOnline() && respRef && *respRef)
            {
                ScopedWorldSpoof spoof(true);
                constexpr int kProgBoostCost = 50;
                char json[192];
                int len = 0;
                if (getFakeUserMemories() >= kProgBoostCost)
                {
                    consumeFakeUserMemories(kProgBoostCost);
                    g_progBoostActive = true;
                    len = snprintf(
                        json, sizeof(json),
                        "{\"success\":true,\"value\":{\"memory_boost_ticket\":0,\"ticket\":%d}}",
                        getFakeUserMemories());
                }
                else
                {
                    len = snprintf(json, sizeof(json), "{\"success\":false,\"error_code\":105}");
                }
                callWithFakeHttpJson(*respRef, json, static_cast<size_t>(len), [&]()
                                     { reinterpret_cast<void (*)(void *, void *, void *const *)>(
                                           g_progBoostCb.cave)(fnObj, client, respRef); });
                return;
            }
            reinterpret_cast<void (*)(void *, void *, void *const *)>(
                g_progBoostCb.cave)(fnObj, client, respRef);
        }

        void onInsightCompleteCb(void *fnObj, void *client, void *const *respRef)
        {
            if (isFakeOnline() && respRef && *respRef)
            {
                const int cur = gameGetInt(PREF_KEY_INSIGHT_STATE, 0);
                int next = 5;
                if (cur == 3)
                    next = 4;
                else if (cur == 4)
                    next = 3;
                else if (cur == 5)
                    next = 6;
                else if (cur == 6)
                    next = 5;
                char json[96];
                const int len = snprintf(
                    json, sizeof(json),
                    "{\"success\":true,\"value\":{\"insight_state\":%d}}", next);
                callWithFakeHttpJson(*respRef, json, static_cast<size_t>(len), [&]()
                                     { reinterpret_cast<void (*)(void *, void *, void *const *)>(
                                           g_insightCompleteCb.cave)(fnObj, client, respRef); });
                return;
            }
            reinterpret_cast<void (*)(void *, void *, void *const *)>(
                g_insightCompleteCb.cave)(fnObj, client, respRef);
        }

        void onCharSelectExit(void *self)
        {
            loadPrefs();
            if (isFakeOnline())
            {
                auto *loggedInPtr = reinterpret_cast<uint8_t *>(onlineSubSlot(0x124));
                uint8_t origLoggedIn = loggedInPtr ? *loggedInPtr : 0;
                if (loggedInPtr)
                    *loggedInPtr = 0; // 走原版离线退出分支（不弹 LoadingLayer，直接保存选中角色并退出）
                reinterpret_cast<void (*)(void *)>(g_charSelectExit.cave)(self);
                if (loggedInPtr)
                    *loggedInPtr = origLoggedIn;

                if (void *cm = reinterpret_cast<void *(*)()>(g_base + OFF_CharacterManager_getInstance)())
                {
                    int charId = -1;
                    if (void *ch = *reinterpret_cast<void *const *>(static_cast<const char *>(cm) + 0x58))
                        charId = *reinterpret_cast<const int32_t *>(static_cast<const char *>(ch) + 0xC);
                    if (charId >= 0)
                    {
                        if (void **uSlot = onlineUserSlot(); uSlot && *uSlot)
                            *reinterpret_cast<int32_t *>(static_cast<char *>(*uSlot) + 0x88) = charId;
                    }
                }
                skillApplyActiveCharStats();
                syncFakeUserCharacter(nullptr);
                return;
            }
            reinterpret_cast<void (*)(void *)>(g_charSelectExit.cave)(self);
        }
    } // namespace

    bool isInWorldMode()
    {
        return g_worldModeSpoofActive;
    }

    const char *getSavedWorldMapId()
    {
        ensureWorldMapIdLoaded();
        return g_activeWorldMapId;
    }

    namespace
    {
        void climbSteps(
            const char *mapId, int prevPos, double prevCap, double totalProg, int stepCount, int &outPos, double &outCap)
        {
            outPos = prevPos;
            outCap = prevCap;
            double rem = prevCap + totalProg;
            while (outPos + 1 < stepCount)
            {
                const double need = getWorldStepCapture(mapId, outPos, stepCount);
                if (rem < need)
                    break;
                rem -= need;
                ++outPos;
            }
            if (outPos + 1 >= stepCount)
                rem = 0.0;
            if (rem < 0.0)
                rem = 0.0;
            outCap = rem;
        }

        const char *findWorldMapEntry(const char *mapId, const char *&outLimit)
        {
            outLimit = nullptr;
            if (!mapId || !mapId[0])
                return nullptr;
            char pat[96];
            snprintf(pat, sizeof(pat), "\"map_id\":\"%s\"", mapId);
            const char *entry = std::strstr(kWorldMapsJson, pat);
            if (!entry)
                return nullptr;
            const char *nextEntry = std::strstr(entry + std::strlen(pat), "\"map_id\":\"");
            outLimit = nextEntry ? nextEntry : (kWorldMapsJson + sizeof(kWorldMapsJson) - 1);
            return entry;
        }

        bool mapHasFragmentRewardInRange(const char *mapId, int prevPos, int nextPos)
        {
            if (nextPos <= prevPos)
                return false;
            const char *limit = nullptr;
            const char *entry = findWorldMapEntry(mapId, limit);
            if (!entry)
                return false;
            const char *rew = std::strstr(entry, "\"rewards\":[");
            if (!rew || rew >= limit)
                return false;
            const char *cur = rew;
            while (cur < limit)
            {
                const char *frag = std::strstr(cur, "\"type\":\"fragment\"");
                if (!frag || frag >= limit)
                    break;
                const char *posKey = std::strstr(frag, "\"position\":");
                if (!posKey || posKey >= limit)
                    break;
                int posVal = 0;
                if (extractIntFieldNear(posKey, limit, "\"position\":", posVal))
                {
                    if (posVal > prevPos && posVal <= nextPos)
                        return true;
                }
                cur = posKey + 11;
            }
            return false;
        }

        bool mapStepMatchesPos(const char *mapId, int pos, const char *needleA, const char *needleB)
        {
            const char *steps = nullptr;
            const char *limit = nullptr;
            if (const InfiniteMapStepsDef *inf = findInfiniteMapDef(mapId))
            {
                steps = inf->steps_json;
                limit = steps + std::strlen(steps);
            }
            else
            {
                const char *entry = findWorldMapEntry(mapId, limit);
                if (!entry)
                    return false;
                steps = std::strstr(entry, "\"steps\":[");
                if (!steps || steps >= limit)
                    return false;
            }
            const char *cur = steps;
            while (cur < limit)
            {
                const char *posKey = std::strstr(cur, "\"position\":");
                if (!posKey || posKey >= limit)
                    break;
                int posVal = -1;
                if (extractIntFieldNear(posKey, limit, "\"position\":", posVal) && posVal == pos)
                {
                    const char *nextPos = std::strstr(posKey + 11, "\"position\":");
                    const char *stepEnd = (nextPos && nextPos < limit) ? nextPos : limit;
                    const char *hitA = needleA ? std::strstr(posKey, needleA) : nullptr;
                    const char *hitB = needleB ? std::strstr(posKey, needleB) : nullptr;
                    if ((hitA && hitA < stepEnd) || (hitB && hitB < stepEnd))
                        return true;
                }
                cur = posKey + 11;
            }
            return false;
        }

        double computeSaltChapterRatio(const char *mapId)
        {
            const char *limit = nullptr;
            const char *entry = findWorldMapEntry(mapId, limit);
            int targetChapter = 0;
            if (!entry || !extractIntFieldNear(entry, limit, "\"chapter\":", targetChapter))
                return 0.0;

            int total = 0;
            int completed = 0;
            const char *src = kWorldMapsJson;
            const char *end = kWorldMapsJson + sizeof(kWorldMapsJson) - 1;
            while (src < end)
            {
                const char *idKey = std::strstr(src, "\"map_id\":\"");
                if (!idKey || idKey >= end)
                    break;
                const char *idStart = idKey + 10;
                const char *idEnd = std::strchr(idStart, '"');
                if (!idEnd || idEnd >= end)
                    break;
                const char *nextMap = std::strstr(idEnd, "\"map_id\":\"");
                const char *mapLimit = nextMap ? nextMap : end;

                int chap = 0;
                if (extractIntFieldNear(idEnd, mapLimit, "\"chapter\":", chap) && chap == targetChapter)
                {
                    const char *rep = std::strstr(idEnd, "\"is_repeatable\":true");
                    if (!rep || rep >= mapLimit)
                    {
                        int sc = 0;
                        if (extractIntFieldNear(idEnd, mapLimit, "\"step_count\":", sc) && sc > 0)
                        {
                            ++total;
                            std::string mId(idStart, static_cast<size_t>(idEnd - idStart));
                            char posKey[96];
                            snprintf(posKey, sizeof(posKey), "%s%s", PREF_KEY_WORLD_CURR_POSITION_PREFIX, mId.c_str());
                            const int savedPos = gameGetInt(posKey, -1);
                            if (savedPos + 1 >= sc)
                                ++completed;
                        }
                    }
                }
                src = mapLimit;
            }
            if (total <= 0)
                return 1.0;
            if (completed > total)
                completed = total;
            return static_cast<double>(completed) / static_cast<double>(total);
        }
    } // namespace

    void buildWorldScoreSongJson(const void *ctx, int newPtt, std::string &out)
    {
        int charId = 0;
        if (ctx)
        {
            const char *payload = *reinterpret_cast<const char *const *>(
                static_cast<const char *>(ctx) + 0x28);
            if (payload)
                charId = *reinterpret_cast<const int32_t *>(payload + 0x88);
        }
        else if (void **uSlot = onlineUserSlot(); uSlot && *uSlot)
        {
            charId = *reinterpret_cast<const int32_t *>(static_cast<const char *>(*uSlot) + 0x88);
        }

        PlayResultSnapshot play{};
        getPlayResultSnapshot(g_lastScoreSongId, g_lastScoreDiff, play);
        addFakeBeyondBoostGauge(play.rating);

        if (g_lastInvasionFlag == 1 || (g_lastInvasionFlag == 2 && play.health <= 0))
            charId = 72;

        CharEffectiveStats stats{};
        computeEffectiveCharStats(charId, play.song_id, &play, stats);
        const int charLevel = stats.has_uncap ? 30 : 20;
        const int charExp = stats.has_uncap ? 25000 : 10000;

        if (void *cm = reinterpret_cast<void *(*)()>(g_base + OFF_CharacterManager_getInstance)())
        {
            void *const *begin = *reinterpret_cast<void *const *const *>(static_cast<const char *>(cm) + 0x18);
            void *const *end = *reinterpret_cast<void *const *const *>(static_cast<const char *>(cm) + 0x20);
            if (begin && end && begin <= end)
            {
                for (void *const *it = begin; it != end; ++it)
                {
                    if (*it && *reinterpret_cast<const int32_t *>(static_cast<const char *>(*it) + 0xC) == charId)
                    {
                        auto *ch = static_cast<char *>(*it);
                        *reinterpret_cast<int32_t *>(ch + 0xBC) = charExp;
                        *reinterpret_cast<int32_t *>(ch + 0xC0) = charLevel;
                        *reinterpret_cast<int32_t *>(ch + 0xC4) = charLevel;
                        *reinterpret_cast<uint8_t *>(ch + 0xC9) = stats.is_uncapped ? 1 : 0;
                        break;
                    }
                }
            }
        }
        int staminaMult = (g_lastStaminaMult > 1 && g_lastStaminaMult <= 6) ? g_lastStaminaMult : 1;
        int fragMult = 100;

        const double baseProg = 2.5 + 2.45 * std::sqrt(play.rating);
        const double partnerMult = static_cast<double>(stats.prog) / 50.0;
        const int progBoostMult = g_progBoostActive ? ((g_activeWorldStaminaCost == 3) ? 200 : 300) : 0;
        const double boostFactor = 1.0 + static_cast<double>(progBoostMult) / 100.0;
        g_progBoostActive = false;
        const double fragFactor = static_cast<double>(fragMult) / 100.0;
        const double stepTimes = static_cast<double>(staminaMult) * fragFactor * boostFactor;
        const double progNorm = baseProg * partnerMult;
        const double preBoostProg = progNorm * fragFactor;
        double charBonusNorm = 0.0;
        double totalProg = progNorm * stepTimes;

        const char *mapId = (g_activeWorldMapId[0] != 0) ? g_activeWorldMapId : "chapter_1_scenery";
        int prevPos = g_activeWorldCurrPos;
        double prevCap = g_activeWorldCurrCapture;
        int nextPos = prevPos;
        double nextCap = prevCap;
        climbSteps(mapId, prevPos, prevCap, totalProg, g_activeWorldStepCount, nextPos, nextCap);

        char skillStateBuf[32] = {0};
        if (std::strcmp(stats.skill_id, "eto_uncap") == 0)
        {
            if (mapHasFragmentRewardInRange(mapId, prevPos, nextPos))
            {
                charBonusNorm = 7.0;
                totalProg = (progNorm + charBonusNorm) * stepTimes;
                climbSteps(mapId, prevPos, prevCap, totalProg, g_activeWorldStepCount, nextPos, nextCap);
            }
        }
        else if (std::strcmp(stats.skill_id, "ayu_uncap") == 0)
        {
            static std::mt19937 s_ayuRng(static_cast<uint32_t>(getFakeNowEpochMs()));
            std::uniform_int_distribution<int> dist(-5, 5);
            charBonusNorm = static_cast<double>(dist(s_ayuRng));
            if (progNorm + charBonusNorm < 0.0)
                charBonusNorm = -progNorm;
            totalProg = (progNorm + charBonusNorm) * stepTimes;
            climbSteps(mapId, prevPos, prevCap, totalProg, g_activeWorldStepCount, nextPos, nextCap);
        }
        else if (std::strcmp(stats.skill_id, "skill_maya") == 0)
        {
            const bool mayaFlag = getFakeMayaSkillFlag();
            if (mayaFlag)
            {
                charBonusNorm = progNorm;
                totalProg = (progNorm + charBonusNorm) * stepTimes;
                climbSteps(mapId, prevPos, prevCap, totalProg, g_activeWorldStepCount, nextPos, nextCap);
            }
            setFakeMayaSkillFlag(!mayaFlag);
            snprintf(skillStateBuf, sizeof(skillStateBuf), "%s", !mayaFlag ? "add_random" : "remove_random");
        }
        else if (std::strcmp(stats.skill_id, "skill_eto_hoppe") == 0)
        {
            const int prePlayStam = (g_staminaBeforeLastPlay >= 0) ? g_staminaBeforeLastPlay : getFakeUserStamina();
            if (prePlayStam >= 6)
            {
                charBonusNorm = progNorm;
                totalProg = (progNorm + charBonusNorm) * stepTimes;
                climbSteps(mapId, prevPos, prevCap, totalProg, g_activeWorldStepCount, nextPos, nextCap);
            }
        }
        else if (std::strcmp(stats.skill_id, "skill_intruder") == 0)
        {
            if (g_lastInvasionFlag != 0)
            {
                charBonusNorm = progNorm;
                totalProg = (progNorm + charBonusNorm) * stepTimes;
                climbSteps(mapId, prevPos, prevCap, totalProg, g_activeWorldStepCount, nextPos, nextCap);
            }
        }
        else if (std::strcmp(stats.skill_id, "skill_salt") == 0)
        {
            charBonusNorm = 10.0 * computeSaltChapterRatio(mapId);
            totalProg = (progNorm + charBonusNorm) * stepTimes;
            climbSteps(mapId, prevPos, prevCap, totalProg, g_activeWorldStepCount, nextPos, nextCap);
        }
        else if (std::strcmp(stats.skill_id, "skill_insight_konzetsu") == 0)
        {
            const int beyondCnt = std::clamp(potentialCountBeyondScores(), 0, 50);
            snprintf(skillStateBuf, sizeof(skillStateBuf), "%d", beyondCnt);
        }
        else if (std::strcmp(stats.skill_id, "luna_uncap") == 0)
        {
            if (mapStepMatchesPos(mapId, prevPos, "\"restrict_id\"", "\"restrict_type\""))
            {
                charBonusNorm = 7.0;
                totalProg = (progNorm + charBonusNorm) * stepTimes;
                climbSteps(mapId, prevPos, prevCap, totalProg, g_activeWorldStepCount, nextPos, nextCap);
            }
        }
        else if (std::strcmp(stats.skill_id, "skill_amane") == 0)
        {
            if (play.score < 9800000 && mapStepMatchesPos(mapId, prevPos, "randomsong", "speedlimit"))
            {
                charBonusNorm = -progNorm / 2.0;
                totalProg = (progNorm + charBonusNorm) * stepTimes;
                climbSteps(mapId, prevPos, prevCap, totalProg, g_activeWorldStepCount, nextPos, nextCap);
            }
        }
        else if (std::strcmp(stats.skill_id, "skill_mithra") == 0)
        {
            if (play.combo_interval_bonus > 0)
            {
                charBonusNorm = static_cast<double>(play.combo_interval_bonus);
                totalProg = (progNorm + charBonusNorm) * stepTimes;
                climbSteps(mapId, prevPos, prevCap, totalProg, g_activeWorldStepCount, nextPos, nextCap);
            }
        }
        else if (std::strcmp(stats.skill_id, "skill_nami_sui") == 0)
        {
            if (play.fever_bonus > 0)
            {
                charBonusNorm = static_cast<double>(play.fever_bonus) / 1000.0;
                totalProg = (progNorm + charBonusNorm) * stepTimes;
                climbSteps(mapId, prevPos, prevCap, totalProg, g_activeWorldStepCount, nextPos, nextCap);
            }
        }
        else if (std::strcmp(stats.skill_id, "skill_nonoka_uncap") == 0)
        {
            if (play.rank_bonus > 0)
            {
                charBonusNorm = static_cast<double>(play.rank_bonus) * 0.1 * progNorm;
                totalProg = (progNorm + charBonusNorm) * stepTimes;
                climbSteps(mapId, prevPos, prevCap, totalProg, g_activeWorldStepCount, nextPos, nextCap);
            }
        }

        double kanaeAdded = getFakeKanaeStoredProg();
        double kanaeStored = 0.0;
        if (kanaeAdded > 0.0)
        {
            totalProg += kanaeAdded;
            setFakeKanaeStoredProg(0.0);
            climbSteps(mapId, prevPos, prevCap, totalProg, g_activeWorldStepCount, nextPos, nextCap);
        }
        if (std::strcmp(stats.skill_id, "skill_kanae_uncap") == 0 && g_activeWorldStaminaCost > 0)
        {
            kanaeStored = progNorm;
            setFakeKanaeStoredProg(kanaeStored);
            totalProg = std::max(0.0, totalProg - kanaeStored);
            climbSteps(mapId, prevPos, prevCap, totalProg, g_activeWorldStepCount, nextPos, nextCap);
        }

        const int64_t nowMs = getFakeNowEpochMs();
        if (std::strcmp(stats.skill_id, "skill_fatalis") == 0)
            setFakeWorldLockedEndTs(nowMs + 3600000);
        const int64_t lockedTs = getFakeWorldLockedEndTs();
        const int64_t lockedEndTs = (lockedTs > nowMs) ? lockedTs : -1;

        const double progressBeforeSubBoost = totalProg;
        const double subBoostAmount = progressBeforeSubBoost * 0.30;
        totalProg = progressBeforeSubBoost + subBoostAmount;
        climbSteps(mapId, prevPos, prevCap, totalProg, g_activeWorldStepCount, nextPos, nextCap);
        g_lastInvasionFlag = 0;

        const double bonusProg = baseProg * (partnerMult - 1.0) + charBonusNorm;

        const char *mapLimit = nullptr;
        const char *mapEntry = findWorldMapEntry(mapId, mapLimit);
        const char *repPtr = (mapEntry && mapLimit) ? std::strstr(mapEntry, "\"is_repeatable\":true") : nullptr;
        const bool isRepeatable = (repPtr && repPtr < mapLimit);
        if (g_activeWorldStepCount > 0 && nextPos + 1 >= g_activeWorldStepCount && isRepeatable)
        {
            g_activeWorldCurrPos = 0;
            g_activeWorldCurrCapture = 0.0;
            saveMapProgress(mapId, 0, 0.0);
        }
        else
        {
            g_activeWorldCurrPos = nextPos;
            g_activeWorldCurrCapture = nextCap;
            saveMapProgress(mapId, nextPos, nextCap);
        }

        char extraCharStats[256] = {0};
        if (skillStateBuf[0] != 0)
        {
            snprintf(extraCharStats, sizeof(extraCharStats), ",\"skill_state\":\"%s\"", skillStateBuf);
        }
        if (stats.prog_skill_increase != 0.0f)
        {
            const size_t curLen = std::strlen(extraCharStats);
            snprintf(extraCharStats + curLen, sizeof(extraCharStats) - curLen,
                     ",\"prog_skill_increase\":%.2f", stats.prog_skill_increase);
        }
        if (stats.has_uncap)
        {
            const size_t curLen = std::strlen(extraCharStats);
            snprintf(extraCharStats + curLen, sizeof(extraCharStats) - curLen,
                     ",\"is_uncapped\":true,\"is_uncapped_override\":%s",
                     stats.is_uncapped ? "false" : "true");
        }

        char extraRoot[256] = {0};
        if (newPtt >= 0)
        {
            snprintf(extraRoot, sizeof(extraRoot), ",\"user_rating\":%d", newPtt);
        }
        if (charBonusNorm != 0.0)
        {
            const size_t curLen = std::strlen(extraRoot);
            snprintf(extraRoot + curLen, sizeof(extraRoot) - curLen,
                     ",\"character_bonus_progress\":%.2f,\"character_bonus_progress_normalized\":%.2f",
                     charBonusNorm * stepTimes, charBonusNorm);
        }
        if (kanaeAdded > 0.0)
        {
            const size_t curLen = std::strlen(extraRoot);
            snprintf(extraRoot + curLen, sizeof(extraRoot) - curLen,
                     ",\"kanae_added_progress\":%.2f", kanaeAdded);
        }
        if (kanaeStored > 0.0)
        {
            const size_t curLen = std::strlen(extraRoot);
            snprintf(extraRoot + curLen, sizeof(extraRoot) - curLen,
                     ",\"kanae_stored_progress\":%.2f", kanaeStored);
        }

        char buf[1792];
        int len = snprintf(
            buf, sizeof(buf),
            "{\"success\":true,\"value\":{"
            "\"rewards\":[],\"cores\":[],"
            "\"char_stats\":{\"character_id\":%d,\"exp\":%d,\"level_exp\":%d,\"level\":%d,"
            "\"frag\":%.2f,\"prog\":%.2f,\"overdrive\":%.2f%s},"
            "\"exp\":%d,\"level_exp\":%d,\"level\":%d,\"frag\":%.2f,\"prog\":%.2f,\"overdrive\":%.2f,"
            "\"base_progress\":%.2f,\"progress\":%.2f,"
            "\"partner_adjusted_prog\":%.2f,\"progress_partial_after_stat\":%.2f,"
            "\"pre_boost_progress\":%.2f,\"partner_multiply\":%.4f,"
            "\"progress_before_sub_boost\":%.2f,\"progress_sub_boost_amount\":%.2f,"
            "\"progress_before_linkplay_boost\":%.2f,\"progress_linkplay_boost_amount\":0.00,"
            "\"user_map\":{\"map_id\":\"%s\",\"curr_position\":%d,\"curr_capture\":%.2f,"
            "\"prev_position\":%d,\"prev_capture\":%.2f},"
            "\"current_stamina\":%d,\"max_stamina_ts\":%lld,"
            "\"stamina_multiply\":%d,\"fragment_multiply\":%d,\"prog_boost_multiply\":%d,\"subscription_multiply\":130,"
            "\"beyond_boost_gauge\":%.2f,\"beyond_boost_gauge_usage\":0,\"world_mode_locked_end_ts\":%lld%s}}",
            charId, charExp, charExp, charLevel,
            stats.frag, stats.prog, stats.overdrive, extraCharStats,
            charExp, charExp, charLevel, stats.frag, stats.prog, stats.overdrive,
            baseProg, totalProg,
            static_cast<double>(stats.prog), preBoostProg, preBoostProg, partnerMult,
            progressBeforeSubBoost, subBoostAmount, totalProg,
            mapId, nextPos, nextCap, prevPos, prevCap,
            getFakeUserStamina(), static_cast<long long>(getFakeUserMaxStaminaTs()),
            staminaMult, fragMult, progBoostMult,
            getFakeBeyondBoostGauge(), static_cast<long long>(lockedEndTs), extraRoot);
        out.assign(buf, static_cast<size_t>(len > 0 ? len : 0));
    }

    void exitWorldModeSpoof()
    {
        if (!g_worldModeSpoofActive)
            return;
        g_worldModeSpoofActive = false;
        exitPersistentOnlineSpoof();
#if enableSecurityHook
        autoplayApply(settingsIsAutoPlay());
        securityApply(0);
#endif
    }

    void resetFakeWorldRuntimeState()
    {
        g_activeWorldMapId[0] = 0;
        g_worldMapIdLoaded = false;
        g_activeWorldStepCount = 0;
        g_activeWorldCurrPos = 0;
        g_activeWorldCurrCapture = 0.0;
        g_staminaBeforeLastPlay = -1;
        g_progBoostActive = false;
        g_lastInvasionFlag = 0;
        g_lastScoreSongId[0] = 0;
        g_lastScoreDiff = 2;
        exitWorldModeSpoof();
    }

    void resetFakeWorldData()
    {
        resetFakeWorldRuntimeState();
        gameSetString(PREF_KEY_WORLD_CURRENT_MAP, "");
        setFakeWorldLockedEndTs(0);

        const char *src = kWorldMapsJson;
        const char *end = kWorldMapsJson + sizeof(kWorldMapsJson) - 1;
        while (src < end)
        {
            const char *idKey = std::strstr(src, "\"map_id\":\"");
            if (!idKey || idKey >= end)
                break;
            const char *idStart = idKey + 10;
            const char *idEnd = std::strchr(idStart, '"');
            if (!idEnd || idEnd >= end)
                break;
            std::string mapId(idStart, static_cast<size_t>(idEnd - idStart));
            char posKey[96];
            char capKey[96];
            snprintf(posKey, sizeof(posKey), "%s%s", PREF_KEY_WORLD_CURR_POSITION_PREFIX, mapId.c_str());
            snprintf(capKey, sizeof(capKey), "%s%s", PREF_KEY_WORLD_CURR_CAPTURE_PREFIX, mapId.c_str());
            gameSetInt(posKey, -1);
            gameSetInt(capKey, 0);
            src = idEnd + 1;
        }
    }

    void installWorldHooks()
    {
        g_mainMenuWorldClick = installTrampoline(
            g_base + OFF_MainMenuScene_onWorldClick,
            reinterpret_cast<void *>(&onMainMenuWorldClick));
        g_mainMenuContinueClick = installTrampoline(
            g_base + OFF_MainMenuScene_onContinueClick,
            reinterpret_cast<void *>(&onMainMenuContinueClick));
        g_continueCb = installTrampoline(
            g_base + OFF_MainMenuScene_continueCb,
            reinterpret_cast<void *>(&onContinueCb));
        g_worldSelectInit = installTrampoline(
            g_base + OFF_WorldSelect_init,
            reinterpret_cast<void *>(&onWorldSelectInit));
        patchWord(g_base + 0x00A10434, 0xD503201F); // NOP: chapters[0] 不再强制显示 EVENT 倒计时
        g_worldMapMeCb = installTrampoline(
            g_base + OFF_OnlineManager_worldMapMeCb,
            reinterpret_cast<void *>(&onWorldMapMeCb));
        g_selectWorldMapCb = installTrampoline(
            g_base + OFF_OnlineManager_selectWorldMapCb,
            reinterpret_cast<void *>(&onSelectWorldMapCb));
        g_worldMapStepsCb = installTrampoline(
            g_base + OFF_OnlineManager_worldMapStepsCb,
            reinterpret_cast<void *>(&onWorldMapStepsCb));
        g_worldTokenCb = installTrampoline(
            g_base + OFF_OnlineManager_worldTokenCb,
            reinterpret_cast<void *>(&onWorldTokenCb));
        g_selectCharacterCb = installTrampoline(
            g_base + OFF_OnlineManager_selectCharacterCb,
            reinterpret_cast<void *>(&onSelectCharacterCb));
        g_selectCharacterAltCb = installTrampoline(
            g_base + OFF_OnlineManager_selectCharacterAltCb,
            reinterpret_cast<void *>(&onSelectCharacterAltCb));
        g_selectCharacterIdCb = installTrampoline(
            g_base + OFF_OnlineManager_selectCharacterIdCb,
            reinterpret_cast<void *>(&onSelectCharacterIdCb));
        g_progBoostCb = installTrampoline(
            g_base + OFF_OnlineManager_progBoostCb,
            reinterpret_cast<void *>(&onProgBoostCb));
        g_charSelectExit = installTrampoline(
            g_base + OFF_CharacterSelect_exit,
            reinterpret_cast<void *>(&onCharSelectExit));
        g_onlineScoreSong = installTrampoline(
            g_base + 0x00AE13E0,
            reinterpret_cast<void *>(&onOnlineScoreSong));
        g_insightCompleteCb = installTrampoline(
            g_base + OFF_OnlineManager_insightCompleteCb,
            reinterpret_cast<void *>(&onInsightCompleteCb));
    }
} // namespace fakeonline

bool fakeOnlineIsInWorldMode(void)
{
#if enableFakeOnlineHook
    return fakeonline::isInWorldMode();
#else
    return false;
#endif
}
