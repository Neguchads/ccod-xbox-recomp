#pragma once
#include "stage_select_rules.h"
#include <atomic>
#include <chrono>

namespace dev::stage_select {
// UI submits a one-shot request; only the native gameplay poll consumes it.
inline std::atomic<uint64_t> request{0};
enum class Status { Idle, Queued, Rejected, Submitted };
inline std::atomic<Status> status{Status::Idle};
inline uint32_t NowMs() {
    return uint32_t(std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count());
}
bool Compatible(const uint8_t* base);
std::optional<Destination> Target(const uint8_t* base, unsigned index);
std::optional<Request> CurrentRequest(const uint8_t* base, unsigned index);
// Extended destinations (beyond the native XBE table).
inline unsigned ExtendedCount() { return static_cast<unsigned>(AllDestinations().size()); }
inline std::optional<Destination> ExtendedTarget(unsigned index) {
    auto all = AllDestinations();
    if (index >= all.size()) return {};
    return all[index];
}
}
