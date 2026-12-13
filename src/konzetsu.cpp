#include <cstdint>

#include "hook.hpp"
#include "offset.hpp"
#include "trampoline.hpp"

namespace
{
    // 晦涩之道（音符渐隐区间）：0x1633B50 原为 `bl #0x149c80c`
    constexpr uint32_t kMovW0_1 = 0x52800020;

    // 扭曲之道（aff 解析流速变动）：0x1765A1C 原为 `bl #0x149c80c`
    constexpr uint32_t kMovW0_2 = 0x52800040;

    // 无际之道（aff 解析对称/变换）：0x1766698 原为 `mov w26, w0`
    constexpr uint32_t kMovW26_3 = 0x5280007A;

    uint32_t g_origObscure = 0;
    uint32_t g_origWarp = 0;
    uint32_t g_origBound = 0;
    int g_state[3] = {-1, -1, -1};
    bool g_inited = false;
} // namespace

void konzetsuApply(int index, int on)
{
    if (!g_inited || index < 1 || index > 3)
        return;

    const int val = on ? 1 : 0;
    if (g_state[index - 1] == val)
        return;
    g_state[index - 1] = val;

    if (index == 1)
    {
        const uintptr_t site = g_base + OFF_Konzetsu_ObscurePath;
        patchWord(site, val ? kMovW0_1 : g_origObscure);
    }
    else if (index == 2)
    {
        const uintptr_t site = g_base + OFF_LogicChart_setupNotesFromParsed_Warp;
        patchWord(site, val ? kMovW0_2 : g_origWarp);
    }
    else if (index == 3)
    {
        const uintptr_t site = g_base + OFF_LogicChart_setupNotesFromParsed_Bound;
        patchWord(site, val ? kMovW26_3 : g_origBound);
    }
}

void installKonzetsuHook()
{
    if (g_inited)
        return;

    g_origObscure = readWord(g_base + OFF_Konzetsu_ObscurePath);
    g_origWarp = readWord(g_base + OFF_LogicChart_setupNotesFromParsed_Warp);
    g_origBound = readWord(g_base + OFF_LogicChart_setupNotesFromParsed_Bound);
    g_inited = true;
}
