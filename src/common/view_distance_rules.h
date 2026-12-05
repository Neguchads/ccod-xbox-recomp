#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>

namespace cod_view {
inline constexpr int kOriginalDistance = 100;
inline constexpr std::array kDrawDistances{100, 150, 200, 400};
inline constexpr std::array kFogDistances{100, 150, 200, 400, 0};

template <std::size_t N>
constexpr int DistancePreset(int value, const std::array<int, N>& presets) {
    return std::ranges::find(presets, value) == presets.end() ? kOriginalDistance : value;
}

constexpr int32_t DrawFar(int32_t original, int percent) {
    if (original <= 0 || percent == kOriginalDistance) return original;
    return int32_t(std::min((int64_t(original) * percent + 50) / 100, int64_t(0x3fffffff)));
}

struct FogCoefficients {
    float a, b;
};

constexpr FogCoefficients FogAtDistance(FogCoefficients original, int percent) {
    if (percent == 0) return {-128.0f, 128.0f * 1073741824.0f};
    // Moving both planes by the same factor leaves A unchanged and scales B.
    return {original.a, original.b * (float(percent) / 100.0f)};
}
}
