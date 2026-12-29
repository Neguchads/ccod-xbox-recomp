// SPDX-License-Identifier: MIT
#include "../src/common/pc_save_text.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <string>
#include <string_view>

namespace {
void Check(bool passed, const char* message) {
    if (!passed) {
        std::cerr << "PC save text check failed: " << message << '\n';
        std::exit(1);
    }
}

bool ContainsInsensitive(std::string_view text, std::string_view needle) {
    const auto lower = [](unsigned char ch) { return char(std::tolower(ch)); };
    for (size_t start = 0; start + needle.size() <= text.size(); ++start) {
        bool equal = true;
        for (size_t i = 0; i < needle.size(); ++i) {
            if (lower(static_cast<unsigned char>(text[start + i])) !=
                lower(static_cast<unsigned char>(needle[i]))) {
                equal = false;
                break;
            }
        }
        if (equal) return true;
    }
    return false;
}
}

int main() {
    constexpr std::array<uint32_t, 62> expected_ids{
        1542, 1547, 1553, 1555, 1557, 1559, 1560, 1561, 1568, 1570, 1571, 1572, 1573,
        1574, 1576, 1577, 1578, 1579, 1580, 1581, 1582, 1583, 1584, 1585, 1586, 1591,
        1592, 1594, 1595, 1596, 1597, 1598, 1599, 1600, 1601, 1602, 1603, 1604, 1605,
        1606, 1607, 1609, 1610, 1617, 1618, 1619, 1620, 1621, 1622, 1623, 1624, 1626,
        1627, 1628, 1629, 1630, 1631, 1632, 1633, 1634, 1635, 1640};

    using dev::PcSaveText;
    Check(std::string_view(PcSaveText(1577, true)) == "Carregar do PC?", "Portuguese load prompt");
    Check(std::string_view(PcSaveText(1577, false)) == "Load from PC?", "English load prompt");
    Check(std::string_view(PcSaveText(1579, true)) == "Salvar no PC?", "Portuguese save prompt");
    Check(std::string_view(PcSaveText(1579, false)) == "Save to PC?", "English save prompt");
    Check(std::string_view(PcSaveText(1559, true)).find("[size]") != std::string_view::npos,
          "Portuguese size placeholder");
    Check(std::string_view(PcSaveText(1559, false)).find("[size]") != std::string_view::npos,
          "English size placeholder");
    Check(std::string_view(PcSaveText(1574, true)).find("[port]") != std::string_view::npos,
          "Portuguese slot placeholder");
    Check(std::string_view(PcSaveText(1574, false)).find("[port]") != std::string_view::npos,
          "English slot placeholder");
    Check(PcSaveText(1541, true) == nullptr && PcSaveText(1641, false) == nullptr,
          "unknown text IDs preserve native fallback");

    unsigned mapped = 0;
    for (uint32_t id = 1542; id <= 1640; ++id) {
        const char* portuguese = PcSaveText(id, true);
        const char* english = PcSaveText(id, false);
        const bool expected = std::binary_search(expected_ids.begin(), expected_ids.end(), id);
        Check((portuguese != nullptr) == expected, "Portuguese mapping matches expected ID catalog");
        Check((english != nullptr) == expected, "English mapping matches expected ID catalog");
        Check((portuguese == nullptr) == (english == nullptr), "language mappings have matching IDs");
        if (!portuguese) continue;
        ++mapped;
        for (std::string_view text : {portuguese, english}) {
            Check(!ContainsInsensitive(text, "xbox"), "no Xbox branding in save messages");
            Check(!ContainsInsensitive(text, "ps2"), "no PS2 branding in save messages");
            Check(!ContainsInsensitive(text, "memory card"), "no memory-card wording in save messages");
            Check(!ContainsInsensitive(text, "memorycard"), "no memory-card wording in save messages");
            Check(!ContainsInsensitive(text, "cartão de memória"), "no Portuguese memory-card wording");
            Check(!ContainsInsensitive(text, "cartao de memoria"), "no unaccented Portuguese memory-card wording");
        }
    }
    Check(mapped == expected_ids.size(), "all expected save and load IDs are mapped");
    std::cout << "PC save text rules passed for " << mapped << " mapped IDs\n";
}
