#pragma once

#include <string_view>

namespace dusk::architecture {
// Per-instance J3DShapePacket flag. Avoid shared J3DShape and material state.
inline constexpr unsigned WallCandidate = 1u << 30;

// Match the surveyed room material families, including numbered kabe (wall)
// and compound names. Aurora still has to validate each connected plane.
constexpr bool wall_name(std::string_view label) {
    for (; label.size() >= 4; label.remove_prefix(1)) {
        const auto lower = [](char c) { return c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : int(c); };
        if ((lower(label[0]) == 'w' && lower(label[1]) == 'a' && lower(label[2]) == 'l' && lower(label[3]) == 'l') ||
            (lower(label[0]) == 'k' && lower(label[1]) == 'a' && lower(label[2]) == 'b' && lower(label[3]) == 'e')) {
            return true;
        }
    }
    return false;
}
} // namespace dusk::architecture
