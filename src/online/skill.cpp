// 伪在线角色技能与 Insight 开关修复

#include "online/shared.hpp"
#include "../shared.hpp"
#include "hook.hpp"
#include "offset.hpp"
#include "trampoline.hpp"

#include <algorithm>
#include <cstring>

namespace
{
    Trampoline g_charSelectInsightClick;
    Trampoline g_aiChanInit;

    void onAiChanInit(void *ability)
    {
        if (fakeOnlineIsOnlineMode())
        {
            fakeonline::ScopedOnlineSpoof spoof(fakeonline::OnlineSpoofOptions{false, false, false, false, false});
            reinterpret_cast<void (*)(void *)>(g_aiChanInit.cave)(ability);
            return;
        }
        reinterpret_cast<void (*)(void *)>(g_aiChanInit.cave)(ability);
    }

    bool isMikaSong(const char *songId)
    {
        if (!songId || !songId[0])
            return false;
        static constexpr const char *kMikaSongs[] = {
            "aprilshowers",
            "seventhsense",
            "oshamascramble",
            "breakbreak",
            "straightintolights",
            "virtus",
            "yomibitoshirazu",
            "amazingmightyyyy",
            "cycles",
            "maxrage",
            "infinity",
            "temptation",
        };
        for (const char *s : kMikaSongs)
        {
            if (std::strcmp(songId, s) == 0)
                return true;
        }
        return false;
    }

    void onCharacterSelectInsightClick(void *self)
    {
        if (fakeOnlineIsOnlineMode() && self)
        {
            const int cur = gameGetInt(fakeonline::PREF_KEY_INSIGHT_STATE, 0);
            int next = 5;
            if (cur == 3)
                next = 4;
            else if (cur == 4)
                next = 3;
            else if (cur == 5)
                next = 6;
            else if (cur == 6)
                next = 5;
            gameSetInt(fakeonline::PREF_KEY_INSIGHT_STATE, next);
            reinterpret_cast<void (*)(void *)>(g_base + OFF_CharacterSelect_afterInsightToggle)(self);
            reinterpret_cast<void (*)(void *)>(g_base + OFF_RenderCharUI)(self);
            return;
        }
        reinterpret_cast<void (*)(void *)>(g_charSelectInsightClick.cave)(self);
    }

    int onOnlineManagerGetInsightState(void *)
    {
        if (!fakeOnlineIsOnlineMode())
        {
            const int nativeState = gameGetInt("lastSeenInsightState", 0);
            if (nativeState == 3)
                return 4;
            if (nativeState == 5)
                return 6;
            return nativeState;
        }
        const int fakeState = gameGetInt(fakeonline::PREF_KEY_INSIGHT_STATE, 0);
        return (fakeState >= 3) ? fakeState : 4;
    }
} // namespace

void fakeOnlineInstallSkillHooks(void)
{
#if enableFakeOnlineHook
    static bool s_installed = false;
    if (s_installed)
        return;
    s_installed = true;
    (void)replaceFunction(
        g_base + OFF_OnlineManager_getInsightState,
        reinterpret_cast<void *>(&onOnlineManagerGetInsightState));
    g_charSelectInsightClick = installTrampoline(
        g_base + OFF_CharacterSelect_onInsightClick,
        reinterpret_cast<void *>(&onCharacterSelectInsightClick));
    g_aiChanInit = installTrampoline(
        g_base + OFF_AiChan_init,
        reinterpret_cast<void *>(&onAiChanInit));
#endif
}

void fakeOnlineRefreshInsightRenderPatch(void)
{
    static uint32_t s_origCheck1 = 0;
    static uint32_t s_origSyncCheck = 0;
    static uint32_t s_origCheck2 = 0;
    static bool s_captured = false;
    if (!s_captured)
    {
        s_origCheck1 = readWord(g_base + OFF_RenderCharUI_insightOnlineCheck1);
        s_origSyncCheck = readWord(g_base + OFF_RenderCharUI_insightSyncCheck);
        s_origCheck2 = readWord(g_base + OFF_RenderCharUI_insightOnlineCheck2);
        s_captured = true;
    }

    static int s_insightOnlinePatched = -1;
    const int onlineNow = fakeOnlineIsOnlineMode() ? 1 : 0;
    if (onlineNow == s_insightOnlinePatched)
        return;

    s_insightOnlinePatched = onlineNow;
    patchWord(g_base + OFF_RenderCharUI_insightOnlineCheck1, onlineNow ? 0x52800020u : s_origCheck1);
    patchWord(g_base + OFF_RenderCharUI_insightSyncCheck, onlineNow ? 0x52800020u : s_origSyncCheck);
    patchWord(g_base + OFF_RenderCharUI_insightOnlineCheck2, onlineNow ? 0x52800020u : s_origCheck2);
}

void fakeOnlineApplyCharSkillStats(
    int64_t obj, int cid, float baseFrag, float baseProg, float baseover,
    float &outFrag, float &outProg, float &outover)
{
    if (!obj)
        return;

    if (!fakeOnlineIsOnlineMode())
    {
        if (cid == 98)
            *reinterpret_cast<int *>(obj + 0xE8) = 0;
        else if (cid == 71)
        {
            *reinterpret_cast<int *>(obj + 0xE0) = 1;
            *reinterpret_cast<int *>(obj + 0xE4) = 0;
        }
        return;
    }

    if (cid == 98)
    {
        const int s = potentialCountBeyondScores();
        *reinterpret_cast<int *>(obj + 0xE8) = s;
        const int bonus = (s > 50) ? 50 : (s < 0 ? 0 : s);
        outFrag = baseFrag + static_cast<float>(bonus);
        outProg = baseProg + static_cast<float>(bonus);
        outover = baseover + static_cast<float>(bonus);
    }
    else if (cid == 71)
    {
        *reinterpret_cast<int *>(obj + 0xE0) = 1;
        *reinterpret_cast<int *>(obj + 0xE4) = fakeOnlineGetMayaSkillFlag() ? 1 : 0;
    }
}

namespace fakeonline
{
    void refreshPreferredSongIfActive()
    {
        void *cm = reinterpret_cast<void *(*)()>(g_base + OFF_CharacterManager_getInstance)();
        if (!cm)
            return;
        void *ch = *reinterpret_cast<void *const *>(static_cast<const char *>(cm) + 0x58);
        if (!ch)
            return;
        const int cid = *reinterpret_cast<const int32_t *>(static_cast<const char *>(ch) + 0x0C);
        if (cid != 99)
            return;
        void *ability = *reinterpret_cast<void *const *>(static_cast<const char *>(ch) + 0xD0);
        if (!ability)
            return;
        reinterpret_cast<void (*)(void *)>(g_base + OFF_PreferredSong_init)(ability);
    }

    void computeEffectiveCharStats(
        int character_id, const char *songId, const PlayResultSnapshot *play, CharEffectiveStats &out)
    {
        out = {};
        out.character_id = character_id;
        out.is_uncapped = (settingsIsAwakened(character_id) != 0);

        const CharInfo *ci = nullptr;
        for (const auto &entry : g_char_info)
        {
            if (static_cast<int>(entry.character_id) == character_id)
            {
                ci = &entry;
                break;
            }
        }
        if (ci)
        {
            out.has_uncap = ci->has_uncap;
            out.frag = ci->frag;
            out.prog = ci->prog;
            out.over = ci->over;
            out.skill_id = (out.is_uncapped && ci->skill_id_uncap && ci->skill_id_uncap[0] != 0)
                               ? ci->skill_id_uncap
                               : (ci->skill_id ? ci->skill_id : "");
        }

        if (!isFakeOnline())
        {
            out.frag = 0.0f;
            out.prog = 0.0f;
            out.over = 0.0f;
            return;
        }

        if (character_id == 35)
        {
            out.prog += 60.0f;
        }
        else if (std::strcmp(out.skill_id, "skill_insight_konzetsu") == 0)
        {
            const int bonus = std::clamp(potentialCountBeyondScores(), 0, 50);
            out.frag += static_cast<float>(bonus);
            out.prog += static_cast<float>(bonus);
            out.over += static_cast<float>(bonus);
        }

        if (!play)
            return;

        if (std::strcmp(out.skill_id, "ilith_awakened_skill") == 0)
        {
            if (play->health > 0)
            {
                out.prog_skill_increase += 6.0f;
                out.prog += 6.0f;
            }
        }
        else if (std::strcmp(out.skill_id, "skill_vita") == 0)
        {
            if (play->health > 0 && play->health <= 100)
            {
                const float inc = static_cast<float>(play->health) / 10.0f;
                out.over_skill_increase += inc;
                out.over += inc;
            }
        }
        else if (std::strcmp(out.skill_id, "skill_vita_arc") == 0)
        {
            const float dec = std::min(static_cast<float>(play->far / 2), out.over);
            out.over_skill_increase -= dec;
            out.over -= dec;
        }
        else if (std::strcmp(out.skill_id, "skill_mika") == 0)
        {
            if (play->clear_type != 0 && isMikaSong(songId))
            {
                out.prog_skill_increase += out.prog;
                out.over_skill_increase += out.over;
                out.prog *= 2.0f;
                out.over *= 2.0f;
            }
        }
        else if (std::strcmp(out.skill_id, "skill_hikari_selene") == 0)
        {
            if (play->health > 0 && play->health <= 100)
            {
                const float inc = static_cast<float>((play->health / 10) * 2);
                out.prog_skill_increase += inc;
                out.over_skill_increase += inc;
                out.prog += inc;
                out.over += inc;
            }
        }
        else if (std::strcmp(out.skill_id, "skill_selene") == 0)
        {
            int tiers = 0;
            if (play->combo_interval_bonus > 0)
            {
                tiers = std::clamp(play->combo_interval_bonus, 0, 3);
            }
            else if (const void *lastGr = getLastGameResult())
            {
                const char *gr = static_cast<const char *>(lastGr);
                const int32_t pure = *reinterpret_cast<const int32_t *>(gr + 0x18);
                const int32_t far = *reinterpret_cast<const int32_t *>(gr + 0x1C);
                const int32_t lost = *reinterpret_cast<const int32_t *>(gr + 0x20);
                const int32_t maxCombo = *reinterpret_cast<const int32_t *>(gr + 0x24);
                const int32_t totalNotes = pure + far + lost;
                if (totalNotes > 0)
                {
                    if (far == 0 && lost == 0)
                        tiers = 3;
                    else if (maxCombo > 0)
                        tiers = std::clamp((maxCombo * 3) / totalNotes, 0, 3);
                }
            }
            if (tiers > 0)
            {
                const float inc = static_cast<float>(tiers * 10);
                out.prog_skill_increase += inc;
                out.prog += inc;
            }
        }
        else if (std::strcmp(out.skill_id, "skill_maya_uncap") == 0)
        {
            if (play->maya_gauge > 0)
            {
                const float inc = static_cast<float>(play->maya_gauge);
                out.prog_skill_increase += inc;
                out.over_skill_increase += inc;
                out.prog += inc;
                out.over += inc;
            }
        }
        else if (std::strcmp(out.skill_id, "skill_hikari_tairitsu_debut") == 0)
        {
            if (play->nextstage_bonus > 0)
            {
                out.prog_skill_increase += 20.0f;
                out.over_skill_increase += 20.0f;
                out.prog += 20.0f;
                out.over += 20.0f;
            }
        }
        else if (std::strcmp(out.skill_id, "skill_stream_palette") == 0)
        {
            if (play->sp_lp_win_bonus > 0)
            {
                out.prog_skill_increase += 20.0f;
                out.over_skill_increase += 20.0f;
                out.prog += 20.0f;
                out.over += 20.0f;
            }
        }
        else if (std::strcmp(out.skill_id, "skill_ilith_ivy") == 0)
        {
            const int segs = std::clamp(play->highest_health / 20, 0, 5);
            for (int i = 0; i < segs; ++i)
            {
                if ((i & 1) == 0)
                {
                    out.prog_skill_increase += 10.0f;
                    out.prog += 10.0f;
                }
                else
                {
                    out.over_skill_increase += 10.0f;
                    out.over += 10.0f;
                }
            }
        }
        else if (std::strcmp(out.skill_id, "skill_hikari_vanessa") == 0)
        {
            const int segs = std::clamp(5 - (play->lowest_health / 20), 0, 5);
            for (int i = 0; i < segs; ++i)
            {
                if ((i & 1) == 0)
                {
                    out.prog_skill_increase -= 10.0f;
                    out.prog -= 10.0f;
                }
                else
                {
                    out.over_skill_increase -= 10.0f;
                    out.over -= 10.0f;
                }
            }
        }
        else if (std::strcmp(out.skill_id, "skill_chinatsu") == 0)
        {
            const int segs = std::max(0, play->hp_interval_bonus);
            for (int i = 0; i < segs; ++i)
            {
                if ((i & 1) == 0)
                {
                    out.prog_skill_increase += 5.0f;
                    out.prog += 5.0f;
                }
                else
                {
                    out.over_skill_increase += 5.0f;
                    out.over += 5.0f;
                }
            }
        }
    }
} // namespace fakeonline
