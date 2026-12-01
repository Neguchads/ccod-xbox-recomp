// SPDX-License-Identifier: MIT
#pragma once
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <limits>
#include <optional>
#include <string>

namespace pc_prompts {
// VirtualQuery describes runs of pages with matching state/protection. Scan
// only the returned readable region, so a terminator before a guard page is
// accepted without probing that page. The guest range is half-open [0, 2^32).
inline std::optional<std::string> ReadText(const uint8_t* base, uint32_t address) {
    if (!base || !address) return {};
    constexpr uint64_t guest_end = uint64_t(1) << 32;
    const auto origin = reinterpret_cast<uintptr_t>(base);
    uint64_t cursor = address;
    size_t remaining = 4097; // 4096 text bytes plus the terminator
    std::string text;
    while (remaining && cursor < guest_end) {
        if (cursor > std::numeric_limits<uintptr_t>::max() - origin) return {};
        const auto host = origin + uintptr_t(cursor);
        MEMORY_BASIC_INFORMATION info{};
        if (!VirtualQuery(reinterpret_cast<const void*>(host), &info, sizeof(info)) ||
            info.State != MEM_COMMIT || (info.Protect & (PAGE_GUARD | PAGE_NOACCESS))) return {};
        switch (info.Protect & 0xff) {
        case PAGE_READONLY: case PAGE_READWRITE: case PAGE_WRITECOPY:
        case PAGE_EXECUTE_READ: case PAGE_EXECUTE_READWRITE: case PAGE_EXECUTE_WRITECOPY: break;
        default: return {};
        }
        const auto region = reinterpret_cast<uintptr_t>(info.BaseAddress);
        if (info.RegionSize > std::numeric_limits<uintptr_t>::max() - region) return {};
        const auto end = region + info.RegionSize;
        if (end <= host) return {};
        const auto span = size_t(std::min<uint64_t>({remaining, end - host, guest_end - cursor}));
        const char* bytes = reinterpret_cast<const char*>(host);
        if (const auto terminator = static_cast<const char*>(std::memchr(bytes, 0, span))) {
            text.append(bytes, size_t(terminator - bytes));
            return text;
        }
        text.append(bytes, span);
        cursor += span;
        remaining -= span;
    }
    return {};
}
} // namespace pc_prompts
