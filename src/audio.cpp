#include <cstring>

#include "game.hpp"
#include "hook.hpp"
#include "offset.hpp"
#include "trampoline.hpp"

namespace
{
    constexpr uintptr_t kSongPreviewStartOffset = 0x164;
    constexpr uintptr_t kSongPreviewEndOffset = 0x168;

    Trampoline g_previewTramp;

    using PFN_PlaySongPreview = void (*)(void *self, void *song, int ratingClass);

    const PreviewOverride *findPreviewOverride(const char *songId, int ratingClass)
    {
        if (!songId)
            return nullptr;

        for (const auto &entry : kPreviewOverrides)
        {
            if (entry.ratingClass == ratingClass && strcmp(entry.songId, songId) == 0)
                return &entry;
        }
        return nullptr;
    }

    void hookPlaySongPreview(void *self, void *song, int ratingClass)
    {
        auto orig = reinterpret_cast<PFN_PlaySongPreview>(g_previewTramp.cave);
        if (!song)
        {
            orig(self, song, ratingClass);
            return;
        }

        const char *songId = gameStrText(reinterpret_cast<const GameStr *>(song));
        const PreviewOverride *ovr = findPreviewOverride(songId, ratingClass);
        if (!ovr)
        {
            orig(self, song, ratingClass);
            return;
        }

        auto *pStart = reinterpret_cast<int32_t *>(reinterpret_cast<uintptr_t>(song) + kSongPreviewStartOffset);
        auto *pEnd = reinterpret_cast<int32_t *>(reinterpret_cast<uintptr_t>(song) + kSongPreviewEndOffset);
        const int32_t savedStart = *pStart;
        const int32_t savedEnd = *pEnd;

        *pStart = ovr->audioPreview;
        *pEnd = ovr->audioPreviewEnd;
        orig(self, song, ratingClass);
        *pStart = savedStart;
        *pEnd = savedEnd;
    }
} // namespace

void installAudioHook()
{
    g_previewTramp = installTrampoline(
        g_base + OFF_PlaySongPreview,
        reinterpret_cast<void *>(&hookPlaySongPreview));
}
