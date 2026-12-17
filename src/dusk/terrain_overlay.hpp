#pragma once

#include <initializer_list>
#include <string_view>

namespace dusk::terrain {
// Private bits of the room instance's J3DShapePacket::mFlags, never J3DShape
// or the shared material. The packet's lock and visibility bits are independent.
inline constexpr unsigned OverlayCandidate = 1u << 31;
inline constexpr unsigned RigidRoom = 1u << 29; // bit 30 belongs to architectural normals

constexpr bool road_name(std::string_view name) {
    if (!name.ends_with("_v_x")) return false;
    // Compound names such as TuchiMichi and ZIshidatami are common. Match
    // the end of a token, allowing a numbered variant such as road1.
    while (!name.empty()) {
        const auto end = name.find('_');
        auto token = name.substr(0, end);
        while (!token.empty() && token.back() >= '0' && token.back() <= '9') token.remove_suffix(1);
        for (std::string_view word : {"michi", "miti", "road", "ishidatami", "isidatami"}) {
            if (word.size() > token.size()) continue;
            auto tail = token.substr(token.size() - word.size());
            std::size_t i = 0;
            for (; i < word.size(); ++i) {
                char c = tail[i];
                if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
                if (c != word[i]) break;
            }
            if (i == word.size()) return true;
        }
        if (end == name.npos) break;
        name.remove_prefix(end + 1);
    }
    return false;
}

// Room-specific edge families checked against nearby opaque triangles.
// Some identical labels are standalone in another room, even within Faron.
constexpr bool overlay_name(std::string_view stage, int room, std::string_view name) {
    if (road_name(name)) return true;
    // Fishing Hole, the grass fade over the dock boards (room model shape 29).
    if (stage == "F_SP127") return room == 0 && name == "ff_MA00_Kusa_v_x";
    if (stage == "F_SP115") {
        if (room == 0) return name == "dd_MA00_seal_v_x" || name == "ee_MA00_kusa_v_x";
        if (room == 1) return name == "dd_iz_koke_v_x" || name == "aa_box_yuka02_v_x";
    }
    if (stage != "F_SP108") return false;
    if (name == "ff_MA04_KiwaTuti_v_x") return room != 6;
    if (name == "gg_MA04_KiwaKusaA_v_x") return room == 0 || room == 4 || room == 6 || room == 8;
    if (name == "jj_MA04_KiwaKabe_v_x") return room == 3 || room == 4;
    return name == "hh_MA04_KiwaKusaB_v_x" || name == "pp_MA04_KiwaKusaC_v_x" ||
           name == "ss_MA04_KiwaKabe2_v_x" || name == "nn_MA04_KiwaRock_v_x";
}

static_assert(overlay_name("F_SP108", 0, "gg_MA04_KiwaKusaA_v_x"));
static_assert(!overlay_name("F_SP108", 1, "gg_MA04_KiwaKusaA_v_x"));
static_assert(!overlay_name("F_SP108", 6, "ff_MA04_KiwaTuti_v_x"));
static_assert(overlay_name("F_SP115", 0, "dd_MA00_seal_v_x"));
static_assert(overlay_name("F_SP127", 0, "ff_MA00_Kusa_v_x"));
static_assert(!overlay_name("F_SP127", 0, "ee_MA00_Kusa02_v_x"));
static_assert(!overlay_name("F_SP127", 1, "ff_MA00_Kusa_v_x"));
static_assert(!overlay_name("F_SP121", 0, "ff_MA00_Kusa_v_x"));
static_assert(!overlay_name("F_SP121", 10, "dd_MA00_Jari_A_v_x"));
static_assert(road_name("dd_MA00_TuchiMichi_A_v_x") && road_name("ii_MA00_road1_v_x"));
static_assert(road_name("ee_MA00_ZIshidatami_v_x") && road_name("ee_isidatami_v_x"));
static_assert(road_name("dd_MA04_KiwaMiti_v_x") && !road_name("dd_MA00_Jari_A_v_x"));
static_assert(!road_name("dd_roadside_v_x") && !road_name("dd_road_v"));
} // namespace dusk::terrain
