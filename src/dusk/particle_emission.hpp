#pragma once

namespace dusk {
// JPABaseEmitter::initStatus resets this PC-only bit on pool reuse.
inline constexpr unsigned FireEmission = 1u << 31;
} // namespace dusk
