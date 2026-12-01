#pragma once
#include "area_names.h"
#include <array>
#include <cstdint>
#include <optional>

namespace dev::stage_select {
// Native table iteration at 0x889D0 covers exactly eleven six-byte entries.
inline constexpr uint32_t kTableAddress = 0x4E91F0;
inline constexpr unsigned kEntryCount = 11, kEntrySize = 6;
inline constexpr uint32_t kPollCaller = 0x57467;
inline constexpr uint32_t kTransition = 6;
inline constexpr uint32_t kTransitionStyleFlag = 0x100000A4;
inline constexpr uint32_t kTimeoutMs = 5000;
struct Destination { uint8_t stage, room, entry, flags; uint16_t text; };
inline std::optional<Destination> Decode(const std::array<uint8_t, kEntrySize>& bytes) {
    Destination d{bytes[0], bytes[1], bytes[2], bytes[3], uint16_t(bytes[4] | (uint16_t(bytes[5]) << 8))};
    // Boss Rush needs its own game mode. Unknown map IDs are not guessed.
    if (!AreaName(d.stage) || d.stage == 5 || d.room > 127 || d.text < 0x4E || d.text > 0x58) return {};
    return d;
}
struct Request { unsigned index; uint8_t stage, room; uint32_t created; };
inline uint64_t Pack(Request r) {
    if (r.index >= kEntryCount) return 0;
    return (uint64_t(r.created) << 32) | (uint64_t(r.stage) << 16) | (uint64_t(r.room) << 8) | (r.index + 1);
}
inline std::optional<Request> Unpack(uint64_t packed) {
    const auto index = unsigned(packed & 0xFF);
    if (!index || index > kEntryCount || (packed & 0xFF000000ull)) return {};
    return Request{index - 1, uint8_t(packed >> 16), uint8_t(packed >> 8), uint32_t(packed >> 32)};
}
inline bool Fresh(Request r, uint32_t now, uint8_t stage, uint8_t room) {
    return uint32_t(now - r.created) <= kTimeoutMs && r.stage == stage && r.room == room;
}
inline bool SafePoll(uint32_t caller, uint32_t busy, uint32_t pending, bool player, bool menu, bool blocked) {
    return caller == kPollCaller && !busy && !pending && player && !menu && !blocked;
}
}
