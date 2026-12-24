#include <dlfcn.h>
#include <jni.h>

#include "hook.hpp"
#include "offset.hpp"
#include "rtti.hpp"
#include "trampoline.hpp"

uintptr_t g_base = 0;

static bool safeModuleBase()
{
    (void)dlopen(TARGET, RTLD_NOW | RTLD_GLOBAL);
    g_base = getModuleBase(TARGET);
    return g_base != 0;
}

#if enableFakeOnlineHook
struct StaticPatch
{
    uintptr_t offset;
    uint32_t word;
};

static constexpr StaticPatch kStaticPatches[] = {
    {OFF_CharacterSelect_presetCheck + 4, 0x52800020},
};

static void applyStaticPatches()
{
    for (const auto &p : kStaticPatches)
        patchWord(g_base + p.offset, p.word);
}
#endif

extern "C" __attribute__((visibility("default"))) jint JNICALL JNI_OnLoad(JavaVM *vm, void *reserved)
{
    (void)vm;
    (void)reserved;

    if (!safeModuleBase())
        return JNI_VERSION_1_6;

    rtti::init();

#if enableFakeOnlineHook
    applyStaticPatches();
#endif

    installSkillHook();
    installAudioHook();
    installVideoHook();
    installSettingsHook();
    installAutoplayHook();
    installNextstageHook();
#if enableFakeOnlineHook
    installPotentialHook();
    installFakeOnlineHook();
#endif

#if enableSecurityHook
    installSecurityHook();
#endif

    return JNI_VERSION_1_6;
}
