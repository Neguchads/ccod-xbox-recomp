#pragma once
#include "area_names.h"
#include <array>
#include <cstdint>
#include <optional>
#include <vector>

namespace dev::stage_select {
// Native table iteration at 0x889D0 covers exactly eleven six-byte entries.
inline constexpr uint32_t kTableAddress = 0x4E91F0;
inline constexpr unsigned kNativeEntryCount = 11, kEntrySize = 6;
inline constexpr uint32_t kPollCaller = 0x57467;
inline constexpr uint32_t kTransition = 6;
inline constexpr uint32_t kTransitionStyleFlag = 0x100000A4;
inline constexpr uint32_t kTimeoutMs = 5000;
struct Destination { uint8_t stage, room, entry, flags; uint16_t text; bool extended = false; };

// ---------- Extended destinations: mais areas e salas além da tabela nativa ----------
// Cada entrada estendida mapeia uma (area, sala) conhecida. Areas sem nome confirmado
// (0, 1, 7, 12, >=14) são ignoradas.
inline constexpr std::array<uint8_t, 9> kKnownStages = {2, 3, 4, 6, 8, 9, 10, 11, 13};
inline constexpr unsigned kMaxRoom = 127;

// Declaracao antecipada (definicao em stage_select.h): destino estendido por indice.
std::optional<Destination> ExtendedTarget(unsigned index);

// Extended list: (stage, room, entry, flags, text)
inline constexpr std::array<Destination, 27> kExtendedDestinations = {{
    // Garibaldi Temple (2)
    Destination{2, 0, 0, 0, 0x4E, true},
    Destination{2, 1, 0, 0, 0x4E, true},
    Destination{2, 2, 0, 0, 0x4E, true},
    // Eneomaos Machine Tower (3)
    Destination{3, 0, 0, 0, 0x4F, true},
    Destination{3, 1, 0, 0, 0x4F, true},
    Destination{3, 5, 0, 0, 0x4F, true},  // andar superior
    // Aiolon Ruins (4)
    Destination{4, 0, 0, 0, 0x50, true},
    Destination{4, 3, 0, 0, 0x50, true},
    // Dracula's Castle (6)
    Destination{6, 0, 0, 0, 0x51, true},
    Destination{6, 10, 0, 0, 0x51, true},
    Destination{6, 20, 0, 0, 0x51, true},  // andar mais alto
    // Forest of Jigramunt (8)
    Destination{8, 0, 0, 0, 0x52, true},
    Destination{8, 5, 0, 0, 0x52, true},
    // Infinite Corridor (9)
    Destination{9, 0, 0, 0, 0x53, true},
    Destination{9, 10, 0, 0, 0x53, true},
    Destination{9, 50, 0, 0, 0x53, true},  // profundo
    // Mortvia Aqueduct (10)
    Destination{10, 0, 0, 0, 0x54, true},
    Destination{10, 7, 0, 0, 0x54, true},
    // Cordova (11)
    Destination{11, 0, 0, 0, 0x55, true},
    Destination{11, 3, 0, 0, 0x55, true},
    // Baljhet Mountains (13)
    Destination{13, 0, 0, 0, 0x56, true},
    Destination{13, 8, 0, 0, 0x56, true},
    Destination{13, 15, 0, 0, 0x56, true},  // cume
}};

inline std::optional<Destination> Decode(const std::array<uint8_t, kEntrySize>& bytes) {
    Destination d{bytes[0], bytes[1], bytes[2], bytes[3], uint16_t(bytes[4] | (uint16_t(bytes[5]) << 8)), false};
    // Boss Rush needs its own game mode. Unknown map IDs are not guessed.
    if (!AreaName(d.stage) || d.stage == 5 || d.room > kMaxRoom || d.text < 0x4E || d.text > 0x58) return {};
    return d;
}

inline bool IsExtendedValid(const Destination& d) {
    // Valida area conhecida e sala dentro do limite
    for (auto s : kKnownStages) if (s == d.stage) {
        return d.room <= kMaxRoom && d.text >= 0x4E && d.text <= 0x58;
    }
    return false;
}

inline std::vector<Destination> AllDestinations() {
    std::vector<Destination> result;
    // Native entries: lidas da tabela do XBE em runtime (via Target).
    // Extended entries: lista estendida acima.
    for (const auto& d : kExtendedDestinations) {
        if (IsExtendedValid(d)) result.push_back(d);
    }
    return result;
}

struct Request { unsigned index; uint8_t stage, room; uint32_t created; };
inline uint64_t Pack(Request r) {
    // indices 0..kNativeEntryCount-1 = tabela nativa; acima = extended
    if (r.index >= kNativeEntryCount + kExtendedDestinations.size()) return 0;
    return (uint64_t(r.created) << 32) | (uint64_t(r.stage) << 16) | (uint64_t(r.room) << 8) | (r.index + 1);
}
inline std::optional<Request> Unpack(uint64_t packed) {
    const auto index = unsigned(packed & 0xFF);
    if (!index || index > (kNativeEntryCount + kExtendedDestinations.size()) || (packed & 0xFF000000ull)) return {};
    return Request{index - 1, uint8_t(packed >> 16), uint8_t(packed >> 8), uint32_t(packed >> 32)};
}
inline bool Fresh(Request r, uint32_t now, uint8_t stage, uint8_t room) {
    return uint32_t(now - r.created) <= kTimeoutMs && r.stage == stage && r.room == room;
}
inline bool SafePoll(uint32_t caller, uint32_t busy, uint32_t pending, bool player, bool menu, bool blocked) {
    return caller == kPollCaller && !busy && !pending && player && !menu && !blocked;
}

// Converte um Destination em Request para envio via canal de requisicao.
// O index eh calculado: nativo se index < kNativeEntryCount, estendido caso contrario.
inline std::optional<Destination> DestinationAt(unsigned index) {
    if (index < kNativeEntryCount) return std::nullopt;  // nativo lido na runtime
    return ExtendedTarget(index - kNativeEntryCount);
}

// Monta um Request a partir de um Destination ja resolvido. O caller deve saber
// se o destino e nativo ou estendido para montar o index correto.
inline Request MakeRequest(const Destination& d, unsigned index, uint32_t now) {
    return Request{index, d.stage, d.room, now};
}
}
