#pragma once

#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <ctime>
#include <dlfcn.h>
#include <random>

#include "offset.hpp"
#include "rtti.hpp"

extern uintptr_t g_base;

struct GameStr
{
    uint64_t hdr;
    uint64_t pad;
    uint64_t dataPtr;
};

inline bool gameStrIsLong(const GameStr *s)
{
    return (s->hdr & 1) != 0;
}

inline const char *gameStrText(const GameStr *s)
{
    return gameStrIsLong(s) ? reinterpret_cast<const char *>(s->dataPtr)
                            : reinterpret_cast<const char *>(s) + 1;
}

// 游戏侧的 operator delete（_ZdlPv），只在需要释放长串时延迟解析一次。
inline void gameOperatorDelete(void *p)
{
    static void (*fn)(void *) = nullptr;
    static bool resolved = false;
    if (!resolved)
    {
        resolved = true;
        fn = reinterpret_cast<void (*)(void *)>(dlsym(RTLD_DEFAULT, "_ZdlPv"));
    }
    if (fn && p)
        fn(p);
}

inline void gameStrInit(GameStr *s, const char *text)
{
    typedef void (*PFN_StrCtor)(void *, const char *);
    reinterpret_cast<PFN_StrCtor>(g_base + OFF_StringCtor)(s, text ? text : "");
}

inline void gameStrFree(GameStr *s)
{
    if (gameStrIsLong(s))
        gameOperatorDelete(reinterpret_cast<void *>(s->dataPtr));
}

// RAII 版本，避免每个调用点都手写 init / free 配对。
class ScopedGameStr
{
public:
    explicit ScopedGameStr(const char *text)
    {
        gameStrInit(&str_, text);
    }

    ~ScopedGameStr()
    {
        gameStrFree(&str_);
    }

    ScopedGameStr(const ScopedGameStr &) = delete;
    ScopedGameStr &operator=(const ScopedGameStr &) = delete;

    GameStr *get() { return &str_; }
    const GameStr *get() const { return &str_; }
    const char *text() const { return gameStrText(&str_); }

private:
    GameStr str_ = {};
};

struct LocalizedGameStr
{
    GameStr gs = {};
    LocalizedGameStr() = default;
    LocalizedGameStr(const LocalizedGameStr &) = delete;
    ~LocalizedGameStr() { gameStrFree(&gs); }
};

inline LocalizedGameStr gameLocalize(const char *key)
{
    return reinterpret_cast<LocalizedGameStr (*)(const char *)>(g_base + OFF_Localize)(key);
}

// UserDefault：通过 RTTI 虚表槽位解析，内部转成 SharedPreferences，this 传 nullptr 安全。

inline uintptr_t gameUserDefaultMethod(size_t slotByteOff)
{
    return rtti::vmethod("N7cocos2d11UserDefaultE", slotByteOff);
}

inline int gameGetBool(const char *key, int def)
{
    static auto fn = reinterpret_cast<int (*)(void *, const char *, int)>(gameUserDefaultMethod(0x0));
    return (fn && fn(nullptr, key, def)) ? 1 : 0;
}

inline void gameSetBool(const char *key, int value)
{
    static auto fn = reinterpret_cast<void (*)(void *, const char *, int)>(gameUserDefaultMethod(0x30));
    if (fn)
        fn(nullptr, key, value ? 1 : 0);
}

inline int gameGetInt(const char *key, int def)
{
    static auto fn = reinterpret_cast<int (*)(void *, const char *, int)>(gameUserDefaultMethod(0x8));
    return fn ? fn(nullptr, key, def) : def;
}

inline void gameSetInt(const char *key, int value)
{
    static auto fn = reinterpret_cast<void (*)(void *, const char *, int)>(gameUserDefaultMethod(0x38));
    if (fn)
        fn(nullptr, key, value);
}

// 读字符串；返回值复制进 out，调用方不持有游戏侧内存。
inline void gameGetString(const char *key, const char *def, char *out, size_t outSize)
{
    static auto fn = reinterpret_cast<GameStr (*)(void *, const char *, GameStr *)>(
        gameUserDefaultMethod(0x20));

    if (!out || outSize == 0)
        return;
    out[0] = 0;
    if (!fn)
        return;

    ScopedGameStr defStr(def);
    GameStr value = fn(nullptr, key, defStr.get());

    // 拷贝到调用方缓冲；游戏返回的串可能是长串（堆上），必须还给游戏释放。
    const char *text = gameStrText(&value);
    const size_t len = text ? __builtin_strlen(text) : 0;
    if (len >= outSize)
    {
        __builtin_memcpy(out, text, outSize - 1);
        out[outSize - 1] = 0;
    }
    else
    {
        __builtin_memcpy(out, text, len);
        out[len] = 0;
    }
    gameStrFree(&value);
}

inline void gameSetString(const char *key, const char *value)
{
    static auto fn = reinterpret_cast<void (*)(void *, const char *, GameStr *)>(
        gameUserDefaultMethod(0x50));
    if (!fn)
        return;
    ScopedGameStr str(value);
    fn(nullptr, key, str.get());
}

// 从 IsAnyDialogOpen 首两条指令 `adrp + ldr` 解码全局 GameManager* GOT 槽位地址。
inline uintptr_t gameManagerGotAddr()
{
    static uintptr_t addr = 0;
    if (!addr && g_base)
        addr = arm64::decodeAdrpLdr64(g_base + OFF_IsAnyDialogOpen);
    return addr;
}

// 节点首字段是 vtable 指针，所有方法都按**字节偏移**取槽（不要写成 vtable[下标]）。

// 取虚表槽；obj 为空或 vtable 为空时返回 nullptr。
inline void *gameVslot(const void *obj, size_t byteOffset)
{
    if (!obj)
        return nullptr;
    void *const *vt = *reinterpret_cast<void *const *const *>(obj);
    if (!vt)
        return nullptr;
    return *reinterpret_cast<void *const *>(reinterpret_cast<const char *>(vt) + byteOffset);
}

// 调用节点虚方法：gameVcall<void (*)(void *, int)>(node, OFF_VT_SET_VISIBLE, 1)
template <typename Fn, typename... Args>
inline auto gameVcall(void *obj, size_t byteOffset, Args... args) -> decltype(auto)
{
    auto fn = reinterpret_cast<Fn>(gameVslot(obj, byteOffset));
    return fn(obj, args...);
}

// 用游戏 ABI 构造 std::string 并调用 fn(&str)，结束后释放。
template <typename Fn>
inline bool withGameStr(const char *text, Fn fn)
{
    GameStr str;
    gameStrInit(&str, text);
    const bool ok = fn(&str);
    gameStrFree(&str);
    return ok;
}

// 按名字取子节点（vtable + OFF_VT_GET_CHILD）。找不到返回 nullptr。
inline void *childByName(void *root, const char *name)
{
    if (!root)
        return nullptr;
    void *found = nullptr;
    withGameStr(name, [&](void *str)
                {
        found = gameVcall<void *(*)(void *, void *)>(root, OFF_VT_GET_CHILD, str);
        return true; });
    return found;
}

// getVisibleSize 的 ABI 是 void f(Size *sret /*x8*/)，必须用裸垫片把 x0 搬到 x8。
// 用法：callGetVisibleSize(out, g_base + OFF_GetVisibleSize);
__attribute__((naked)) static void callGetVisibleSize(void *out __attribute__((unused)),
                                                      void *fn __attribute__((unused)))
{
    asm volatile("mov x8, x0\n"
                 "br  x1\n");
}

// 截断正态分布 N(mu, sigma^2)，截断区间 [mu - halfRange, mu + halfRange]
inline float gameRandomTruncNormal(double mu, double sigma, double halfRange)
{
    if (sigma <= 0.0 || halfRange <= 0.0)
        return static_cast<float>(mu);
    static std::mt19937 gen(static_cast<unsigned int>(std::time(nullptr)));
    std::normal_distribution<double> dist(mu, sigma);
    double val;
    do
    {
        val = dist(gen);
    } while (val < mu - halfRange || val > mu + halfRange);
    return static_cast<float>(val);
}

// ============================================================================
// Cocos2d-x Node / Action 最小桥接层
// ============================================================================

struct Vec2
{
    float x;
    float y;
};

struct Vec3
{
    float x;
    float y;
    float z;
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

inline void *gameOpNew(size_t sz)
{
    static auto fn = reinterpret_cast<void *(*)(size_t)>(dlsym(RTLD_DEFAULT, "_Znwm"));
    return fn ? fn(sz) : nullptr;
}

inline void gameOpDelete(void *p)
{
    if (p)
        gameOperatorDelete(p);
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

inline Size gameGetVisibleSize()
{
    void *director = reinterpret_cast<void *(*)()>(g_base + OFF_Director_getInstance)();
    Size s = {0.0f, 0.0f};
    if (director)
        callGetVisibleSizeWithDirector(&s, director, g_base + OFF_GetVisibleSize);
    return s;
}

inline void *gameGetGameManager()
{
    auto *got = *reinterpret_cast<void ***>(g_base + OFF_GameManager_ptr);
    return got ? *got : nullptr;
}

inline void *gameGetAudioManager()
{
    void *gm = gameGetGameManager();
    if (!gm)
        return nullptr;
    return *reinterpret_cast<void **>(static_cast<char *>(gm) + 0x10);
}

inline void *ccCreateSprite(const char *path)
{
    ScopedGameStr s(path);
    return reinterpret_cast<void *(*)(const GameStr *)>(g_base + OFF_NS_SpriteCreate)(s.get());
}

inline void *ccCreateSpriteWithTexture(void *tex)
{
    return reinterpret_cast<void *(*)(void *)>(g_base + OFF_NS_SpriteCreateWithTexture)(tex);
}

inline void *ccCreateLayerColor(const Color4B &color)
{
    return reinterpret_cast<void *(*)(const Color4B *)>(g_base + OFF_NS_LayerColorCreate)(&color);
}

inline void ccNodeStopAllActions(void *node)
{
    if (node)
        reinterpret_cast<void (*)(void *)>(g_base + OFF_NS_NodeStopAllActions)(node);
}

inline void *ccNodeGetChildByTag(void *parent, int tag)
{
    if (!parent)
        return nullptr;
    return gameVcall<void *(*)(void *, int)>(parent, OFF_VT_GET_CHILD_BY_TAG, tag);
}

inline Size ccNodeGetContentSize(void *node)
{
    const Size *s = gameVcall<const Size *(*)(void *)>(node, OFF_VT_GET_CONTENT_SIZE);
    return s ? *s : Size{0.0f, 0.0f};
}

inline void ccNodeSetPosition(void *node, float x, float y)
{
    Vec2 p = {x, y};
    gameVcall<void (*)(void *, const Vec2 *)>(node, OFF_VT_SET_POSITION, &p);
}

inline void ccNodeSetAnchorPoint(void *node, float x, float y)
{
    Vec2 a = {x, y};
    gameVcall<void (*)(void *, const Vec2 *)>(node, OFF_VT_SET_ANCHOR_POINT, &a);
}

inline void ccNodeSetScale(void *node, float s)
{
    gameVcall<void (*)(void *, float)>(node, OFF_VT_SET_SCALE, s);
}

inline float ccNodeGetScale(void *node)
{
    return gameVcall<float (*)(void *)>(node, OFF_VT_GET_SCALE);
}

inline float ccNodeGetScaleY(void *node)
{
    return gameVcall<float (*)(void *)>(node, OFF_VT_GET_SCALE_Y);
}

inline float ccNodeGetPositionX(void *node)
{
    return gameVcall<float (*)(void *)>(node, OFF_VT_GET_POSITION_X);
}

inline float ccNodeGetPositionY(void *node)
{
    return gameVcall<float (*)(void *)>(node, OFF_VT_GET_POSITION_Y);
}

inline void ccNodeSetPositionY(void *node, float y)
{
    gameVcall<void (*)(void *, float)>(node, OFF_VT_SET_POSITION_Y, y);
}

inline void ccNodeSetVisible(void *node, bool v)
{
    gameVcall<void (*)(void *, int)>(node, OFF_VT_SET_VISIBLE, v ? 1 : 0);
}

inline void ccNodeSetOpacity(void *node, uint8_t opacity)
{
    gameVcall<void (*)(void *, uint8_t)>(node, OFF_VT_SET_OPACITY, opacity);
}

inline void ccNodeSetTag(void *node, int tag)
{
    gameVcall<void (*)(void *, int)>(node, OFF_VT_SET_TAG, tag);
}

inline void ccNodeSetLocalZOrder(void *node, int z)
{
    gameVcall<void (*)(void *, int)>(node, OFF_VT_SET_LOCAL_Z_ORDER, z);
}

inline void ccNodeAddChild(void *parent, void *child)
{
    if (parent && child)
        gameVcall<void (*)(void *, void *)>(parent, OFF_VT_ADD_CHILD, child);
}

inline void ccNodeAddChildZ(void *parent, void *child, int z)
{
    if (parent && child)
        gameVcall<void (*)(void *, void *, int)>(parent, OFF_VT_ADD_CHILD_Z, child, z);
}

inline void ccNodeRemoveFromParent(void *node)
{
    if (node)
        gameVcall<void (*)(void *)>(node, OFF_VT_REMOVE_FROM_PARENT);
}

inline void ccNodeRunAction(void *node, void *action)
{
    if (node && action)
        gameVcall<void (*)(void *, void *)>(node, OFF_VT_RUN_ACTION, action);
}

inline void *ccMakeFadeIn(float sec)
{
    return reinterpret_cast<void *(*)(float)>(g_base + OFF_MakeFadeIn)(sec);
}

inline void *ccMakeFadeOut(float sec)
{
    return reinterpret_cast<void *(*)(float)>(g_base + OFF_MakeFadeOut)(sec);
}

inline void *ccMakeFadeTo(float sec, uint8_t opacity)
{
    return reinterpret_cast<void *(*)(float, uint8_t)>(g_base + OFF_NS_FadeToCreate)(sec, opacity);
}

inline void *ccMakeDelayTime(float sec)
{
    return reinterpret_cast<void *(*)(float)>(g_base + OFF_MakeDelayTime)(sec);
}

inline void *ccMakeRemoveSelf(bool cleanup)
{
    return reinterpret_cast<void *(*)(int)>(g_base + OFF_MakeRemoveSelf)(cleanup ? 1 : 0);
}

inline void *ccMakeScaleTo1(float sec, float s)
{
    return reinterpret_cast<void *(*)(float, float)>(g_base + OFF_NS_ScaleToCreate1)(sec, s);
}

inline void *ccMakeScaleTo2(float sec, float sx, float sy)
{
    return reinterpret_cast<void *(*)(float, float, float)>(g_base + OFF_NS_ScaleToCreate2)(sec, sx, sy);
}

inline void *ccMakeMoveTo(float sec, float x, float y)
{
    Vec3 pos = {x, y, 0.0f};
    return reinterpret_cast<void *(*)(const Vec3 *, float)>(g_base + OFF_NS_MoveToCreate)(&pos, sec);
}

inline void *ccMakeMoveBy(float sec, float dx, float dy)
{
    Vec3 delta = {dx, dy, 0.0f};
    return reinterpret_cast<void *(*)(const Vec3 *, float)>(g_base + OFF_MakeMoveBy)(&delta, sec);
}

inline void *ccMakeRepeat(void *action, uint32_t times)
{
    return reinterpret_cast<void *(*)(void *, uint32_t)>(g_base + OFF_NS_RepeatCreate)(action, times);
}

inline void *ccWrapEase(uintptr_t off, void *action)
{
    return reinterpret_cast<void *(*)(void *)>(g_base + off)(action);
}
