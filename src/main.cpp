#include <dlfcn.h>
#include <jni.h>

#include "hook.hpp"
#include "offset.hpp"
#include "trampoline.hpp"

uintptr_t g_base = 0;

static bool safeModuleBase()
{
    (void)dlopen(TARGET, RTLD_NOW | RTLD_GLOBAL);
    g_base = getModuleBase(TARGET);
    return g_base != 0;
}

struct StaticPatch
{
    uintptr_t offset;
    uint32_t word;
};

static constexpr StaticPatch kStaticPatches[] = {
    {0x016BD394, 0x52800020},            // mov w0, #1（预设槽位读取绕过登录）
};

static void applyStaticPatches()
{
    for (const auto &p : kStaticPatches)
        patchWord(g_base + p.offset, p.word);
}

extern "C" __attribute__((visibility("default"))) jint JNICALL JNI_OnLoad(JavaVM *vm, void *reserved)
{
    (void)vm;
    (void)reserved;

    if (!safeModuleBase())
        return JNI_VERSION_1_6;

    applyStaticPatches();
    installSkillHook();
    installAudioHook();
    installVideoHook();
    installSettingsHook();
    installPotentialHook();
    installAutoplayHook();
    installKonzetsuHook();
    installFakeOnlineHook();

#if enableSecurityHook
    installSecurityHook();
#endif

    return JNI_VERSION_1_6;
}
