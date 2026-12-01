#pragma once
#include "stage_select_rules.h"
#include <atomic>
#include <chrono>

namespace dev::stage_select {
// UI submits a one-shot request; only the native gameplay poll consumes it.
// Defined in stage_select.cpp (single instance across all translation units).
extern std::atomic<uint64_t> request;
enum class Status : uint8_t { Idle, Queued, Rejected, Submitted };
extern std::atomic<Status> status;
uint32_t NowMs();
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
