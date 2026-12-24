#pragma once

// 运行时 RTTI 虚表 / std::function 回调解析器 + ARM64 指令解码辅助。
//
// libcocos2dcpp.so 虽已 strip 符号表，但保留了完整的 Itanium C++ ABI RTTI
// （.rodata 中的类型名字符串 + PT_GNU_RELRO 中的 typeinfo 与 vtable）。
// 在 JNI_OnLoad 时通过 dl_iterate_phdr 一次线性扫描 PT_GNU_RELRO（~1.2MB，耗时 <2ms），
// 即可按类名/lambda 签名直接解析虚表、虚函数与 std::function::operator()，
// 避免在 offset.hpp 中硬编码大量随版本漂移的地址。

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <link.h>
#include <vector>

#include "offset.hpp"
#include "trampoline.hpp"

namespace rtti
{
    struct TypeInfoEntry
    {
        uintptr_t ti;
        const char *name;
    };

    struct VtableEntry
    {
        uintptr_t vt; // 指向首个虚函数槽位（即对象 [this+0] 所存的虚表指针）
        const char *name;
        bool isPrimary; // offset_to_top == 0
    };

    struct SegmentRange
    {
        uintptr_t rxStart = 0;
        uintptr_t rxEnd = 0;
        uintptr_t relroStart = 0;
        uintptr_t relroEnd = 0;
    };

    inline SegmentRange &segRange()
    {
        static SegmentRange s;
        return s;
    }

    inline std::vector<VtableEntry> &vtables()
    {
        static std::vector<VtableEntry> v;
        return v;
    }

    inline int onPhdrSegments(struct dl_phdr_info *info, size_t, void *data)
    {
        if (!isModuleName(info->dlpi_name, TARGET))
            return 0;
        auto *out = static_cast<SegmentRange *>(data);
        const uintptr_t base = static_cast<uintptr_t>(info->dlpi_addr);
        for (ElfW(Half) i = 0; i < info->dlpi_phnum; ++i)
        {
            const auto &ph = info->dlpi_phdr[i];
            if (ph.p_type == PT_LOAD && (ph.p_flags & PF_X))
            {
                out->rxStart = base + ph.p_vaddr;
                out->rxEnd = out->rxStart + ph.p_memsz;
            }
            else if (ph.p_type == PT_GNU_RELRO)
            {
                out->relroStart = base + ph.p_vaddr;
                out->relroEnd = out->relroStart + ph.p_memsz;
            }
        }
        return 1;
    }

    inline bool looksLikeItaniumName(const char *s, uintptr_t maxEnd)
    {
        const uintptr_t addr = reinterpret_cast<uintptr_t>(s);
        if (addr >= maxEnd)
            return false;
        const unsigned char c0 = static_cast<unsigned char>(s[0]);
        if (!((c0 >= '1' && c0 <= '9') || c0 == 'N' || c0 == 'Z'))
            return false;
        const size_t limit = (maxEnd - addr < 512) ? static_cast<size_t>(maxEnd - addr) : 512;
        for (size_t i = 1; i < limit; ++i)
        {
            const unsigned char c = static_cast<unsigned char>(s[i]);
            if (c == 0)
                return i >= 3;
            if (c < 0x20 || c >= 0x7F)
                return false;
        }
        return false;
    }

    inline void init()
    {
        auto &vts = vtables();
        if (!vts.empty())
            return;

        auto &seg = segRange();
        dl_iterate_phdr(onPhdrSegments, &seg);
        if (!seg.rxStart || !seg.relroStart || seg.relroEnd <= seg.relroStart + 16)
            return;

        // Pass 1：收集 PT_GNU_RELRO 内所有 typeinfo（[ti + 8] 指向 .rodata 中的 Itanium 名字串）
        std::vector<TypeInfoEntry> tis;
        tis.reserve(8192);
        const uintptr_t start = (seg.relroStart + 7) & ~static_cast<uintptr_t>(7);
        const uintptr_t end = seg.relroEnd & ~static_cast<uintptr_t>(7);
        for (uintptr_t va = start + 8; va < end; va += 8)
        {
            const uintptr_t ptr = *reinterpret_cast<const uintptr_t *>(va);
            if (ptr >= seg.rxStart && ptr < seg.rxEnd)
            {
                const char *s = reinterpret_cast<const char *>(ptr);
                if (looksLikeItaniumName(s, seg.rxEnd))
                    tis.push_back({va - 8, s});
            }
        }

        // Pass 2：扫描所有指向上述 typeinfo 的虚表槽位（[vt - 8] == ti，[vt - 16] == offset_to_top）
        vts.reserve(8192);
        for (uintptr_t va = start + 8; va + 8 <= end; va += 8)
        {
            const uintptr_t ptr = *reinterpret_cast<const uintptr_t *>(va);
            if (ptr < seg.relroStart || ptr >= seg.relroEnd)
                continue;
            auto it = std::lower_bound(
                tis.begin(), tis.end(), ptr,
                [](const TypeInfoEntry &e, uintptr_t key)
                { return e.ti < key; });
            if (it != tis.end() && it->ti == ptr)
            {
                const int64_t offsetToTop = *reinterpret_cast<const int64_t *>(va - 8);
                vts.push_back({va + 8, it->name, offsetToTop == 0});
            }
        }
    }

    // 查找精确 Itanium 类名的主虚表指针（offset_to_top == 0），找不到返回 0。
    inline uintptr_t vtable(const char *exactName)
    {
        for (const auto &e : vtables())
        {
            if (e.isPrimary && strcmp(e.name, exactName) == 0)
                return e.vt;
        }
        return 0;
    }

    // 查找类主虚表中指定字节偏移处的虚函数地址，找不到返回 0。
    inline uintptr_t vmethod(const char *exactClassName, size_t slotByteOff)
    {
        const uintptr_t vt = vtable(exactClassName);
        if (!vt)
            return 0;
        return *reinterpret_cast<const uintptr_t *>(vt + slotByteOff);
    }

    // 查找 std::function::__func 对应的 operator()（虚表 +0x30 槽位）。
    // 要求 RTTI 名同时包含 "__func"、sub1 与可选 sub2；若非唯一匹配返回 0。
    inline uintptr_t stdFunc(const char *sub1, const char *sub2 = nullptr)
    {
        uintptr_t matchVt = 0;
        for (const auto &e : vtables())
        {
            if (!e.isPrimary)
                continue;
            if (!strstr(e.name, "__func"))
                continue;
            if (!strstr(e.name, sub1))
                continue;
            if (sub2 && !strstr(e.name, sub2))
                continue;
            if (matchVt != 0)
                return 0; // 非唯一，拒绝歧义
            matchVt = e.vt;
        }
        if (!matchVt)
            return 0;
        return *reinterpret_cast<const uintptr_t *>(matchVt + 0x30);
    }
} // namespace rtti

namespace arm64
{
    inline uintptr_t decodeAdrp(uintptr_t pc, uint32_t insn)
    {
        if ((insn & 0x9F000000u) != 0x90000000u)
            return 0;
        const int64_t immlo = (insn >> 29) & 3u;
        const int64_t immhi = (insn >> 5) & 0x7FFFFu;
        int64_t imm = (immhi << 2) | immlo;
        if (imm & (1LL << 20))
            imm -= (1LL << 21);
        return (pc & ~static_cast<uintptr_t>(0xFFF)) + static_cast<uintptr_t>(imm << 12);
    }

    inline uintptr_t decodeBl(uintptr_t pc)
    {
        const uint32_t insn = readWord(pc);
        if ((insn & 0xFC000000u) != 0x94000000u)
            return 0;
        int64_t imm26 = insn & 0x3FFFFFFu;
        if (imm26 & (1LL << 25))
            imm26 -= (1LL << 26);
        return pc + static_cast<uintptr_t>(imm26 * 4);
    }

    // 解码相邻两条指令 `adrp xN, page ; ldr xM, [xN, #imm*8]`
    inline uintptr_t decodeAdrpLdr64(uintptr_t adrpPc)
    {
        const uintptr_t page = decodeAdrp(adrpPc, readWord(adrpPc));
        if (!page)
            return 0;
        const uint32_t ldr = readWord(adrpPc + 4);
        if ((ldr & 0xFFC00000u) != 0xF9400000u)
            return 0;
        return page + (((ldr >> 10) & 0xFFFu) * 8u);
    }

    // 在 [fnStart, fnStart + maxBytes) 内查找首对 `adrp + add` 并解码目标地址。
    inline uintptr_t findAdrpAdd(uintptr_t fnStart, size_t maxBytes)
    {
        for (size_t off = 0; off + 8 <= maxBytes; off += 4)
        {
            const uintptr_t pc = fnStart + off;
            const uint32_t i0 = readWord(pc);
            const uintptr_t page = decodeAdrp(pc, i0);
            if (!page)
                continue;
            const uint32_t rd = i0 & 0x1Fu;
            const uint32_t i1 = readWord(pc + 4);
            if ((i1 & 0xFFC00000u) == 0x91000000u && ((i1 >> 5) & 0x1Fu) == rd)
                return page + ((i1 >> 10) & 0xFFFu);
        }
        return 0;
    }

    // 在 [start, start + maxBytes) 内查找指定机器码指令字。
    inline uintptr_t findWord(uintptr_t start, size_t maxBytes, uint32_t word)
    {
        for (size_t off = 0; off + 4 <= maxBytes; off += 4)
            if (readWord(start + off) == word)
                return start + off;
        return 0;
    }

    // 在 [start, start + maxBytes) 内查找调用 target 的 bl 指令地址。
    inline uintptr_t findBlTo(uintptr_t start, size_t maxBytes, uintptr_t target)
    {
        for (size_t off = 0; off + 4 <= maxBytes; off += 4)
            if (decodeBl(start + off) == target)
                return start + off;
        return 0;
    }
} // namespace arm64
