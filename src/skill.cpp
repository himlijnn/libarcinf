/*
 * 不要轻易重构 skill.cpp！可能会出现难以调试的错误
 */

//
// 7.3.0c 相对上一个版本 7.1.0c，角色卡 UI 对象内部节点指针整体 +0x20，角色对象没有变化
//
// ---- 角色对象 obj ---- *(int64_t *)(a1 + 0x310)
//   +0x00C  int    char_id
//   +0x0A8  int    类型 v5：0 = 普通，1 = 觉醒显示组，2 = 觉醒判定组?（maya 71 = 2）
//   +0x0C0  int    等级（20 / 30）
//   +0x0C9  u8     当前显示形态（0 = 未觉醒 / 1 = 觉醒）
//   +0x0CA  u8     !toggle，觉醒图标状态（1 = awaken-icon-closed）
//   +0x0D0  ptr    CharacterAbility（技能对象，觉醒切换后要重建）
//   +0x118  u8     觉醒判定标志（AwakenCheck 0xBB1138 = ldr x8,[x0,#0x118] / cset ne）
//                  注意游戏按 64 位读，我们只写最低字节（与旧版一致，实测可用）
//   +0x120  u8     setupSkill 内部用的另一个标志位，与本模块无关，勿动
//   +0x2D0  ptr    SpecialScene（Finale / Testify 异象，null 会崩渲染链）
//
// ---- 角色卡 UI 对象 a1 ----
//                        7.1.0c   7.3.0c  含义
//   +0x310                0x310    0x310   角色对象指针
//   +0x3E0                0x3E0    0x3E0   glow 底图（glow-ez.png / glow-normal.png）
//   lock-icon(sprite)     0x4D8 →  0x4F8   lock-icon
//   锁定按钮附属          0x4E0 →  0x500   setVisible
//   锁定按钮本体          0x4E8 →  0x508   setVisible + setEnabled
//   awaken-icon(sprite) 0x4F0 →  0x510   awaken-icon-closed / awaken-icon
//   觉醒状态文本          0x4F8 →  0x518   "PRE-AWAKENING" / "AWAKENED"
//   觉醒按钮本体          0x500 →  0x520   setVisible + setEnabled（点击入口）
//   技能描述 Label       0x508 →  0x528   SetLabelText 的目标
//   等级突破「唤醒」按钮   0x538 →  0x558   勿强制显示，会在 UI 外显示并拦截触摸
//
//

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <dlfcn.h>

#include "game.hpp"
#include "hook.hpp"
#include "offset.hpp"
#include "trampoline.hpp"

typedef void (*PFN_FileNameCtor)(void *obj, int charId);
typedef void (*PFN_RefAdd)(void *obj);

typedef void *(*PFN_OnlineSkill)(const void *gameStr);

typedef int64_t (*PFN_RefreshCharState)(int64_t a1, char a2);
typedef int64_t (*PFN_RenderCharUI)(int64_t a1);
typedef int (*PFN_AwakenCheck)(int64_t a1);
typedef int64_t (*PFN_ModifyCharState)(int64_t a1, int64_t a2, char a3, char a4, char a5);

static PFN_FileNameCtor g_file_name_ctor = nullptr;
static PFN_RefAdd g_ref_add = nullptr;
static PFN_OnlineSkill g_online_skill = nullptr;
static PFN_RenderCharUI g_RenderCharUI = nullptr;

static Trampoline g_refresh;
static Trampoline g_render;
static Trampoline g_awaken;
static Trampoline g_modify;
static Trampoline g_userslot1;

static const CharInfo *findChar(int id)
{
    for (int i = 0; i < g_char_num; i++)
        if (g_char_info[i].id == id)
            return &g_char_info[i];
    return nullptr;
}

static bool hasUncap(int id)
{
    const CharInfo *ci = findChar(id);
    return ci && ci->has_uncap;
}

static const char *skillIdForChar(int cid, bool uncap)
{
    const CharInfo *ci = findChar(cid);
    if (!ci)
        return nullptr;
    if (uncap && ci->skill_id_uncap[0])
        return ci->skill_id_uncap;
    return ci->skill_id[0] ? ci->skill_id : nullptr;
}

static bool buildOnlineSkill(int64_t obj, const char *skillId)
{
    if (!obj || !g_online_skill || !skillId || !*skillId)
        return false;
    GameStr name = {};
    gameStrInit(&name, skillId);
    void *ab = g_online_skill(&name);
    gameStrFree(&name);

    if (!ab)
        return false;

    g_ref_add(ab);
    *reinterpret_cast<void **>(obj + 208) = ab;
    return true;
}

static void rebuildSkill(int64_t obj, int cid)
{
    const CharInfo *ci = findChar(cid);
    if (!obj || !ci)
        return;
    if (!ci->skill_id_uncap[0])
        return;
    const char *sid = settingsIsAwakened(cid) ? ci->skill_id_uncap : ci->skill_id;

    if (!sid[0] || !buildOnlineSkill(obj, sid))
        *reinterpret_cast<void **>(obj + 208) = nullptr;
}

static bool isCharUnlocked(int cid)
{
    if (cid < 0)
        return false;
    void *cm = reinterpret_cast<void *(*)()>(g_base + OFF_CharacterManager_getInstance)();
    if (!cm)
        return false;
    const int *begin = *reinterpret_cast<const int *const *>(cm);
    const int *end = *reinterpret_cast<const int *const *>(static_cast<const char *>(cm) + 0x08);
    if (!begin || !end || begin > end)
        return false;
    for (const int *it = begin; it != end; ++it)
    {
        if (*it == cid)
            return true;
    }
    return false;
}

static bool isSkillSealed()
{
    auto *gmPtr = *reinterpret_cast<void ***>(g_base + OFF_GameManager_ptr);
    void *gm = gmPtr ? *gmPtr : nullptr;
    void *sub = gm ? *reinterpret_cast<void **>(static_cast<char *>(gm) + 0x78) : nullptr;
    return sub && (*reinterpret_cast<const uint8_t *>(static_cast<const char *>(sub) + 0xC) != 0);
}

static void setNodeVisible(int64_t node_addr_field, bool vis)
{
    void *node = *(void **)(node_addr_field);
    if (!node || !*(void **)node)
        return;
    typedef void (*SV)(void *, bool);
    SV sv = *(SV *)((char *)*(void **)node + 336);
    if (sv)
        sv(node, vis);
}

static void setWidgetEnabled(int64_t node_addr_field, bool en)
{
    void *node = *(void **)(node_addr_field);
    if (!node || !*(void **)node)
        return;
    typedef void (*SE)(void *, bool);
    SE se = *(SE *)((char *)*(void **)node + 1368);
    if (se)
        se(node, en);
}

static void setLabelColor3B(int64_t node_addr_field, const uint8_t rgb[4])
{
    void *node = *(void **)(node_addr_field);
    if (!node || !*(void **)node)
        return;
    typedef void (*SC)(void *, const uint8_t *);
    SC sc = *(SC *)((char *)*(void **)node + 0x4A0);
    if (sc)
        sc(node, rgb);
}

static Trampoline g_getFrag;
static Trampoline g_renderOnlineBranch;
static Trampoline g_calcRewards;
static Trampoline g_rewardInit;
static Trampoline g_charSelectLoadPresets;
static Trampoline g_selectLoadoutSlot;
static Trampoline g_selectAvatarSlot;
static Trampoline g_awakenToggle;
static Trampoline g_axiomLight;
static Trampoline g_axiomOpacity;
static bool g_forceAwakenCaller = false;

__attribute__((used)) static uintptr_t g_renderOnlineBranch_cave __asm__("g_renderOnlineBranch_cave") = 0;
__attribute__((used)) static uintptr_t g_axiomLight_cave __asm__("g_axiomLight_cave") = 0;
__attribute__((used)) static uintptr_t g_axiomOpacity_cave __asm__("g_axiomOpacity_cave") = 0;
__attribute__((used)) static uintptr_t g_axiomOpacity_skip __asm__("g_axiomOpacity_skip") = 0;
__attribute__((used)) static uintptr_t g_calcRewards_cave __asm__("g_calcRewards_cave") = 0;
__attribute__((used)) static uintptr_t g_charSelectLoadPresets_cave __asm__("g_charSelectLoadPresets_cave") = 0;
__attribute__((used)) static uintptr_t g_charSelectLoadPresets_done __asm__("g_charSelectLoadPresets_done") = 0;

static void skillLog(const char *fmt, ...)
{
    typedef int (*PFN_Log)(int, const char *, const char *, ...);
    static PFN_Log fn = nullptr;
    if (!fn)
    {
        fn = reinterpret_cast<PFN_Log>(dlsym(RTLD_DEFAULT, "__android_log_print"));
        if (!fn)
        {
            if (void *h = dlopen("liblog.so", RTLD_LAZY))
                fn = reinterpret_cast<PFN_Log>(dlsym(h, "__android_log_print"));
        }
    }
    if (!fn)
        return;
    char buf[256];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    fn(4, "arcinf", "%s", buf);
}

static void applyCharStats(int64_t obj, int cid)
{
    if (!obj)
        return;
    const CharInfo *ci = findChar(cid);
    if (!ci)
        return;
    float frag = ci->frag;
    float prog = ci->step;
    float over = ci->over;
    const int level = ci->has_uncap ? 30 : 20;

    if (!fakeOnlineIsOnlineMode())
    {
        frag = 0.0f;
        prog = 0.0f;
        over = 0.0f;
        if (cid == 98)
            *reinterpret_cast<int *>(obj + 0xE8) = 0;
    }
    else if (cid == 98)
    {
        const int s = potentialCountBeyondScores();
        *reinterpret_cast<int *>(obj + 0xE8) = s;
        const int bonus = (s > 50) ? 50 : (s < 0 ? 0 : s);
        frag = ci->frag + static_cast<float>(bonus);
        prog = ci->step + static_cast<float>(bonus);
        over = ci->over + static_cast<float>(bonus);
    }

    *reinterpret_cast<float *>(obj + 0xAC) = frag;
    *reinterpret_cast<float *>(obj + 0xB0) = prog;
    *reinterpret_cast<float *>(obj + 0xB4) = over;
    *reinterpret_cast<int *>(obj + 0xB8) = static_cast<int>(frag);
    *reinterpret_cast<int *>(obj + 0xBC) = static_cast<int>(prog);
    *reinterpret_cast<int *>(obj + 0xC0) = level;
    *reinterpret_cast<int *>(obj + 0xC4) = level;
}

void skillApplyActiveCharStats(void)
{
    void *cm = reinterpret_cast<void *(*)()>(g_base + OFF_CharacterManager_getInstance)();
    if (!cm)
        return;

    auto applyPtr = [](void *ch)
    {
        if (!ch)
            return;
        int cid = *reinterpret_cast<int *>(reinterpret_cast<uintptr_t>(ch) + 0xC);
        applyCharStats(reinterpret_cast<int64_t>(ch), cid);
    };

    applyPtr(*reinterpret_cast<void *const *>(reinterpret_cast<uintptr_t>(cm) + 0x58));
    applyPtr(*reinterpret_cast<void *const *>(reinterpret_cast<uintptr_t>(cm) + 0x68));

    void **begin = *reinterpret_cast<void ***>(reinterpret_cast<uintptr_t>(cm) + 0x18);
    void **end = *reinterpret_cast<void ***>(reinterpret_cast<uintptr_t>(cm) + 0x20);
    if (begin && end && begin <= end)
    {
        for (void **it = begin; it != end; ++it)
            applyPtr(*it);
    }
}

static float onCharacterGetFrag(void *ch)
{
    if (ch)
    {
        int cid = *reinterpret_cast<int *>(reinterpret_cast<uintptr_t>(ch) + 0xC);
        applyCharStats(reinterpret_cast<int64_t>(ch), cid);
    }
    return reinterpret_cast<float (*)(void *)>(g_getFrag.cave)(ch);
}

__attribute__((used)) extern "C" int skillIsOnlineHelper(void) __asm__("skillIsOnlineHelper");
__attribute__((used)) extern "C" int skillIsOnlineHelper(void)
{
    return fakeOnlineIsOnlineMode() ? 1 : 0;
}

__attribute__((used)) extern "C" void skillPrepCalcRewards(void *ch) __asm__("skillPrepCalcRewards");
__attribute__((used)) extern "C" void skillPrepCalcRewards(void *ch)
{
    int cid = ch ? *reinterpret_cast<int *>(reinterpret_cast<uintptr_t>(ch) + 0xC) : -1;
    if (ch)
        applyCharStats(reinterpret_cast<int64_t>(ch), cid);
    skillApplyActiveCharStats();
    float f = ch ? *reinterpret_cast<float *>(reinterpret_cast<uintptr_t>(ch) + 0xAC) : -1.0f;
    skillLog("skillPrepCalcRewards ch=%p cid=%d frag=%.1f", ch, cid, f);
}

__attribute__((naked)) static void onRenderCharUIOnlineBranch(void)
{
    asm volatile(
        "stp x0, x1, [sp, #-0x30]!\n"
        "stp x2, x3, [sp, #0x10]\n"
        "str x30, [sp, #0x20]\n"
        "bl  skillIsOnlineHelper\n"
        "cbz w0, 1f\n"
        "mov w21, #1\n"
        "mov w28, #1\n"
        "mov w22, #1\n"
        "1:\n"
        "ldr x30, [sp, #0x20]\n"
        "ldp x2, x3, [sp, #0x10]\n"
        "ldp x0, x1, [sp], #0x30\n"
        "adrp x16, g_renderOnlineBranch_cave\n"
        "ldr x16, [x16, #:lo12:g_renderOnlineBranch_cave]\n"
        "br x16\n");
}

__attribute__((naked)) static void onStoryAxiomBtnLight(void)
{
    asm volatile(
        "stp x0, x1, [sp, #-0x30]!\n"
        "stp x2, x3, [sp, #0x10]\n"
        "str x30, [sp, #0x20]\n"
        "bl  skillIsOnlineHelper\n"
        "cbz w0, 1f\n"
        "mov w21, #1\n"
        "1:\n"
        "ldr x30, [sp, #0x20]\n"
        "ldp x2, x3, [sp, #0x10]\n"
        "ldp x0, x1, [sp], #0x30\n"
        "adrp x16, g_axiomLight_cave\n"
        "ldr x16, [x16, #:lo12:g_axiomLight_cave]\n"
        "br x16\n");
}

__attribute__((naked)) static void onStoryAxiomBtnOpacity(void)
{
    asm volatile(
        "stp x0, x1, [sp, #-0x30]!\n"
        "stp x2, x3, [sp, #0x10]\n"
        "str x30, [sp, #0x20]\n"
        "bl  skillIsOnlineHelper\n"
        "mov w17, w0\n"
        "ldr x30, [sp, #0x20]\n"
        "ldp x2, x3, [sp, #0x10]\n"
        "ldp x0, x1, [sp], #0x30\n"
        "cbnz w17, 1f\n"
        "adrp x16, g_axiomOpacity_cave\n"
        "ldr x16, [x16, #:lo12:g_axiomOpacity_cave]\n"
        "br x16\n"
        "1:\n"
        "adrp x16, g_axiomOpacity_skip\n"
        "ldr x16, [x16, #:lo12:g_axiomOpacity_skip]\n"
        "br x16\n");
}

static bool onRewardInit(void *self, void *playAward, int a2, int isOnline, int mode, int a5, void *a6)
{
    if (fakeOnlineIsOnlineMode())
    {
        isOnline = 1;
        skillApplyActiveCharStats();
    }
    float mult = playAward ? *reinterpret_cast<float *>(reinterpret_cast<uintptr_t>(playAward) + 0x24) : -1.0f;
    skillLog("onRewardInit self=%p playAward=%p isOnline=%d mode=%d fragMult=%.3f",
             self, playAward, isOnline, mode, mult);
    return reinterpret_cast<bool (*)(void *, void *, int, int, int, int, void *)>(
        g_rewardInit.cave)(self, playAward, a2, isOnline, mode, a5, a6);
}

__attribute__((naked)) static void onCalcRewards(void)
{
    asm volatile(
        "stp x0, x1, [sp, #-0x60]!\n"
        "stp x2, x3, [sp, #0x10]\n"
        "stp x4, x5, [sp, #0x20]\n"
        "stp x6, x7, [sp, #0x30]\n"
        "stp x8, x30, [sp, #0x40]\n"
        "bl  skillIsOnlineHelper\n"
        "cbz w0, 1f\n"
        "ldr x0, [sp, #0x08]\n"
        "bl  skillPrepCalcRewards\n"
        "mov w17, #1\n"
        "str x17, [sp, #0x10]\n"
        "1:\n"
        "ldp x8, x30, [sp, #0x40]\n"
        "ldp x6, x7, [sp, #0x30]\n"
        "ldp x4, x5, [sp, #0x20]\n"
        "ldp x2, x3, [sp, #0x10]\n"
        "ldp x0, x1, [sp], #0x60\n"
        "adrp x16, g_calcRewards_cave\n"
        "ldr x16, [x16, #:lo12:g_calcRewards_cave]\n"
        "br x16\n");
}

static void forceAwakenUi(int64_t a1, int64_t obj, int cid)
{
    if (!obj || cid < 0 || cid >= g_char_num || !hasUncap(cid))
        return;
    setNodeVisible(a1 + 1296, true);
    setNodeVisible(a1 + 1304, true);
    setNodeVisible(a1 + 1312, true);
    setWidgetEnabled(a1 + 1312, true);
}

int64_t onRenderCharUI(int64_t a1)
{
    getPrefs::Awakened();

    int64_t preObj = a1 ? *(int64_t *)(a1 + 784) : 0;
    int preCid = preObj ? *(int *)(preObj + 12) : -1;
    applyCharStats(preObj, preCid);
    skillApplyActiveCharStats();

    int64_t ret = ((PFN_RenderCharUI)g_render.cave)(a1);

    int64_t obj = a1 ? *(int64_t *)(a1 + 784) : 0;
    int cid = obj ? *(int *)(obj + 12) : -1;
    applyCharStats(obj, cid);
    forceAwakenUi(a1, obj, cid);
    if (fakeOnlineIsOnlineMode())
    {
        setNodeVisible(a1 + 0x558, false);
        setWidgetEnabled(a1 + 0x558, false);
        for (int off = 0x560; off <= 0x588; off += 8)
            setNodeVisible(a1 + off, false);
        if (cid >= 0 && cid < g_char_num && hasUncap(cid) && !settingsIsAwakened(cid))
        {
            setNodeVisible(a1 + 0x540, false);
            setWidgetEnabled(a1 + 0x540, false);
            static constexpr uint8_t kAwakenedLvColor[4] = {0xD2, 0xC8, 0xFC, 0xFF};
            setLabelColor3B(a1 + 0x548, kAwakenedLvColor);
            setLabelColor3B(a1 + 0x550, kAwakenedLvColor);
        }
    }
    if (a1 && (!isCharUnlocked(cid) || isSkillSealed()))
    {
        setNodeVisible(a1 + 0x5C0, false);
        setNodeVisible(a1 + 0x5C8, false);
        setNodeVisible(a1 + 0x5D0, false);
    }
    return ret;
}

int onAwakenCheck(int64_t a1)
{
    int ret = ((PFN_AwakenCheck)g_awaken.cave)(a1);

    int cid = a1 ? *(int *)(a1 + 12) : -1;
    if (cid >= 0 && cid < g_char_num && hasUncap(cid))
        return ret | 1;
    return ret;
}

int64_t onModifyCharState(int64_t a1, int64_t a2, char a3, char a4, char a5)
{

    uintptr_t lr;
    asm volatile("mov %0, x30" : "=r"(lr));

    getPrefs::Awakened();

    uintptr_t caller = lr - g_base;
    int cid = a2 ? *(int *)(a2 + 12) : -1;
    bool isAwaken = g_forceAwakenCaller || (caller == OFF_AWAKEN_CALLER);
    if (isAwaken && cid >= 0 && cid < g_char_num && hasUncap(cid))
    {
        settingsSetAwaken(cid, !settingsIsAwakened(cid));
        const int on = settingsIsAwakened(cid);
        *(uint8_t *)(a2 + 201) = (uint8_t)on;
        *(uint8_t *)(a2 + 280) = (uint8_t)on;
        *(int *)(a2 + 168) = on;
        *(uint8_t *)(a2 + 202) = (uint8_t)(on ? 0 : 1);
        *(int *)(a2 + 192) = 30;
        applyCharStats(a2, cid);
        rebuildSkill(a2, cid);
    }

    return ((PFN_ModifyCharState)g_modify.cave)(a1, a2, a3, a4, a5);
}

int64_t onRefreshCharState(int64_t a1, char a2)
{
    uintptr_t lr;
    asm volatile("mov %0, x30" : "=r"(lr));

    getPrefs::Awakened();

    uintptr_t off = lr - g_base;

    int64_t obj = a1 ? *(int64_t *)(a1 + 784) : 0;
    int cid = obj ? *(int *)(obj + 12) : -1;
    bool isAwakenBtn = (off == OFF_AWAKEN_CALL);

    int64_t ret = ((PFN_RefreshCharState)g_refresh.cave)(a1, a2);

    if (obj && cid >= 0 && cid < g_char_num && hasUncap(cid))
    {
        const int on = settingsIsAwakened(cid);
        if (isAwakenBtn)
            *(uint8_t *)(obj + 201) = (uint8_t)on;
        *(uint8_t *)(obj + 202) = (uint8_t)(on ? 0 : 1);
        *(int *)(obj + 192) = 30;
    }
    if (obj && cid >= 0)
        applyCharStats(obj, cid);

    if (isAwakenBtn)
        g_RenderCharUI(a1);

    if (a1 && (!isCharUnlocked(cid) || isSkillSealed()))
    {
        setNodeVisible(a1 + 0x5C0, false);
        setNodeVisible(a1 + 0x5C8, false);
        setNodeVisible(a1 + 0x5D0, false);
    }
    return ret;
}

int64_t setupSkill(int64_t obj, int char_id)
{

    // 此处在游戏启动时读取 autoPlay
    // 玩家未打开设置界面点选，也能加载 auto 开关状态
    getPrefs::Awakened();
    getPrefs::AutoPlay();
    getPrefs::Konzetsu();

    *reinterpret_cast<int *>(obj + 12) = char_id;
    *reinterpret_cast<uint8_t *>(obj + 201) = 0;
    if (hasUncap(char_id))
        *reinterpret_cast<uint8_t *>(obj + 201) = (uint8_t)settingsIsAwakened(char_id);

    g_file_name_ctor(reinterpret_cast<void *>(obj), char_id);
    applyCharStats(obj, char_id);

    const CharInfo *ci = findChar(char_id);

    if (!ci && char_id != -1)
        return 0;

    int v5 = 0;
    switch (char_id)
    {
    case 3:
    case 6:
        v5 = 2;
        break;
    case 31:
    case 32:
    case 38:
    case 51:
    case 52:
    case 60:
    case 74:
        v5 = 1;
        break;
    default:
        break;
    }

    if (ci)
    {
        const bool uncap = settingsIsAwakened(char_id) != 0;
        const char *sid = skillIdForChar(char_id, uncap);
        if (sid)
            buildOnlineSkill(obj, sid);
    }

    *reinterpret_cast<int *>(obj + 168) = v5;
    *reinterpret_cast<int *>(obj + 192) = hasUncap(char_id) ? 30 : 20;

    if (char_id >= 0 && char_id < g_char_num && hasUncap(char_id))
    {
        const int on = settingsIsAwakened(char_id);
        *reinterpret_cast<int *>(obj + 168) = on;
        *reinterpret_cast<uint8_t *>(obj + 202) = (uint8_t)(on ? 0 : 1);
    }
    return 1;
}

struct FakeUserSlot
{
    uint8_t pad[0x28]; // 使得 &slot + 0x28 == name，与原函数里的 add x1,x9,#0x28 对齐
    uint8_t name[24];
    uint8_t tail[0x28];
};

__attribute__((used)) static FakeUserSlot g_fake_user __asm__("g_fake_user") =
    []() constexpr
{
    FakeUserSlot slot = {};
    constexpr size_t n = sizeof(CHAR101USERNAME) - 1;
    slot.name[0] = static_cast<uint8_t>(n << 1);
    for (size_t i = 0; i < n; i++)
        slot.name[1 + i] = static_cast<uint8_t>(CHAR101USERNAME[i]);
    return slot;
}();

void skillSyncChar101Username(const char *name)
{
    const char *src = (name && name[0]) ? name : CHAR101USERNAME;
    size_t len = __builtin_strlen(src);
    if (len > 22)
        len = 22;
    memset(g_fake_user.name, 0, sizeof(g_fake_user.name));
    g_fake_user.name[0] = static_cast<uint8_t>(len << 1);
    for (size_t i = 0; i < len; ++i)
        g_fake_user.name[1 + i] = static_cast<uint8_t>(src[i]);
}

__attribute__((used)) static uintptr_t g_border1_normal __asm__("g_border1_normal") = 0;
__attribute__((used)) static uintptr_t g_border1_max __asm__("g_border1_max") = 0;
__attribute__((used)) static uintptr_t g_border2_normal __asm__("g_border2_normal") = 0;
__attribute__((used)) static uintptr_t g_border2_max __asm__("g_border2_max") = 0;

__attribute__((naked)) static void onBorderCheck1(void)
{
    asm volatile(
        "stp x0, x1, [sp, #-0x30]!\n"
        "stp x2, x3, [sp, #0x10]\n"
        "str x30, [sp, #0x20]\n"
        "bl  skillIsOnlineHelper\n"
        "cbz w0, 1f\n"
        "ldr x30, [sp, #0x20]\n"
        "ldp x2, x3, [sp, #0x10]\n"
        "ldp x0, x1, [sp], #0x30\n"
        "ldr x8, [x19, #0x4c0]\n"
        "ldr w8, [x8, #0xc0]\n"
        "cmp w8, #0x1e\n"
        "b.ne 2f\n"
        "adrp x16, g_border1_max\n"
        "ldr x16, [x16, #:lo12:g_border1_max]\n"
        "br  x16\n"
        "1:\n"
        "ldr x30, [sp, #0x20]\n"
        "ldp x2, x3, [sp, #0x10]\n"
        "ldp x0, x1, [sp], #0x30\n"
        "mov w8, #1\n"
        "2:\n"
        "adrp x16, g_border1_normal\n"
        "ldr x16, [x16, #:lo12:g_border1_normal]\n"
        "br  x16\n");
}

__attribute__((naked)) static void onBorderCheck2(void)
{
    asm volatile(
        "stp x0, x1, [sp, #-0x30]!\n"
        "stp x2, x3, [sp, #0x10]\n"
        "str x30, [sp, #0x20]\n"
        "bl  skillIsOnlineHelper\n"
        "cbz w0, 1f\n"
        "ldr x30, [sp, #0x20]\n"
        "ldp x2, x3, [sp, #0x10]\n"
        "ldp x0, x1, [sp], #0x30\n"
        "ldr x8, [x19, #0x4c0]\n"
        "ldr w8, [x8, #0xc0]\n"
        "cmp w8, #0x1e\n"
        "b.ne 2f\n"
        "adrp x16, g_border2_max\n"
        "ldr x16, [x16, #:lo12:g_border2_max]\n"
        "br  x16\n"
        "1:\n"
        "ldr x30, [sp, #0x20]\n"
        "ldp x2, x3, [sp, #0x10]\n"
        "ldp x0, x1, [sp], #0x30\n"
        "mov w8, #1\n"
        "2:\n"
        "adrp x16, g_border2_normal\n"
        "ldr x16, [x16, #:lo12:g_border2_normal]\n"
        "br  x16\n");
}

__attribute__((used)) static uintptr_t g_userslot1_add __asm__("g_userslot1_add") = 0;

__attribute__((naked)) static void onUserSlot1(void)
{
    asm volatile(
        "cbz  x9, 9f\n"
        "ldr  x9, [x9, #0xd0]\n"
        "cbz  x9, 9f\n"
        "ldrb w17, [x9, #0x28]\n"
        "tbz  w17, #0, 1f\n"
        "ldr  x16, [x9, #0x38]\n"
        "cbz  x16, 9f\n"
        "ldr  x16, [x9, #0x30]\n"
        "cmp  x16, #256\n"
        "b.lo 8f\n"
        "b    9f\n"
        "1:\n"
        "cmp  w17, #44\n"
        "b.ls 8f\n"
        "9:\n"
        "adrp x9, g_fake_user\n"
        "add  x9, x9, :lo12:g_fake_user\n"
        "8:\n"
        "sturb w8, [x29, #-0x1c]\n"
        "ldr  w8, [x0, #0xac]\n"
        "stur w10, [x29, #-0x18]\n"
        "adrp x16, g_userslot1_add\n"
        "ldr  x16, [x16, #:lo12:g_userslot1_add]\n"
        "br   x16");
}

__attribute__((used)) extern "C" void skillInitCharSelectPresets(int64_t charSelect) __asm__("skillInitCharSelectPresets");
__attribute__((used)) extern "C" void skillInitCharSelectPresets(int64_t charSelect)
{
    if (!charSelect)
        return;
    int presets[3] = {-1, -1, -1};
    fakeOnlineLoadPresets(presets);
    void *old = *reinterpret_cast<void **>(charSelect + 0x498);
    if (old)
    {
        reinterpret_cast<void (*)(void *)>(g_base + OFF_OperatorDelete)(old);
    }
    int *buf = reinterpret_cast<int *>(
        reinterpret_cast<void *(*)(size_t)>(g_base + OFF_OperatorNew)(3 * sizeof(int)));
    buf[0] = presets[0];
    buf[1] = presets[1];
    buf[2] = presets[2];
    *reinterpret_cast<int **>(charSelect + 0x498) = buf;
    *reinterpret_cast<int **>(charSelect + 0x4A0) = buf + 3;
    *reinterpret_cast<int **>(charSelect + 0x4A8) = buf + 3;
}

__attribute__((naked)) static void onCharSelectLoadPresets(void)
{
    asm volatile(
        "stp x0, x1, [sp, #-0x30]!\n"
        "stp x2, x3, [sp, #0x10]\n"
        "str x30, [sp, #0x20]\n"
        "bl  skillIsOnlineHelper\n"
        "cbz w0, 1f\n"
        "ldr x30, [sp, #0x20]\n"
        "ldp x2, x3, [sp, #0x10]\n"
        "ldp x0, x1, [sp], #0x30\n"
        "ldr x0, [x20, #0x478]\n"
        "ldr x8, [x0]\n"
        "ldr x8, [x8, #0x1f0]\n"
        "mov w2, #3\n"
        "mov x1, x21\n"
        "blr x8\n"
        "mov x0, x20\n"
        "bl  skillInitCharSelectPresets\n"
        "adrp x16, g_charSelectLoadPresets_done\n"
        "ldr x16, [x16, #:lo12:g_charSelectLoadPresets_done]\n"
        "br  x16\n"
        "1:\n"
        "ldr x30, [sp, #0x20]\n"
        "ldp x2, x3, [sp, #0x10]\n"
        "ldp x0, x1, [sp], #0x30\n"
        "adrp x16, g_charSelectLoadPresets_cave\n"
        "ldr x16, [x16, #:lo12:g_charSelectLoadPresets_cave]\n"
        "br  x16\n");
}

__attribute__((used)) static uintptr_t g_charSelectPresetCheck_done __asm__("g_charSelectPresetCheck_done") = 0;
__attribute__((used)) static uintptr_t g_charSelectPresetCheck_empty __asm__("g_charSelectPresetCheck_empty") = 0;
__attribute__((used)) static uintptr_t g_charSelectPresetCheck_isLoggedIn __asm__("g_charSelectPresetCheck_isLoggedIn") = 0;

__attribute__((naked)) static void onCharSelectPresetCheck(void)
{
    asm volatile(
        "stp x0, x1, [sp, #-0x30]!\n"
        "stp x2, x3, [sp, #0x10]\n"
        "str x30, [sp, #0x20]\n"
        "bl  skillIsOnlineHelper\n"
        "cbnz w0, 1f\n"
        "ldr x30, [sp, #0x20]\n"
        "ldp x2, x3, [sp, #0x10]\n"
        "ldp x0, x1, [sp], #0x30\n"
        "ldr x0, [x20, #0x5e0]\n"
        "adrp x16, g_charSelectPresetCheck_isLoggedIn\n"
        "ldr x16, [x16, #:lo12:g_charSelectPresetCheck_isLoggedIn]\n"
        "blr x16\n"
        "cbnz w0, 2f\n"
        "adrp x16, g_charSelectPresetCheck_empty\n"
        "ldr x16, [x16, #:lo12:g_charSelectPresetCheck_empty]\n"
        "br  x16\n"
        "1:\n"
        "ldr x30, [sp, #0x20]\n"
        "ldp x2, x3, [sp, #0x10]\n"
        "ldp x0, x1, [sp], #0x30\n"
        "2:\n"
        "ldr x9, [x20, #0x4a0]\n"
        "adrp x16, g_charSelectPresetCheck_done\n"
        "ldr x16, [x16, #:lo12:g_charSelectPresetCheck_done]\n"
        "br  x16\n");
}

static int onGetAvatarCharId(void *cm)
{
    if (!cm)
        return -1;
    if (fakeOnlineIsOnlineMode())
    {
        int saved = fakeOnlineLoadAvatar();
        *reinterpret_cast<int *>(static_cast<char *>(cm) + 0x60) = saved;
        return saved;
    }
    int cur = *reinterpret_cast<int *>(static_cast<char *>(cm) + 0x60);
    if (cur != -1)
        return cur;
    void **begin = *reinterpret_cast<void ***>(static_cast<char *>(cm) + 0x18);
    void **end = *reinterpret_cast<void ***>(static_cast<char *>(cm) + 0x20);
    for (void **it = begin; it && end && it != end; ++it)
    {
        if (*it && *reinterpret_cast<uint8_t *>(static_cast<char *>(*it) + 0xD8) != 0)
        {
            cur = *reinterpret_cast<int *>(static_cast<char *>(*it) + 0xC);
            *reinterpret_cast<int *>(static_cast<char *>(cm) + 0x60) = cur;
        }
    }
    return cur;
}

static void onSelectAvatarSlot(int64_t self, int prevId)
{
    reinterpret_cast<void (*)(int64_t, int)>(g_selectAvatarSlot.cave)(self, prevId);
    if (fakeOnlineIsOnlineMode() && self)
    {
        int avatarId = *reinterpret_cast<int *>(self + 0x4D0);
        fakeOnlineSaveAvatar(avatarId);
        void *cm = reinterpret_cast<void *(*)()>(g_base + OFF_CharacterManager_getInstance)();
        if (cm)
            *reinterpret_cast<int *>(static_cast<char *>(cm) + 0x60) = avatarId;
    }
}

static void onSelectLoadoutSlot(int64_t self, int slotIdx)
{
    reinterpret_cast<void (*)(int64_t, int)>(g_selectLoadoutSlot.cave)(self, slotIdx);
    if (fakeOnlineIsOnlineMode() && self)
    {
        int *begin = *reinterpret_cast<int **>(self + 0x498);
        int *end = *reinterpret_cast<int **>(self + 0x4A0);
        if (begin && end && (end - begin) >= 3)
            fakeOnlineSavePresets(begin);
    }
}

static void onAwakenToggle(int64_t self)
{
    if (self)
    {
        int64_t delegate = *reinterpret_cast<int64_t *>(self + 0x5E8);
        int64_t obj = *reinterpret_cast<int64_t *>(self + 0x310);
        if (delegate && obj)
        {
            g_forceAwakenCaller = true;
            onModifyCharState(delegate, obj, 1, 0, 1);
            g_forceAwakenCaller = false;
            return;
        }
    }
    reinterpret_cast<void (*)(int64_t)>(g_awakenToggle.cave)(self);
}

void installSkillHook()
{
    (void)dlopen(TARGET, RTLD_NOW | RTLD_GLOBAL);

    g_file_name_ctor = (PFN_FileNameCtor)(g_base + OFF_FileNameCtor);
    g_ref_add = (PFN_RefAdd)(g_base + OFF_RefAdd);
    g_online_skill = (PFN_OnlineSkill)(g_base + OFF_OnlineSkill);
    g_RenderCharUI = (PFN_RenderCharUI)(g_base + OFF_RenderCharUI);

    (void)replaceFunction(g_base + OFF_Init, (void *)&setupSkill);

    g_refresh = installTrampoline(g_base + OFF_RefreshCharState, (void *)&onRefreshCharState);
    g_render = installTrampoline(g_base + OFF_RenderCharUI, (void *)&onRenderCharUI);
    g_awaken = installTrampoline(g_base + OFF_AwakenCheck, (void *)&onAwakenCheck);
    g_modify = installTrampoline(g_base + OFF_ModifyCharState, (void *)&onModifyCharState);
    g_getFrag = installTrampoline(g_base + OFF_Character_getFrag, (void *)&onCharacterGetFrag);
    g_renderOnlineBranch = installTrampoline(g_base + OFF_RenderCharUI_OnlineBranch, (void *)&onRenderCharUIOnlineBranch);
    g_renderOnlineBranch_cave = reinterpret_cast<uintptr_t>(g_renderOnlineBranch.cave);
    g_calcRewards = installTrampoline(g_base + OFF_Result_calcRewards, (void *)&onCalcRewards);
    g_calcRewards_cave = reinterpret_cast<uintptr_t>(g_calcRewards.cave);
    g_rewardInit = installTrampoline(g_base + OFF_Reward_init, (void *)&onRewardInit);
    /*
    patchWord(g_base + OFF_CharacterSelect_exitSkipSealLoading, 0xD503201F); // nop cbnz w8, #0x17da7cc（退出角色界面不因技能锁定弹出 LoadingLayer）
     */
    g_border1_normal = g_base + OFF_CharacterSelect_borderCheck1Normal;
    g_border1_max = g_base + OFF_CharacterSelect_borderCheck1Max;
    g_border2_normal = g_base + OFF_CharacterSelect_borderCheck2Normal;
    g_border2_max = g_base + OFF_CharacterSelect_borderCheck2Max;
    (void)installTrampoline(g_base + OFF_CharacterSelect_borderCheck1, (void *)&onBorderCheck1);
    (void)installTrampoline(g_base + OFF_CharacterSelect_borderCheck2, (void *)&onBorderCheck2);
    g_charSelectLoadPresets = installTrampoline(g_base + OFF_CharacterSelect_loadPresets, (void *)&onCharSelectLoadPresets);
    g_charSelectLoadPresets_cave = reinterpret_cast<uintptr_t>(g_charSelectLoadPresets.cave);
    g_charSelectLoadPresets_done = g_base + OFF_CharacterSelect_loadPresetsDone;
    g_charSelectPresetCheck_done = g_base + OFF_CharacterSelect_presetCheckDone;
    g_charSelectPresetCheck_empty = g_base + OFF_CharacterSelect_presetCheckEmpty;
    g_charSelectPresetCheck_isLoggedIn = g_base + OFF_OnlineManager_isLoggedIn;
    (void)installTrampoline(g_base + OFF_CharacterSelect_presetCheck, (void *)&onCharSelectPresetCheck);
    g_selectLoadoutSlot = installTrampoline(g_base + OFF_CharacterSelect_onSelectLoadoutSlot, (void *)&onSelectLoadoutSlot);
    g_selectAvatarSlot = installTrampoline(g_base + OFF_CharacterSelect_onSelectAvatarSlot, (void *)&onSelectAvatarSlot);
    (void)replaceFunction(g_base + OFF_CharacterManager_getAvatarCharId, (void *)&onGetAvatarCharId);
    g_awakenToggle = installTrampoline(g_base + OFF_CharacterSelect_onAwakenToggle, (void *)&onAwakenToggle);
    g_axiomLight = installTrampoline(g_base + OFF_Story_axiomBtnLight, (void *)&onStoryAxiomBtnLight);
    g_axiomLight_cave = reinterpret_cast<uintptr_t>(g_axiomLight.cave);
    g_axiomOpacity = installTrampoline(g_base + OFF_Story_axiomBtnOpacity, (void *)&onStoryAxiomBtnOpacity);
    g_axiomOpacity_cave = reinterpret_cast<uintptr_t>(g_axiomOpacity.cave);
    g_axiomOpacity_skip = g_base + OFF_Story_axiomBtnOpacitySkip;
    g_userslot1_add = g_base + OFF_CHAR101USERNAME_ADD;
    g_userslot1 = installTrampoline(g_base + (OFF_CHAR101USERNAME_ADD - 0x10), (void *)&onUserSlot1);
}
