// 本局不保存：Auto 开启时，把结算写入点改成 not-saved。
// 补丁是单条立即数指令，按开关在原指令与替换指令间切换。

#include <cstdint>

#include "hook.hpp"
#include "offset.hpp"
#include "online/shared.hpp"
#include "shared.hpp"
#include "trampoline.hpp"

#if enableSecurityHook

static uint32_t g_originalInstruction = 0;
static bool g_patchApplied = false;
static Trampoline g_saveScore;

// MOV W9, #1
static constexpr uint32_t kForceNotSavedInstruction = 0x52800029;

static bool shouldForceNotSaved()
{
    if (fakeOnlineIsInCourseMode())
        return false;
    if (settingsIsAutoPlay())
        return true;
    return false;
}

static int onSaveScore(void *db, void *gameResult, char a3)
{
    if (securityIsNotSaved())
        return 1;
    return reinterpret_cast<int (*)(void *, void *, char)>(g_saveScore.cave)(db, gameResult, a3);
}

void securityApply(int on)
{
    (void)on;
    const bool enable = shouldForceNotSaved();
    if (enable == g_patchApplied)
        return;

    patchWord(g_base + OFF_SEC_NOTSAVED_SET,
              enable ? kForceNotSavedInstruction : g_originalInstruction);
    g_patchApplied = enable;
}

int securityIsNotSaved(void)
{
    return g_patchApplied ? 1 : 0;
}

void installSecurityHook()
{
    g_originalInstruction = readWord(g_base + OFF_SEC_NOTSAVED_SET);
    g_saveScore = installTrampoline(
        g_base + OFF_ScoreDB_saveScore,
        reinterpret_cast<void *>(&onSaveScore));
    securityApply(shouldForceNotSaved());
}

#else

void installSecurityHook()
{
}

void securityApply(int on)
{
    (void)on;
}

int securityIsNotSaved(void)
{
    return 0;
}

#endif
