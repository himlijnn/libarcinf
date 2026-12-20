#pragma once

#include <cstdint>
#include <jni.h>

extern uintptr_t g_base;

void installSkillHook();
void installVideoHook();
void installSettingsHook();
void installAutoplayHook();
void installSecurityHook();
void installPotentialHook();
void installAudioHook();
void installFakeOnlineHook();
void installNextstageHook();
