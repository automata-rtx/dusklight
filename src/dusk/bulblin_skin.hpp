#pragma once

#include <iterator>

namespace dusk::bulblin {
// Per-instance J3DShapePacket marker. Bits 29–31 belong to room surfaces.
inline constexpr unsigned BodyPacket = 1u << 28;
inline constexpr unsigned JointCount = 26;
// Stable replacement slots, independent of the MAT3 and shape table orders.
inline constexpr const char* Materials[] = {"eye", "rd_skin", "rd_suso", "rd_bow"};
}
