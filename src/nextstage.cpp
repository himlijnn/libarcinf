#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <unistd.h>

#include "game.hpp"
#include "offset.hpp"
#include "trampoline.hpp"

namespace
{

    constexpr int kNextStageId = 20;
    constexpr int kLegacyPlaceholderId = 3;
    constexpr int kBgmNextStageFull = 0x70;
    constexpr int kBgmNextStageLoop = 0x71;
    constexpr float kNextStageFullDurSec = 73.8f;
    constexpr float kNextStageLoopDurSec = 71.05f;
    constexpr int kNextStageSkipBgmMs = 0x5208;

    constexpr int kTagBg = 0x539;
    constexpr int kTagAnsBalloon = 0x612B1;
    constexpr int kTagAnsDrop = 0x612B2;
    constexpr int kTagAnsBg = 0x612B3;
    constexpr int kTagAnsOverlay = 0x612B4;
    constexpr int kTagAnsDropMask = 0x612B5;
    constexpr int kTagCgGlow = 0x612B9;

    constexpr uint32_t kCmpX28_0x2C = 0xF100B39Fu;
    constexpr uint32_t kCmpX28_0x30 = 0xF100C39Fu;

    static constexpr int32_t kTitleIds[12] = {0, 11, 9, kNextStageId, 1, 2, 3, 4, 5, 6, 7, 8};

    struct Vec2
    {
        float x;
        float y;
    };

    struct Size
    {
        float width;
        float height;
    };

    struct Color4B
    {
        uint8_t r;
        uint8_t g;
        uint8_t b;
        uint8_t a;
    };

    struct BlendFunc
    {
        uint32_t src;
        uint32_t dst;
    };

    struct TitleListInitRet
    {
        void *buf;
        uintptr_t resume;
    };

    static Trampoline g_createUiNodeTramp;
    static Trampoline g_createTimelineTramp;
    static Trampoline g_startScreenInitTramp;
    static Trampoline g_onLoadingEndTramp;
    static Trampoline g_onLoadingEndDelayedTramp;
    static Trampoline g_startScrollDownTramp;
    static Trampoline g_startBgmTramp;
    static Trampoline g_onIntroFinishTramp;
    static Trampoline g_onTouchBeganTramp;
    static Trampoline g_getBgYOffsetTramp;
    static Trampoline g_getBgmPathTramp;
    static Trampoline g_isUnlockedTramp;
    static Trampoline g_getTitleNameTramp;
    static Trampoline g_getTitleThumbTramp;
    static Trampoline g_previewSetTitleTramp;

    static bool g_inNextStageInit = false;
    static bool g_hasCharInitTransform = false;
    static float g_charInitX = 0.0f;
    static float g_charInitY = 0.0f;
    static float g_charInitScale = 1.0f;
    static void *g_lastFinishedStartScreen = nullptr;

    static bool isSafeTrampolinePrologue(uintptr_t addr)
    {
        for (size_t i = 0; i < 4; ++i)
        {
            const uint32_t insn = readWord(addr + i * 4);
            if ((insn & 0x1F000000u) == 0x10000000u) // ADR / ADRP
                return false;
            if ((insn & 0x7C000000u) == 0x14000000u) // B / BL
                return false;
            if ((insn & 0xFF000010u) == 0x54000000u) // B.cond
                return false;
            if ((insn & 0x7E000000u) == 0x34000000u) // CBZ / CBNZ
                return false;
            if ((insn & 0x7E000000u) == 0x36000000u) // TBZ / TBNZ
                return false;
            if ((insn & 0x3B000000u) == 0x18000000u) // LDR (literal)
                return false;
        }
        return true;
    }

    static float getOrigBgmDuration(int id)
    {
        const uint32_t idx = static_cast<uint32_t>(id - 2);
        if (idx > 0x3Du)
            return 0.0f;
        return reinterpret_cast<const float *>(g_base + OFF_NS_BgmDurationTable)[idx];
    }

    static float nsGetBgmDurationHook(int id)
    {
        if (id == kBgmNextStageFull)
            return kNextStageFullDurSec;
        if (id == kBgmNextStageLoop)
            return kNextStageLoopDurSec;
        return getOrigBgmDuration(id);
    }

    __attribute__((naked)) static void callGetVisibleSizeWithDirector(
        Size *out __attribute__((unused)),
        void *director __attribute__((unused)),
        uintptr_t fn __attribute__((unused)))
    {
        asm volatile(
            "mov x8, x0\n"
            "mov x0, x1\n"
            "br  x2\n");
    }

    __attribute__((naked)) static void callSret1(
        GameStr *out __attribute__((unused)),
        int a0 __attribute__((unused)),
        uintptr_t fn __attribute__((unused)))
    {
        asm volatile(
            "mov x8, x0\n"
            "mov w0, w1\n"
            "br  x2\n");
    }

    __attribute__((naked)) static void callSret2(
        GameStr *out __attribute__((unused)),
        void *a0 __attribute__((unused)),
        int a1 __attribute__((unused)),
        uintptr_t fn __attribute__((unused)))
    {
        asm volatile(
            "mov x8, x0\n"
            "mov x0, x1\n"
            "mov w1, w2\n"
            "br  x3\n");
    }

    static void *gameOpNew(size_t sz)
    {
        return reinterpret_cast<void *(*)(size_t)>(g_base + OFF_OperatorNew)(sz);
    }

    static void gameOpDelete(void *p)
    {
        if (p)
            reinterpret_cast<void (*)(void *)>(g_base + OFF_OperatorDelete)(p);
    }

    static Size getVisibleSize()
    {
        void *director = reinterpret_cast<void *(*)()>(g_base + OFF_Director_getInstance)();
        Size s = {0.0f, 0.0f};
        if (director)
            callGetVisibleSizeWithDirector(&s, director, g_base + OFF_GetVisibleSize);
        return s;
    }

    static void *getGameManager()
    {
        auto *got = *reinterpret_cast<void ***>(g_base + OFF_GameManager_ptr);
        return got ? *got : nullptr;
    }

    static int32_t *getSavedThemeSlot()
    {
        void *gm = getGameManager();
        if (!gm)
            return nullptr;
        void *mgr = *reinterpret_cast<void **>(static_cast<char *>(gm) + 0xD0);
        if (!mgr)
            return nullptr;
        return reinterpret_cast<int32_t *>(static_cast<char *>(mgr) + 4);
    }

    static void *getAudioManager()
    {
        void *gm = getGameManager();
        if (!gm)
            return nullptr;
        return *reinterpret_cast<void **>(static_cast<char *>(gm) + 0x10);
    }

    static void *createSprite(const char *path)
    {
        ScopedGameStr s(path);
        return reinterpret_cast<void *(*)(const GameStr *)>(g_base + OFF_NS_SpriteCreate)(s.get());
    }

    static void *createSpriteWithTexture(void *tex)
    {
        return reinterpret_cast<void *(*)(void *)>(g_base + OFF_NS_SpriteCreateWithTexture)(tex);
    }

    static void *createLayerColor(const Color4B &color)
    {
        return reinterpret_cast<void *(*)(const Color4B *)>(g_base + OFF_NS_LayerColorCreate)(&color);
    }

    static void nodeStopAllActions(void *node)
    {
        if (node)
            reinterpret_cast<void (*)(void *)>(g_base + OFF_NS_NodeStopAllActions)(node);
    }

    static void *nodeGetChildByTag(void *parent, int tag)
    {
        if (!parent)
            return nullptr;
        return gameVcall<void *(*)(void *, int)>(parent, OFF_VT_GET_CHILD_BY_TAG, tag);
    }

    static Size nodeGetContentSize(void *node)
    {
        const Size *s = gameVcall<const Size *(*)(void *)>(node, OFF_VT_GET_CONTENT_SIZE);
        return s ? *s : Size{0.0f, 0.0f};
    }

    static void nodeSetPosition(void *node, float x, float y)
    {
        Vec2 p = {x, y};
        gameVcall<void (*)(void *, const Vec2 *)>(node, OFF_VT_SET_POSITION, &p);
    }

    static void nodeSetAnchorPoint(void *node, float x, float y)
    {
        Vec2 a = {x, y};
        gameVcall<void (*)(void *, const Vec2 *)>(node, OFF_VT_SET_ANCHOR_POINT, &a);
    }

    static void nodeSetScale(void *node, float s)
    {
        gameVcall<void (*)(void *, float)>(node, OFF_VT_SET_SCALE, s);
    }

    static float nodeGetScale(void *node)
    {
        return gameVcall<float (*)(void *)>(node, OFF_VT_GET_SCALE);
    }

    static float nodeGetScaleY(void *node)
    {
        return gameVcall<float (*)(void *)>(node, OFF_VT_GET_SCALE_Y);
    }

    static float nodeGetPositionX(void *node)
    {
        return gameVcall<float (*)(void *)>(node, OFF_VT_GET_POSITION_X);
    }

    static float nodeGetPositionY(void *node)
    {
        return gameVcall<float (*)(void *)>(node, OFF_VT_GET_POSITION_Y);
    }

    static void nodeSetPositionY(void *node, float y)
    {
        gameVcall<void (*)(void *, float)>(node, OFF_VT_SET_POSITION_Y, y);
    }

    static void nodeSetVisible(void *node, bool v)
    {
        gameVcall<void (*)(void *, int)>(node, OFF_VT_SET_VISIBLE, v ? 1 : 0);
    }

    static void nodeSetOpacity(void *node, uint8_t opacity)
    {
        gameVcall<void (*)(void *, uint8_t)>(node, OFF_VT_SET_OPACITY, opacity);
    }

    static void nodeSetTag(void *node, int tag)
    {
        gameVcall<void (*)(void *, int)>(node, OFF_VT_SET_TAG, tag);
    }

    static void nodeSetLocalZOrder(void *node, int z)
    {
        gameVcall<void (*)(void *, int)>(node, OFF_VT_SET_LOCAL_Z_ORDER, z);
    }

    static void nodeAddChild(void *parent, void *child)
    {
        if (parent && child)
            gameVcall<void (*)(void *, void *)>(parent, OFF_VT_ADD_CHILD, child);
    }

    static void nodeAddChildZ(void *parent, void *child, int z)
    {
        if (parent && child)
            gameVcall<void (*)(void *, void *, int)>(parent, OFF_VT_ADD_CHILD_Z, child, z);
    }

    static void nodeRemoveFromParent(void *node)
    {
        if (node)
            gameVcall<void (*)(void *)>(node, OFF_VT_REMOVE_FROM_PARENT);
    }

    static void nodeRunAction(void *node, void *action)
    {
        if (node && action)
            gameVcall<void (*)(void *, void *)>(node, OFF_VT_RUN_ACTION, action);
    }

    static int layoutOffset(int v)
    {
        return reinterpret_cast<int (*)(int)>(g_base + OFF_NS_LayoutOffset)(v);
    }

    static float scaleHelper(float a, float b)
    {
        return reinterpret_cast<float (*)(float, float)>(g_base + OFF_NS_ScaleHelper)(a, b);
    }

    static void *makeFadeIn(float sec)
    {
        return reinterpret_cast<void *(*)(float)>(g_base + OFF_MakeFadeIn)(sec);
    }

    static void *makeFadeOut(float sec)
    {
        return reinterpret_cast<void *(*)(float)>(g_base + OFF_MakeFadeOut)(sec);
    }

    static void *makeFadeTo(float sec, uint8_t opacity)
    {
        return reinterpret_cast<void *(*)(float, uint8_t)>(g_base + OFF_NS_FadeToCreate)(sec, opacity);
    }

    static void *makeDelayTime(float sec)
    {
        return reinterpret_cast<void *(*)(float)>(g_base + OFF_MakeDelayTime)(sec);
    }

    static void *makeRemoveSelf(bool cleanup)
    {
        return reinterpret_cast<void *(*)(int)>(g_base + OFF_MakeRemoveSelf)(cleanup ? 1 : 0);
    }

    static void *makeScaleTo1(float sec, float s)
    {
        return reinterpret_cast<void *(*)(float, float)>(g_base + OFF_NS_ScaleToCreate1)(sec, s);
    }

    static void *makeScaleTo2(float sec, float sx, float sy)
    {
        return reinterpret_cast<void *(*)(float, float, float)>(g_base + OFF_NS_ScaleToCreate2)(sec, sx, sy);
    }

    struct Vec3
    {
        float x;
        float y;
        float z;
    };

    static void *makeMoveTo(float sec, float x, float y)
    {
        Vec3 pos = {x, y, 0.0f};
        return reinterpret_cast<void *(*)(const Vec3 *, float)>(g_base + OFF_NS_MoveToCreate)(&pos, sec);
    }

    static void *makeMoveBy(float sec, float dx, float dy)
    {
        Vec3 delta = {dx, dy, 0.0f};
        return reinterpret_cast<void *(*)(const Vec3 *, float)>(g_base + OFF_MakeMoveBy)(&delta, sec);
    }

    static void *makeRepeat(void *action, uint32_t times)
    {
        return reinterpret_cast<void *(*)(void *, uint32_t)>(g_base + OFF_NS_RepeatCreate)(action, times);
    }

    static void *wrapEase(uintptr_t off, void *action)
    {
        return reinterpret_cast<void *(*)(void *)>(g_base + off)(action);
    }

    struct NsCallImpl
    {
        void *const *vtable;
        void (*cb)(void *);
        void *arg;
        uint64_t pad;
    };

    struct NsCallStdFn
    {
        NsCallImpl impl;
        void *bound;
        uint64_t tail;
    };
    static_assert(offsetof(NsCallStdFn, bound) == 0x20, "std::function::__f_ offset mismatch");

    static void nsCallNoop(void *) {}

    static void nsCallDestroyDealloc(void *self)
    {
        gameOpDelete(self);
    }

    static void nsCallCloneInto(const void *src, void *dst)
    {
        memcpy(dst, src, sizeof(NsCallImpl));
    }

    static void *nsCallCloneAlloc(const void *src)
    {
        void *dst = gameOpNew(sizeof(NsCallImpl));
        if (dst)
            memcpy(dst, src, sizeof(NsCallImpl));
        return dst;
    }

    static void nsCallInvoke(void *self)
    {
        auto *f = static_cast<NsCallImpl *>(self);
        if (f && f->cb)
            f->cb(f->arg);
    }

    static void initNsCallStdFn(NsCallStdFn &fn, void (*cb)(void *), void *arg)
    {
        static void *const kVt[12] = {
            reinterpret_cast<void *>(&nsCallNoop),
            reinterpret_cast<void *>(&nsCallNoop),
            reinterpret_cast<void *>(&nsCallCloneAlloc),
            reinterpret_cast<void *>(&nsCallCloneInto),
            reinterpret_cast<void *>(&nsCallNoop),
            reinterpret_cast<void *>(&nsCallDestroyDealloc),
            reinterpret_cast<void *>(&nsCallInvoke),
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
        };
        fn.impl.vtable = kVt;
        fn.impl.cb = cb;
        fn.impl.arg = arg;
        fn.bound = &fn.impl;
    }

    static void *makeCallFunc(void (*cb)(void *), void *arg)
    {
        NsCallStdFn fn{};
        initNsCallStdFn(fn, cb, arg);
        return reinterpret_cast<void *(*)(const void *)>(g_base + OFF_MakeCallFunc)(&fn);
    }

    static void timelineAddFrameEndCallFunc(
        void *tl, int frame, const char *key, void (*cb)(void *), void *arg)
    {
        if (!tl || !key || !cb)
            return;
        NsCallStdFn fn{};
        initNsCallStdFn(fn, cb, arg);
        ScopedGameStr sKey(key);
        gameVcall<void (*)(void *, int, const GameStr *, const void *)>(
            tl, OFF_VT_TIMELINE_ADD_FRAME_END_CB, frame, sKey.get(), &fn);
    }

    static void removeNodeIfPresent(void *node)
    {
        if (!node)
            return;
        nodeStopAllActions(node);
        nodeRemoveFromParent(node);
    }

    static void finishNextStageIntro(void *self);

    static void onNextStageFrame980(void *self)
    {
        if (!self)
            return;
        if (*reinterpret_cast<uint8_t *>(static_cast<char *>(self) + 0x350) == 0 &&
            *reinterpret_cast<int32_t *>(static_cast<char *>(self) + 0x348) == kNextStageId)
        {
            finishNextStageIntro(self);
        }
    }

    static void buildNextStageScene(void *self)
    {
        const Size vis = getVisibleSize();
        const float W = vis.width;
        const float H = vis.height;

        removeNodeIfPresent(nodeGetChildByTag(self, kTagBg));

        void **iconSlot = reinterpret_cast<void **>(static_cast<char *>(self) + 0x310);
        void **wreathSlot = reinterpret_cast<void **>(static_cast<char *>(self) + 0x318);
        void **cgSlot = reinterpret_cast<void **>(static_cast<char *>(self) + 0x340);

        removeNodeIfPresent(*iconSlot);
        *iconSlot = nullptr;
        removeNodeIfPresent(*wreathSlot);
        *wreathSlot = nullptr;
        removeNodeIfPresent(*cgSlot);
        *cgSlot = nullptr;

        void *csbRoot = *reinterpret_cast<void **>(static_cast<char *>(self) + 0x2F8);
        if (csbRoot)
            nodeSetLocalZOrder(csbRoot, 3);

        if (void *bg = createSprite("img/world/1080/9.jpg"))
        {
            const Size cs = nodeGetContentSize(bg);
            if (cs.width > 0.0f)
                nodeSetScale(bg, W / cs.width);
            nodeSetAnchorPoint(bg, 0.0f, 1.0f);
            nodeSetPosition(bg, 0.0f, cs.height * nodeGetScaleY(bg));
            nodeSetTag(bg, kTagBg);
            nodeAddChildZ(self, bg, 2);
        }

        if (void *cg = createSprite("startup/1080/cg_ans.jpg"))
        {
            const Size cs = nodeGetContentSize(cg);
            if (cs.width > 0.0f && cs.height > 0.0f)
            {
                const float sx = W / cs.width;
                const float sy = H / cs.height;
                nodeSetScale(cg, sx > sy ? sx : sy);
            }
            nodeSetAnchorPoint(cg, 0.5f, 1.0f);
            nodeSetPosition(cg, W * 0.5f, H);
            nodeSetVisible(cg, false);
            nodeAddChildZ(self, cg, 2);
            *cgSlot = cg;
        }

        if (void *overlay = createLayerColor(Color4B{0, 0, 0, 255}))
        {
            nodeSetOpacity(overlay, 255);
            nodeSetTag(overlay, kTagAnsOverlay);
            nodeAddChildZ(self, overlay, 2);
        }

        if (void *drop = createSprite("startup/1080/ans_drop.png"))
        {
            nodeSetAnchorPoint(drop, 0.5f, 0.0f);
            nodeSetPosition(drop, W * 0.5f, static_cast<float>(layoutOffset(0)));
            nodeSetOpacity(drop, 0);
            nodeSetTag(drop, kTagAnsDrop);
            nodeAddChildZ(self, drop, 2);
        }

        if (void *mask = createSprite("startup/1080/ans_drop_mask.png"))
        {
            nodeSetPosition(mask, W * 0.5f, H * 0.5f);
            nodeSetOpacity(mask, 255);
            nodeSetTag(mask, kTagAnsDropMask);
            nodeAddChildZ(self, mask, 2);
        }

        if (void *balloon = createSprite("startup/1080/ans_balloon.png"))
        {
            const Size cs = nodeGetContentSize(balloon);
            if (cs.width > 0.0f)
                nodeSetScale(balloon, W / cs.width);
            nodeSetAnchorPoint(balloon, 0.5f, 0.0f);
            nodeSetPosition(balloon, W * 0.5f, H);
            nodeSetOpacity(balloon, 255);
            nodeSetTag(balloon, kTagAnsBalloon);
            nodeAddChildZ(self, balloon, 1);
        }

        if (void *ansBg = createSprite("startup/1080/ans_bg.png"))
        {
            const Size cs = nodeGetContentSize(ansBg);
            if (cs.width > 0.0f)
                nodeSetScale(ansBg, W / cs.width);
            nodeSetAnchorPoint(ansBg, 0.5f, 0.0f);
            nodeSetPosition(ansBg, W * 0.5f, 0.0f);
            nodeSetOpacity(ansBg, 255);
            nodeSetTag(ansBg, kTagAnsBg);
            nodeAddChildZ(self, ansBg, 1);
        }

        // 4. 花环（this+0x318）与旋转图标（this+0x310）
        if (void *wreath = createSprite("startup/start_wreath_nextstage.png"))
        {
            *wreathSlot = wreath;
            nodeAddChildZ(self, wreath, 2);
            nodeSetPosition(wreath, W * 0.5f, H * 0.5f - 30.0f);
            nodeSetScale(wreath, 0.5f);
            nodeRunAction(wreath, makeFadeIn(0.5f));
        }

        if (void *icon = createSprite("startup/start_icon.png"))
        {
            *iconSlot = icon;
            nodeAddChildZ(self, icon, 2);
            nodeSetPosition(icon, W * 0.5f, H * 0.5f);
            nodeSetScale(icon, 0.5f);

            void *fade = makeFadeIn(0.5f);
            void *s1 = wrapEase(OFF_NS_EaseIconIn, makeScaleTo2(0.5f, 0.01f, 0.5f));
            void *s2 = wrapEase(OFF_NS_EaseIconOut, makeScaleTo2(0.5f, 0.5f, 0.5f));
            void *seq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(s1, s2, nullptr);
            void *rep = makeRepeat(seq, 0x7FFFFFFFu);
            void *spawn = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SpawnCreate)(fade, rep, nullptr);
            nodeRunAction(icon, spawn);
        }

        if (void *charNode = childByName(csbRoot, "characterContainer"))
        {
            if (g_hasCharInitTransform)
            {
                nodeSetPosition(charNode, g_charInitX, g_charInitY);
                nodeSetScale(charNode, g_charInitScale);
            }
            const float s = scaleHelper(1.0f, 1.2f);
            if (s > 1.0f)
            {
                const float curY = nodeGetPositionY(charNode);
                nodeSetPosition(charNode, (s - 1.0f) * -550.0f, curY + (s - 1.0f) * -250.0f);
                nodeSetScale(charNode, scaleHelper(s, s));
            }
        }

        if (void *tl = *reinterpret_cast<void **>(static_cast<char *>(self) + 0x300))
        {
            timelineAddFrameEndCallFunc(tl, 980, "ns_intro_980", &onNextStageFrame980, self);
        }
    }

    static void onAnsDropPeak(void *self)
    {
        if (!self)
            return;
        if (void *drop = nodeGetChildByTag(self, kTagAnsDrop))
            nodeSetLocalZOrder(drop, 4);
    }

    static void onAnsRevealBg(void *self)
    {
        if (!self)
            return;
        if (void *bg = nodeGetChildByTag(self, kTagBg))
            nodeSetLocalZOrder(bg, 0);
    }

    static void playNextStageBgmAndAns(void *self)
    {
        if (!self)
            return;

        if (*reinterpret_cast<uint8_t *>(static_cast<char *>(self) + 0x34E) != 0)
            return;

        if (void *audioMgr = getAudioManager())
        {
            reinterpret_cast<void (*)(void *, int, int)>(g_base + OFF_NS_AudioPlayBGM)(
                audioMgr, kBgmNextStageFull, kBgmNextStageLoop);
        }

        *reinterpret_cast<uint8_t *>(static_cast<char *>(self) + 0x34E) = 1;

        if (*reinterpret_cast<uint8_t *>(static_cast<char *>(self) + 0x350) != 0)
            return;

        const Size vis = getVisibleSize();
        const float H = vis.height;

        if (void *drop = nodeGetChildByTag(self, kTagAnsDrop))
        {
            void *seq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(
                makeFadeIn(1.0f),
                makeDelayTime(0.5f),
                makeCallFunc(&onAnsDropPeak, self),
                makeFadeOut(1.0f),
                nullptr);
            nodeRunAction(drop, seq);
        }

        if (void *overlay = nodeGetChildByTag(self, kTagAnsOverlay))
        {
            void *seq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(
                makeDelayTime(2.3f),
                makeCallFunc(&onAnsRevealBg, self),
                makeFadeOut(0.5f),
                makeRemoveSelf(true),
                nullptr);
            nodeRunAction(overlay, seq);
        }

        if (void *mask = nodeGetChildByTag(self, kTagAnsDropMask))
        {
            void *seq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(
                makeDelayTime(0.1f),
                wrapEase(OFF_NS_EaseCgOut, makeScaleTo1(1.0f, 300.0f)),
                makeDelayTime(1.2f),
                makeScaleTo1(0.0f, 1.0f),
                wrapEase(OFF_NS_EaseCgOut, makeScaleTo1(0.5f, 300.0f)),
                makeFadeOut(0.5f),
                makeRemoveSelf(true),
                nullptr);
            nodeRunAction(mask, seq);
        }

        float refX = vis.width * 0.5f;
        if (void *ansBg = nodeGetChildByTag(self, kTagAnsBg))
        {
            refX = nodeGetPositionX(ansBg);
            const Size cs = nodeGetContentSize(ansBg);
            const float targetY = H - cs.height * nodeGetScale(ansBg);
            void *move = wrapEase(OFF_NS_EaseBgScroll, makeMoveTo(17.5f, refX, targetY));
            void *seq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(
                makeDelayTime(3.05f), move, nullptr);
            nodeRunAction(ansBg, seq);
        }

        if (void *balloon = nodeGetChildByTag(self, kTagAnsBalloon))
        {
            const Size cs = nodeGetContentSize(balloon);
            const float targetY = H - cs.height * nodeGetScale(balloon);
            void *move = wrapEase(OFF_NS_EaseBgScroll, makeMoveTo(17.5f, refX, targetY));
            void *seq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(
                makeDelayTime(3.05f), move, nullptr);
            nodeRunAction(balloon, seq);
        }
    }

    static void finishNextStageIntro(void *self)
    {
        if (!self || g_lastFinishedStartScreen == self)
            return;
        g_lastFinishedStartScreen = self;

        void *cg = *reinterpret_cast<void **>(static_cast<char *>(self) + 0x340);
        if (cg)
        {
            nodeSetVisible(cg, true);

            if (!nodeGetChildByTag(cg, kTagCgGlow))
            {
                void *tex = gameVcall<void *(*)(void *)>(cg, OFF_VT_GET_TEXTURE);
                if (tex)
                {
                    if (void *glow = createSpriteWithTexture(tex))
                    {
                        nodeSetTag(glow, kTagCgGlow);
                        nodeSetOpacity(glow, 0);
                        const Size cs = nodeGetContentSize(glow);
                        nodeSetPosition(glow, cs.width * 0.5f, cs.height * 0.5f);
                        const BlendFunc additive = {0x0302u, 1u}; // GL_SRC_ALPHA, GL_ONE
                        gameVcall<void (*)(void *, const BlendFunc *)>(glow, OFF_VT_SET_BLEND_FUNC, &additive);
                        nodeAddChild(cg, glow);

                        void *fadeSeq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(
                            makeFadeTo(0.7f, 35), makeFadeTo(2.1f, 0), nullptr);
                        void *scaleSeq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(
                            wrapEase(OFF_NS_EaseCgOut, makeScaleTo1(0.7f, 1.02f)),
                            wrapEase(OFF_NS_EaseCgIn, makeScaleTo1(2.1f, 1.0f)),
                            nullptr);
                        void *spawn = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SpawnCreate)(
                            makeRepeat(fadeSeq, 0x7FFFFFFFu),
                            makeRepeat(scaleSeq, 0x7FFFFFFFu),
                            nullptr);
                        nodeRunAction(glow, spawn);
                    }
                }
            }
        }

        if (void *bg = nodeGetChildByTag(self, kTagBg))
        {
            nodeStopAllActions(bg);
            nodeSetVisible(bg, false);
        }

        static constexpr int kAnsTags[5] = {
            kTagAnsBalloon, kTagAnsDrop, kTagAnsBg, kTagAnsOverlay, kTagAnsDropMask};
        for (int tag : kAnsTags)
        {
            if (void *n = nodeGetChildByTag(self, tag))
            {
                nodeStopAllActions(n);
                nodeSetOpacity(n, 0);
                nodeRemoveFromParent(n);
            }
        }
    }

    static void *nsCreateUiNodeHook(const GameStr *path)
    {
        auto orig = reinterpret_cast<void *(*)(const GameStr *)>(g_createUiNodeTramp.cave);
        if (g_inNextStageInit && path)
        {
            const char *txt = gameStrText(path);
            if (txt && strcmp(txt, "startup/StartScreen_Legacy.csb") == 0)
            {
                ScopedGameStr nsPath("startup/StartScreen_NextStage.csb");
                void *node = orig(nsPath.get());
                if (node)
                {
                    if (void *charNode = childByName(node, "characterContainer"))
                    {
                        g_charInitX = nodeGetPositionX(charNode);
                        g_charInitY = nodeGetPositionY(charNode);
                        g_charInitScale = nodeGetScale(charNode);
                        g_hasCharInitTransform = true;
                    }
                }
                return node;
            }
        }
        return orig(path);
    }

    static void *nsCreateTimelineHook(const GameStr *path)
    {
        auto orig = reinterpret_cast<void *(*)(const GameStr *)>(g_createTimelineTramp.cave);
        if (g_inNextStageInit && path)
        {
            const char *txt = gameStrText(path);
            if (txt && strcmp(txt, "startup/StartScreen_Legacy.csb") == 0)
            {
                ScopedGameStr nsPath("startup/StartScreen_NextStage.csb");
                return orig(nsPath.get());
            }
        }
        return orig(path);
    }

    static bool nsStartScreenInitHook(void *self)
    {
        auto orig = reinterpret_cast<bool (*)(void *)>(g_startScreenInitTramp.cave);
        int32_t *themeSlot = getSavedThemeSlot();
        const bool isNextStage = (themeSlot && *themeSlot == kNextStageId);

        if (!isNextStage)
            return orig(self);

        *themeSlot = kLegacyPlaceholderId;
        g_inNextStageInit = true;
        g_hasCharInitTransform = false;
        g_lastFinishedStartScreen = nullptr;

        const bool ok = orig(self);

        g_inNextStageInit = false;
        *themeSlot = kNextStageId;

        if (ok && self)
        {
            *reinterpret_cast<int32_t *>(static_cast<char *>(self) + 0x348) = kNextStageId;
            buildNextStageScene(self);
        }
        return ok;
    }

    static int nsGetBgYOffsetHook(int id, void *sprite)
    {
        if (id == kNextStageId)
        {
            const Size vis = getVisibleSize();
            return static_cast<int>(vis.height);
        }
        return reinterpret_cast<int (*)(int, void *)>(g_getBgYOffsetTramp.cave)(id, sprite);
    }

    static void startNextStageIntroTimeline(void *self)
    {
        if (!self)
            return;
        if (*reinterpret_cast<uint8_t *>(static_cast<char *>(self) + 0x350) != 0)
            return;
        if (void *tl = *reinterpret_cast<void **>(static_cast<char *>(self) + 0x300))
        {
            ScopedGameStr intro("intro");
            gameVcall<void (*)(void *, const GameStr *, int)>(
                tl, OFF_VT_TIMELINE_PLAY, intro.get(), 0);
        }
    }

    static void runNextStageStartScrollDown(void *self)
    {
        if (!self)
            return;

        reinterpret_cast<void (*)()>(g_base + OFF_NS_StartScreen_hideLoading)();

        if (void *bg = nodeGetChildByTag(self, kTagBg))
        {
            const int destY = nsGetBgYOffsetHook(kNextStageId, bg);
            *reinterpret_cast<int32_t *>(g_base + OFF_NS_DestY) = destY;
            void *move = wrapEase(OFF_NS_EaseBgScroll,
                                  makeMoveTo(17.75f, 0.0f, static_cast<float>(destY)));
            void *seq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(
                makeDelayTime(3.5f), move, nullptr);
            nodeRunAction(bg, seq);
        }

        if (void *csb = *reinterpret_cast<void **>(static_cast<char *>(self) + 0x2F8))
        {
            if (void *lt = childByName(csb, "loadingText"))
                nodeRunAction(lt, makeFadeOut(0.4f));
        }

        if (void *tl = *reinterpret_cast<void **>(static_cast<char *>(self) + 0x300))
        {
            gameVcall<void (*)(void *)>(tl, OFF_VT_TIMELINE_CLEAR_LAST_FRAME);
            if (*reinterpret_cast<uint8_t *>(static_cast<char *>(self) + 0x350) == 0)
            {
                void *introSeq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(
                    makeDelayTime(6.25f),
                    makeCallFunc(&startNextStageIntroTimeline, self),
                    nullptr);
                nodeRunAction(self, introSeq);
            }
        }

        void *bgmSeq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(
            makeDelayTime(0.45f),
            makeCallFunc(&playNextStageBgmAndAns, self),
            nullptr);
        nodeRunAction(self, bgmSeq);
    }

    static uintptr_t nsOnLoadingEndHook(void *functor)
    {
        void *self = functor ? *reinterpret_cast<void **>(static_cast<char *>(functor) + 8) : nullptr;
        if (self &&
            *reinterpret_cast<int32_t *>(static_cast<char *>(self) + 0x348) == kNextStageId &&
            *reinterpret_cast<uint8_t *>(static_cast<char *>(self) + 0x354) != 0)
        {
            if (void *csb = *reinterpret_cast<void **>(static_cast<char *>(self) + 0x2F8))
            {
                static constexpr const char *kNames[3] = {"m1", "m2", "m3"};
                static constexpr const char *kTex[3] = {
                    "startup/m1_lephon.png",
                    "startup/m2_lephon.png",
                    "startup/m3_lephon.png"};
                for (int i = 0; i < 3; ++i)
                {
                    if (void *m = childByName(csb, kNames[i]))
                    {
                        ScopedGameStr p(kTex[i]);
                        gameVcall<void (*)(void *, const GameStr *)>(m, OFF_VT_SET_TEXTURE, p.get());
                    }
                }
            }
        }
        return reinterpret_cast<uintptr_t (*)(void *)>(g_onLoadingEndTramp.cave)(functor);
    }

    static uintptr_t nsOnLoadingEndDelayedHook(void *functor)
    {
        void *self = functor ? *reinterpret_cast<void **>(static_cast<char *>(functor) + 8) : nullptr;
        if (self && *reinterpret_cast<int32_t *>(static_cast<char *>(self) + 0x348) == kNextStageId)
        {
            void *ctx = reinterpret_cast<void *(*)(void *)>(g_base + OFF_NS_StartScreen_preScrollCheck1)(functor);
            if ((reinterpret_cast<uint64_t (*)(void *)>(g_base + OFF_NS_StartScreen_preScrollCheck2)(ctx) & 1u) != 0)
                reinterpret_cast<void (*)()>(g_base + OFF_NS_StartScreen_preScrollAction)();
            runNextStageStartScrollDown(self);
            return 0;
        }
        return reinterpret_cast<uintptr_t (*)(void *)>(g_onLoadingEndDelayedTramp.cave)(functor);
    }

    static void nsStartScrollDownHook(void *self)
    {
        if (self && *reinterpret_cast<int32_t *>(static_cast<char *>(self) + 0x348) == kNextStageId)
        {
            runNextStageStartScrollDown(self);
            return;
        }
        reinterpret_cast<void (*)(void *)>(g_startScrollDownTramp.cave)(self);
    }

    static void nsStartBgmHook(void *functor)
    {
        void *self = functor ? *reinterpret_cast<void **>(static_cast<char *>(functor) + 8) : nullptr;
        if (self && *reinterpret_cast<int32_t *>(static_cast<char *>(self) + 0x348) == kNextStageId)
        {
            playNextStageBgmAndAns(self);
            return;
        }
        reinterpret_cast<void (*)(void *)>(g_startBgmTramp.cave)(functor);
    }

    static void nsOnIntroFinishHook(void *self)
    {
        if (self && *reinterpret_cast<int32_t *>(static_cast<char *>(self) + 0x348) == kNextStageId)
        {
            finishNextStageIntro(self);
            return;
        }
        reinterpret_cast<void (*)(void *)>(g_onIntroFinishTramp.cave)(self);
    }

    static bool nsOnTouchBeganHook(void *functor, void *touch, void *event)
    {
        void *self = functor ? *reinterpret_cast<void **>(static_cast<char *>(functor) + 8) : nullptr;
        const bool isNextStage =
            self && *reinterpret_cast<int32_t *>(static_cast<char *>(self) + 0x348) == kNextStageId;
        const uint8_t prevSkipped =
            isNextStage ? *reinterpret_cast<uint8_t *>(static_cast<char *>(self) + 0x350) : 0;

        const bool ret = reinterpret_cast<bool (*)(void *, void *, void *)>(
            g_onTouchBeganTramp.cave)(functor, touch, event);

        if (isNextStage && prevSkipped == 0 &&
            *reinterpret_cast<uint8_t *>(static_cast<char *>(self) + 0x350) != 0)
        {
            finishNextStageIntro(self);
            if (void *audioMgr = getAudioManager())
            {
                const int curMs = reinterpret_cast<int (*)(void *)>(
                    g_base + OFF_NS_AudioGetTimeMs)(audioMgr);
                if (curMs < kNextStageSkipBgmMs)
                {
                    reinterpret_cast<void (*)(void *, int)>(
                        g_base + OFF_NS_AudioSeekMs)(audioMgr, kNextStageSkipBgmMs);
                }
            }
        }
        return ret;
    }

    static bool nsIsTitleScreenUnlockedHook(void *cm, int id)
    {
        if (id == kNextStageId)
            return true;
        return reinterpret_cast<bool (*)(void *, int)>(g_isUnlockedTramp.cave)(cm, id);
    }

    static void runNextStagePreviewLoop(void *csb)
    {
        if (!csb)
            return;

        if (void *mainGlass = childByName(csb, "mainGlass"))
        {
            void *seq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(
                wrapEase(OFF_NS_EaseCgOut, makeScaleTo1(1.26f, 1.02f)),
                wrapEase(OFF_NS_EaseCgIn, makeScaleTo1(1.26f, 1.0f)),
                nullptr);
            nodeRunAction(mainGlass, makeRepeat(seq, 0x7FFFFFFFu));
        }

        if (void *mainGlass2 = childByName(csb, "mainGlass2"))
        {
            void *seq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(
                wrapEase(OFF_NS_EaseCgOut, makeScaleTo1(1.26f, 1.08f)),
                wrapEase(OFF_NS_EaseCgIn, makeScaleTo1(1.26f, 1.0f)),
                nullptr);
            void *spawn = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SpawnCreate)(
                makeFadeTo(0.4f, 150),
                makeRepeat(seq, 0x7FFFFFFFu),
                nullptr);
            nodeRunAction(mainGlass2, spawn);
        }

        if (void *mainWhite2 = childByName(csb, "mainWhite2"))
        {
            const BlendFunc additive = {0x0302u, 1u}; // GL_SRC_ALPHA, GL_ONE
            gameVcall<void (*)(void *, const BlendFunc *)>(mainWhite2, OFF_VT_SET_BLEND_FUNC, &additive);
            void *seq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(
                makeFadeTo(2.52f, 40),
                makeFadeTo(2.52f, 0),
                nullptr);
            nodeRunAction(mainWhite2, makeRepeat(seq, 0x7FFFFFFFu));
        }

        if (void *mainTitle2 = childByName(csb, "mainTitle2"))
        {
            nodeSetVisible(mainTitle2, true);
            void *p1 = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SpawnCreate)(
                makeFadeTo(1.26f, 220),
                makeScaleTo1(1.26f, 1.04f),
                nullptr);
            void *p2 = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SpawnCreate)(
                makeFadeTo(1.26f, 0),
                makeScaleTo1(2.52f, 1.0f),
                nullptr);
            void *seq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(p1, p2, nullptr);
            nodeRunAction(mainTitle2, makeRepeat(seq, 0x7FFFFFFFu));
        }

        if (void *titleGlow = childByName(csb, "titleGlow"))
        {
            void *seq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(
                makeFadeTo(1.26f, 220),
                makeFadeTo(1.26f, 50),
                nullptr);
            nodeRunAction(titleGlow, makeRepeat(seq, 0x7FFFFFFFu));
        }

        if (void *charNode = childByName(csb, "characterContainer"))
        {
            static constexpr const char *kChars[2] = {"mainCharT", "mainCharH"};
            for (const char *name : kChars)
            {
                if (void *ch = childByName(charNode, name))
                {
                    void *down = wrapEase(OFF_NS_EaseBgScroll, makeMoveBy(3.0f, 0.0f, -15.0f));
                    void *up = wrapEase(OFF_NS_EaseBgScroll, makeMoveBy(3.0f, 0.0f, 15.0f));
                    void *seq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(down, up, nullptr);
                    nodeRunAction(ch, makeRepeat(seq, 0x7FFFFFFFu));
                }
            }
        }
    }

    static void nsCustomizePreviewSetTitleHook(void *self, int id, int flag)
    {
        if (id != kNextStageId)
        {
            reinterpret_cast<void (*)(void *, int, int)>(g_previewSetTitleTramp.cave)(self, id, flag);
            return;
        }
        if (!self)
            return;

        const Size vis = getVisibleSize();
        const float W = vis.width;
        const float H = vis.height;

        if (void *bg = *reinterpret_cast<void **>(static_cast<char *>(self) + 0x2F0))
        {
            gameVcall<void (*)(void *)>(bg, OFF_VT_REMOVE_ALL_CHILDREN);
            ScopedGameStr cgPath("startup/1080/cg_ans.jpg");
            gameVcall<void (*)(void *, const GameStr *)>(bg, OFF_VT_SET_TEXTURE, cgPath.get());

            const Size cs = nodeGetContentSize(bg);
            if (cs.width > 0.0f && cs.height > 0.0f)
            {
                const float sx = W / cs.width;
                const float sy = H / cs.height;
                nodeSetScale(bg, sx > sy ? sx : sy);
            }
            nodeSetAnchorPoint(bg, 0.5f, 1.0f);
            nodeSetPosition(bg, W * 0.5f, H);
        }

        void **csbSlot = reinterpret_cast<void **>(static_cast<char *>(self) + 0x2F8);
        void **tlSlot = reinterpret_cast<void **>(static_cast<char *>(self) + 0x300);
        if (*csbSlot)
        {
            nodeRemoveFromParent(*csbSlot);
            *csbSlot = nullptr;
            *tlSlot = nullptr;
        }

        ScopedGameStr csbPath("startup/StartScreen_NextStage.csb");
        void *csb = reinterpret_cast<void *(*)(const GameStr *)>(g_createUiNodeTramp.cave)(csbPath.get());
        void *tl = reinterpret_cast<void *(*)(const GameStr *)>(g_createTimelineTramp.cave)(csbPath.get());
        if (!csb)
            return;

        *csbSlot = csb;
        *tlSlot = tl;
        nodeSetAnchorPoint(csb, 0.5f, 0.5f);
        nodeSetPosition(csb, W * 0.5f, H * 0.5f);

        if (void *charNode = childByName(csb, "characterContainer"))
        {
            const float s = scaleHelper(1.0f, 1.2f);
            if (s > 1.0f)
            {
                const float curY = nodeGetPositionY(charNode);
                nodeSetPosition(charNode, (s - 1.0f) * -550.0f, curY + (s - 1.0f) * -250.0f);
                nodeSetScale(charNode, scaleHelper(s, s));
            }
            float t = 0.0f;
            if (H > 720.0f)
                t = (H >= 960.0f) ? 1.0f : (H - 720.0f) / 240.0f;
            const float yOff = 65.0f + (50.0f - 65.0f) * t;
            nodeSetPositionY(charNode, nodeGetPositionY(charNode) - yOff);
        }

        if (tl)
        {
            nodeRunAction(csb, tl);
            if ((flag & 1) != 0)
            {
                gameVcall<void (*)(void *, int, int)>(
                    tl, OFF_VT_TIMELINE_GOTO_FRAME_AND_PAUSE, 0x3FC, 0);
            }
            else
            {
                ScopedGameStr anim("introSkip");
                gameVcall<void (*)(void *, const GameStr *, int)>(
                    tl, OFF_VT_TIMELINE_PLAY, anim.get(), 0);
            }
        }

        static constexpr const char *kShowNodes[3] = {"mainGlass", "mainGlass2", "mainWhite2"};
        for (const char *name : kShowNodes)
        {
            if (void *n = childByName(csb, name))
                nodeSetVisible(n, true);
        }

        void *loopSeq = reinterpret_cast<void *(*)(void *, ...)>(g_base + OFF_SequenceCreate)(
            makeDelayTime(0.2f),
            makeCallFunc(&runNextStagePreviewLoop, csb),
            nullptr);
        nodeRunAction(csb, loopSeq);

        static constexpr const char *kHideNodes[3] = {
            "copyright_text", "copyright_symbol", "lowiro_logo"};
        for (const char *name : kHideNodes)
        {
            if (void *n = childByName(csb, name))
            {
                nodeSetOpacity(n, 0);
                nodeSetVisible(n, false);
            }
        }

        void *container = *reinterpret_cast<void **>(static_cast<char *>(self) + 0x2E8);
        nodeAddChild(container ? container : self, csb);
    }

    static bool resolveNextStageBgmPath(bool isFull, char *outBuf, size_t outBufSize)
    {
        if (!outBuf || outBufSize == 0)
            return false;

        const char *fileName = isFull ? "title_nextstage_full.ogg" : "title_nextstage_loop.ogg";
        GameStr ref{};
        callSret1(&ref, 0x23, g_getBgmPathTramp.cave);
        const char *refTxt = gameStrText(&ref);

        char resolvedBuf[512];
        char assetBuf[512];
        const char *resolved = nullptr;

        if (refTxt && refTxt[0] != '\0')
        {
            const char *slash = std::strrchr(refTxt, '/');
            if (slash)
            {
                size_t dirLen = static_cast<size_t>(slash - refTxt + 1);
                size_t nameLen = std::strlen(fileName);
                if (dirLen + nameLen < sizeof(resolvedBuf))
                {
                    std::memcpy(resolvedBuf, refTxt, dirLen);
                    std::memcpy(resolvedBuf + dirLen, fileName, nameLen + 1);
                    resolved = resolvedBuf;
                }
            }
        }

        const char *finalPath = nullptr;
        if (resolved && resolved[0] == '/' && access(resolved, F_OK) == 0)
        {
            finalPath = resolved;
        }
        else
        {
            std::snprintf(assetBuf, sizeof(assetBuf), "%saudio/bgm/%s", ASSETS_DIR, fileName);
            if (access(assetBuf, F_OK) == 0)
            {
                finalPath = assetBuf;
            }
            else if (resolved && resolved[0] != '/')
            {
                finalPath = resolved;
            }
            else if (refTxt && refTxt[0] != '\0')
            {
                finalPath = refTxt;
            }
            else
            {
                finalPath = assetBuf;
            }
        }

        const int n = std::snprintf(outBuf, outBufSize, "%s", finalPath);
        gameStrFree(&ref);
        return n > 0 && static_cast<size_t>(n) < outBufSize;
    }

}

extern "C" __attribute__((visibility("hidden"), used)) TitleListInitRet nsAllocTitleIds()
{
    auto *buf = static_cast<int32_t *>(gameOpNew(sizeof(kTitleIds)));
    if (buf)
        memcpy(buf, kTitleIds, sizeof(kTitleIds));
    return {buf, g_base + OFF_NS_TitleListResume};
}

extern "C" __attribute__((visibility("hidden"), used)) void nsGetTitleNameImpl(
    void *cm, int id, GameStr *out)
{
    if (id == kNextStageId)
    {
        gameStrInit(out, "Next Stage");
        return;
    }
    callSret2(out, cm, id, g_getTitleNameTramp.cave);
}

extern "C" __attribute__((visibility("hidden"), used)) void nsGetTitleThumbImpl(
    void *cm, int id, GameStr *out)
{
    if (id == kNextStageId)
    {
        gameStrInit(out, "img/1080/customize/theme-ANS.png");
        return;
    }
    callSret2(out, cm, id, g_getTitleThumbTramp.cave);
}

extern "C" __attribute__((visibility("hidden"), used)) void nsGetBgmPathImpl(
    int id, GameStr *out)
{
    if (id == kBgmNextStageFull || id == kBgmNextStageLoop)
    {
        char finalPath[512];
        if (resolveNextStageBgmPath(id == kBgmNextStageFull, finalPath, sizeof(finalPath)))
        {
            gameStrInit(out, finalPath);
            return;
        }
    }
    callSret1(out, id, g_getBgmPathTramp.cave);
}

__attribute__((naked)) static void nsTitleListSetupStub()
{
    asm volatile(
        "bl  nsAllocTitleIds\n"
        "mov x21, x0\n"
        "mov x16, x1\n"
        "mov w23, wzr\n"
        "mov w28, #4\n"
        "sub x11, x29, #0x70\n"
        "sub x9,  x29, #0xc8\n"
        "add x10, sp,  #0xf0\n"
        "orr x27, x11, #1\n"
        "orr x8,  x9,  #1\n"
        "add x22, x10, #0x20\n"
        "str x8,  [sp, #0x28]\n"
        "br  x16\n");
}

__attribute__((naked)) static void nsGetTitleNameHook()
{
    asm volatile(
        "mov x2, x8\n"
        "b   nsGetTitleNameImpl\n");
}

__attribute__((naked)) static void nsGetTitleThumbHook()
{
    asm volatile(
        "mov x2, x8\n"
        "b   nsGetTitleThumbImpl\n");
}

__attribute__((naked)) static void nsGetBgmPathHook()
{
    asm volatile(
        "mov x1, x8\n"
        "b   nsGetBgmPathImpl\n");
}

void installNextstageHook()
{
    if (!g_base)
        return;

    if (readWord(g_base + OFF_NS_TitleListLoopCmp) == kCmpX28_0x2C)
    {
        patchTrampEntry(g_base + OFF_NS_TitleListSetup,
                        reinterpret_cast<void *>(&nsTitleListSetupStub));
        patchWord(g_base + OFF_NS_TitleListLoopCmp, kCmpX28_0x30);
    }

    g_isUnlockedTramp = installTrampoline(
        g_base + OFF_NS_IsTitleScreenUnlocked,
        reinterpret_cast<void *>(&nsIsTitleScreenUnlockedHook));
    g_getTitleNameTramp = installTrampoline(
        g_base + OFF_NS_GetTitleScreenName,
        reinterpret_cast<void *>(&nsGetTitleNameHook));
    g_getTitleThumbTramp = installTrampoline(
        g_base + OFF_NS_GetTitleScreenThumbPath,
        reinterpret_cast<void *>(&nsGetTitleThumbHook));
    g_previewSetTitleTramp = installTrampoline(
        g_base + OFF_NS_CustomizePreview_setTitleScreen,
        reinterpret_cast<void *>(&nsCustomizePreviewSetTitleHook));

    g_createUiNodeTramp = installTrampoline(
        g_base + OFF_CREATE_UI_NODE,
        reinterpret_cast<void *>(&nsCreateUiNodeHook));
    g_createTimelineTramp = installTrampoline(
        g_base + OFF_NS_CreateTimeline,
        reinterpret_cast<void *>(&nsCreateTimelineHook));
    g_startScreenInitTramp = installTrampoline(
        g_base + OFF_NS_StartScreen_init,
        reinterpret_cast<void *>(&nsStartScreenInitHook));
    g_getBgYOffsetTramp = installTrampoline(
        g_base + OFF_NS_GetBgYOffset,
        reinterpret_cast<void *>(&nsGetBgYOffsetHook));
    g_onLoadingEndTramp = installTrampoline(
        g_base + OFF_NS_StartScreen_onLoadingEnd,
        reinterpret_cast<void *>(&nsOnLoadingEndHook));
    g_onLoadingEndDelayedTramp = installTrampoline(
        g_base + OFF_NS_StartScreen_onLoadingEndDelayed,
        reinterpret_cast<void *>(&nsOnLoadingEndDelayedHook));
    g_startScrollDownTramp = installTrampoline(
        g_base + OFF_NS_StartScreen_startScrollDown,
        reinterpret_cast<void *>(&nsStartScrollDownHook));
    g_startBgmTramp = installTrampoline(
        g_base + OFF_NS_StartScreen_startBGM,
        reinterpret_cast<void *>(&nsStartBgmHook));
    g_onIntroFinishTramp = installTrampoline(
        g_base + OFF_NS_StartScreen_onIntroFinishOrSkip,
        reinterpret_cast<void *>(&nsOnIntroFinishHook));
    if (isSafeTrampolinePrologue(g_base + OFF_NS_StartScreen_onTouchBegan))
    {
        g_onTouchBeganTramp = installTrampoline(
            g_base + OFF_NS_StartScreen_onTouchBegan,
            reinterpret_cast<void *>(&nsOnTouchBeganHook));
    }
    g_getBgmPathTramp = installTrampoline(
        g_base + OFF_NS_GetBgmPath,
        reinterpret_cast<void *>(&nsGetBgmPathHook));

    patchTrampEntry(
        g_base + OFF_NS_GetBgmDuration,
        reinterpret_cast<void *>(&nsGetBgmDurationHook));
}
