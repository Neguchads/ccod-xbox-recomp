// SPDX-License-Identifier: MIT
#pragma once
#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>
#include <algorithm>

namespace pc_prompts {
// Virtual-key values are kept platform independent for the standalone tests.
inline std::string KeyLabel(int key) {
    if ((key >= '0' && key <= '9') || (key >= 'A' && key <= 'Z')) return std::string(1, char(key));
    if (key >= 0x60 && key <= 0x69) return "Num " + std::to_string(key - 0x60);
    if (key >= 0x70 && key <= 0x87) return "F" + std::to_string(key - 0x6f);
    switch (key) {
    case 0: return "Unbound";
    case 1: return "Mouse Left"; case 2: return "Mouse Right";
    case 4: return "Mouse Middle"; case 5: return "Mouse X1"; case 6: return "Mouse X2";
    case 8: return "Backspace"; case 9: return "Tab"; case 13: return "Enter";
    case 16: return "Shift"; case 17: return "Ctrl"; case 18: return "Alt";
    case 27: return "Esc";
    case 32: return "Space"; case 33: return "Page Up"; case 34: return "Page Down";
    case 35: return "End"; case 36: return "Home";
    case 37: return "Left"; case 38: return "Up"; case 39: return "Right"; case 40: return "Down";
    case 45: return "Insert"; case 46: return "Delete";
    case 106: return "Num *"; case 107: return "Num +"; case 109: return "Num -";
    case 110: return "Num ."; case 111: return "Num /";
    default: return {}; // Unknown/layout-dependent keys retain the original prompt.
    }
}
using Labels = std::array<std::string, 28>;
// An unsupported alias affects only its action. Never show an incomplete alias
// list, but keep independently recognized actions usable. Zero means unbound.
template<class Bindings> Labels BindingLabels(const Bindings& bindings) {
    Labels labels{};
    std::array<bool, 28> unsupported{};
    std::array<std::vector<int>, 28> seen{};
    for (const auto& binding : bindings) {
        if (binding.button < 0 || size_t(binding.button) >= labels.size()) continue;
        const auto index = size_t(binding.button);
        if (binding.key == 0) continue;
        auto& keys = seen[index];
        if (std::find(keys.begin(), keys.end(), binding.key) != keys.end()) continue;
        keys.push_back(binding.key);
        const auto label = KeyLabel(binding.key);
        if (label.empty()) { unsupported[index] = true; continue; }
        if (!labels[index].empty()) labels[index] += " / ";
        labels[index] += label;
    }
    for (size_t i = 0; i < labels.size(); ++i) {
        if (unsupported[i]) labels[i].clear();
        else if (labels[i].empty()) labels[i] = "Unbound";
    }
    return labels;
}
inline bool Owned(uint32_t id) {
    switch (id) {
    case 329: case 1538: case 1539: case 1540:
    case 1654: case 1656: case 1663: case 1675: return true;
    default: return false;
    }
}
inline bool Eligible(bool enabled, bool keyboard, bool controller, bool portuguese, uint32_t language) {
    return enabled && keyboard && !controller && !portuguese && language == 1;
}
// Only authored frontend prompt IDs. Preserve control codes, substitutions and
// all unrelated text. Labels use the same physical button IDs as input bindings.
inline std::optional<std::string> Format(uint32_t id, std::string_view original, const Labels& labels) {
    if (!Owned(id) || original.size() > 4096) return {};
    std::string text(original);
    bool changed = false;
    const auto replace = [&](std::string_view token, unsigned button) {
        if (labels[button].empty()) return;
        const std::string replacement = "[" + labels[button] + "]";
        for (size_t at = 0; (at = text.find(token, at)) != std::string::npos; at += replacement.size()) {
            text.replace(at, token.size(), replacement); changed = true;
        }
    };
    replace("^<KEY_A>", 0); replace("^<KEY_B>", 1);
    replace("^<KEY_X>", 2); replace("^<KEY_Y>", 3);
    replace("^<KEY_SORT>", 2);
    // DCD/CNL resolve to B/A in the original token table. The upstream
    // keyboard input sends physical buttons; it does not swap these in menus.
    replace("^<KEY_DCD>", 1); replace("^<KEY_CNL>", 0);
    const auto pair = [&](std::string_view token, unsigned first, unsigned second) {
        if (labels[first].empty() || labels[second].empty()) return;
        const std::string replacement = "[" + labels[first] + "]/[" + labels[second] + "]";
        for (size_t at = 0; (at = text.find(token, at)) != std::string::npos; at += replacement.size()) {
            text.replace(at, token.size(), replacement); changed = true;
        }
    };
    if (id == 1538 || id == 1539 || id == 1540) {
        pair("up/down directional pad", 24, 25);
        pair("left/right directional pad", 26, 27);
    }
    if (id == 1654 || id == 1656 || id == 1663 || id == 1675)
        pair("Left/right directional pad", 26, 27);
    if (!changed) return {};
    return text;
}
} // namespace pc_prompts
