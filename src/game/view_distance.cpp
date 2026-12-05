#include "common/cod_game_signature.h"
#include "common/dev_runtime.h"
#include "common/guest_memory_guard.h"
#include "common/view_distance_rules.h"
#include "xdk/hle.h"
#include <atomic>
#include <cmath>
#include <cstring>
#include <optional>

X86_EXTERN_FUNC(__imp__sub_00012A90);
X86_EXTERN_FUNC(__imp__sub_00012B90);
X86_EXTERN_FUNC(__imp__sub_00361410);

namespace {
// Verified against the USA XBE setters. Fog distances themselves stay native.
constexpr uint32_t kFogCoefficientsAddress = 0x12FC1F8;
constexpr uint32_t kDrawFarAddress = 0x12FC22C;
constexpr uint32_t kMatricesDirtyAddress = 0x12FC7B2;

std::atomic<uint8_t*> verified_image{nullptr};
std::optional<int32_t> native_far;
std::optional<cod_view::FogCoefficients> native_fog;
int applied_draw = cod_view::kOriginalDistance;
int applied_fog = cod_view::kOriginalDistance;

template <typename T>
T Read(uint8_t* base, uint32_t address) {
    T value;
    std::memcpy(&value, base + address, sizeof(value));
    return value;
}

template <typename T>
void Write(uint8_t* base, uint32_t address, T value) {
    std::memcpy(base + address, &value, sizeof(value));
}

void ApplySettings(uint8_t* base) {
    bool changed = false;
    const int draw = dev::draw_distance_percent.load();
    if (native_far && draw != applied_draw) {
        Write(base, kDrawFarAddress, cod_view::DrawFar(*native_far, draw));
        applied_draw = draw;
        changed = true;
    }
    const int fog = dev::fog_distance_percent.load();
    if (native_fog && fog != applied_fog) {
        Write(base, kFogCoefficientsAddress, cod_view::FogAtDistance(*native_fog, fog));
        applied_fog = fog;
        changed = true;
    }
    if (changed) Write(base, kMatricesDirtyAddress, uint8_t{1});
}

template <size_t N>
bool Matches(uint8_t* base, uint32_t address, const cod_game_signature::Signature<N>& signature) {
    return dev::ReadableGuestRange(base, address, N) && signature.Matches(base + address);
}
}

void dev::ValidateViewDistanceImage(uint8_t* base) {
    using cod_game_signature::Signature;
    native_far.reset();
    native_fog.reset();
    applied_draw = applied_fog = cod_view::kOriginalDistance;
    verified_image =
        Matches(base, 0x12A90, Signature<117>{"4fca4238e339b28cc5dc9e0b514015892176b1472ead05c7ecaf8f62f4e510a3"}) &&
        Matches(base, 0x12B90, Signature<18>{"45f62e4fff081a8190d81d26137db14b8d5ac422cac8f40723fef5d4d5ca0798"}) &&
        Matches(base, 0x361410, Signature<24>{"a425ef017c8157c20bd8c5c84c0e4b2c1cd49a4dcf9ca64ad66b64a63836a4e5"}) &&
        ReadableGuestRange(base, kFogCoefficientsAddress, sizeof(cod_view::FogCoefficients)) &&
        ReadableGuestRange(base, kDrawFarAddress, sizeof(int32_t)) &&
        ReadableGuestRange(base, kMatricesDirtyAddress, 1) ? base : nullptr;
}

bool dev::ViewDistanceSupported() { return verified_image != nullptr; }

X86_FUNC(sub_00012A90) {
    __imp__sub_00012A90(ctx, base);
    if (base && base == verified_image) {
        const auto fog = Read<cod_view::FogCoefficients>(base, kFogCoefficientsAddress);
        native_fog.reset();
        if (std::isfinite(fog.a) && std::isfinite(fog.b) && fog.b > 0) native_fog = fog;
        applied_fog = cod_view::kOriginalDistance;
        ApplySettings(base);
    }
}

X86_FUNC(sub_00012B90) {
    __imp__sub_00012B90(ctx, base);
    if (base && base == verified_image) {
        const auto far_plane = Read<int32_t>(base, kDrawFarAddress);
        native_far.reset();
        if (far_plane > 0) native_far = far_plane;
        applied_draw = cod_view::kOriginalDistance;
        ApplySettings(base);
    }
}

X86_FUNC(sub_00361410) {
    if (base && base == verified_image) ApplySettings(base);
    __imp__sub_00361410(ctx, base);
}
