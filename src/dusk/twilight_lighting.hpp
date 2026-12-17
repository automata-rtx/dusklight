#pragma once

#include <algorithm>
#include <cmath>
#include <aurora/d3d9.h>
#include "d/d_stage.h"

namespace dusk::twilight {

// Half-intensity distance from dKy_GXInitLightDistAttn at room reference brightness.
// Solve the medium curve's linear and quadratic terms before fitting the Remix falloff.
inline float half_distance(const stage_pure_lightvec_info_class& src) {
    const float radius = src.radius;
    if (radius <= 0.f) return 0.f;
    constexpr float ratio = 0.99999f / (1.f - 0.99999f);
    switch (src.dist_atten_type) {
    case GX_DA_GENTLE: return radius * ratio;
    case GX_DA_MEDIUM: return radius * (std::sqrt(0.25f + 2.f * ratio) - 0.5f);
    case GX_DA_STEEP: return radius * std::sqrt(ratio);
    default: return 0.f;
    }
}

// Return the multiplier for live palette RGB. Inputs and travel are in world space.
inline float configure(AuroraTwilightLight& light, const stage_pure_lightvec_info_class& src,
                       bool outdoors, bool above, float roomDistance, bool hasAnchor) {
    const float reach = half_distance(src);
    const float cutoff = src.spotCutoff;
    if (src.spot_type != GX_SP_OFF && cutoff > 0.f && cutoff <= 90.f) {
        // Same vector as dKy_lightdir_set before the view transform.
        constexpr float radians = 0.01745329252f;
        const float pitch = src.directionX * radians;
        const float yaw = src.directionY * radians;
        light.direction[0] = std::cos(pitch) * std::cos(yaw);
        light.direction[1] = std::sin(pitch);
        light.direction[2] = std::cos(pitch) * std::sin(yaw);
        light.cutoffDegrees = cutoff;
        const float width = 1.f - std::cos(cutoff * radians);
        light.coneSoftness = std::clamp(width * (src.spot_type == GX_SP_COS2 ? 0.65f : 1.f), 0.001f, 1.f);
        // SDK spheres already attenuate. Bound the size of broad artistic spotlights.
        constexpr float softness = 0.12f;
        light.spotRadius = softness * std::clamp(reach > 0.f ? reach : roomDistance, 100.f, 2500.f);
        return 0.10f / (softness * softness);
    }

    // Small GX radii describe local pools, even when shared by multiple rooms
    // with widely separated spawn points. Keep their authored source positions.
    const bool local = reach > 0.f && reach < 100000.f;
    if (local || (hasAnchor && roomDistance < 10000.f)) {
        light.attenuationRadius = local ? reach : std::max(roomDistance, 500.f);
        light.diameterDegrees = 50.f;
        light.visibilityDistance = 24.f;
        return 0.85f;
    }

    const bool upper = outdoors && above;
    const float radius = src.radius;
    const bool positional = outdoors && !upper && hasAnchor &&
                            src.dist_atten_type == GX_DA_STEEP && roomDistance < 4.f * radius;
    light.diameterDegrees = !outdoors ? 50.f : upper ? 26.f : positional ? 45.f : 70.f;
    light.attenuationRadius = positional ? radius : 0.f;
    light.visibilityDistance = upper ? 0.f : 24.f;
    return upper ? 0.065f : positional ? 2.4f : 0.85f;
}

} // namespace dusk::twilight
