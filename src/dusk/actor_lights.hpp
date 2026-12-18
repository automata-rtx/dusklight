#pragma once

#include <aurora/d3d9.h>
#include <algorithm>
#include <vector>
#include <string_view>

#include "d/actor/d_a_alink.h"
#include "d/actor/d_a_tbox.h"
#include "f_op/f_op_actor_iter.h"
#include "d/actor/d_a_obj_fireWood.h"
#include "d/actor/d_a_obj_fireWood2.h"
#include "d/actor/d_a_obj_ktOnFire.h"
#include "d/actor/d_a_obj_maki.h"
#include "d/actor/d_a_obj_lv1Candle00.h"
#include "d/actor/d_a_obj_lv1Candle01.h"
#include "d/actor/d_a_obj_lv2Candle.h"
#include "d/actor/d_a_obj_lv3Candle.h"
#include "d/actor/d_a_obj_poCandle.h"
#include "d/actor/d_a_obj_timeFire.h"
#include "d/actor/d_a_obj_TvCdlst.h"
#include "f_pc/f_pc_name.h"

namespace dusk {

// Power is calibrated at radius 10 and the vanilla torch's red channel (188).
// Preserve RGB ratios and animated dimming. Compensate for sphere surface area
// so adjusting shadow softness leaves total emitted flux unchanged.
inline void append_actor_light(std::vector<AuroraLocalLight>& lights, unsigned scene, const fopAc_ac_c* actor,
                               unsigned role, const cXyz& pos, float radius, float power, float strength,
                               float red, float green, float blue) {
    if (strength < 1e-6f || radius <= 0.f || power <= 0.f || (red <= 0.f && green <= 0.f && blue <= 0.f)) {
        return;
    }
    const float scale = power * strength * (100.f / 188.f) / (radius * radius);
    lights.push_back({scene, fopAcM_GetID(actor), role, pos.x, pos.y, pos.z, radius,
                      red * scale, green * scale, blue * scale});
}

inline void append_twilight_camera_light(std::vector<AuroraLocalLight>& lights, unsigned scene,
                                         const daAlink_c& player) {
    if (!aurora_d3d9_has_twilight_lights() || !dKy_darkworld_check() || daPy_py_c::checkNowWolfPowerUp()) return;
    // dKy_twilight_camelight_set owns the stage exceptions and marks its
    // active camera light with alpha 254. Alpha 253 is a different effect.
    for (int i = 0; i < 6; ++i) {
        const auto& light = g_env_light.field_0x0c18[i];
        if (light.field_0x26 != 1 || light.mColor.a != 254 || light.mRefDistance <= 0.f) continue;
        const auto pivot = player.current.pos + cXyz(0.f, 60.f, 0.f);
        const auto offset = light.mPos - pivot;
        const float distance = offset.abs();
        if (distance < 2.f) return;
        // Indoors bring the source close enough to clear the ceiling. Outside
        // preserve its location, limiting compensation for distant cutscenes.
        const bool outdoors = dKy_Outdoor_check();
        const float d = outdoors ? std::min(distance, 2500.f) :
                                   std::clamp(light.mRefDistance * 316.22f * 0.42f, 155.f, 170.f);
        const auto pos = outdoors ? light.mPos : pivot + offset * (d / distance);
        const float power = (outdoors ? 0.065f : 0.10f) * d * d * 0.01f;
        append_actor_light(lights, scene, &player, 254, pos, 0.16f * d, power, 1.f,
                           light.mColor.r, light.mColor.g, light.mColor.b);
        return;
    }
}

// Called once for each fully created actor. The temporary BossLight path uses
// the same warm colour as the permanent point light but retains a fade after
// extinguishing. Its actor's LIGHT_INFLUENCE can be uninitialized in that mode.
inline void append_fixture_lights(fopAc_ac_c* actor, unsigned scene, std::vector<AuroraLocalLight>& lights) {
    struct Fixture {
        float radius;
        float power;
    };
    constexpr Fixture fire{7.f, 100.f};
    constexpr Fixture brazier{18.f, 20.f};
    constexpr Fixture alternateBrazier{10.f, 100.f};
    constexpr Fixture candle{5.f, 20.f};
    auto emit = [&](Fixture fixture, const cXyz& pos, float strength, const LIGHT_INFLUENCE* point = nullptr) {
        append_actor_light(lights, scene, actor, 0, pos, fixture.radius, fixture.power, strength,
                           point ? point->mColor.r : 188, point ? point->mColor.g : 102,
                           point ? point->mColor.b : 66);
    };

    // The copied process name of fireWd2 aliases Lv1Cdl00. Only the requested
    // profile identifies which actor layout we can read.
    switch (fopAcM_GetProfName(actor)) {
    case fpcNm_ALINK_e: {
        auto& player = *static_cast<daAlink_c*>(actor);
        append_twilight_camera_light(lights, scene, player);
        // The source selector also serves wolf vision and the light sword.
        // Require the lantern's own flame and only sample its current burn level.
        const auto* flame = player.getKandelaarFlamePos();
        if (!flame || !player.mpHIO ||
            (player.mEquipItem == 0x103 && player.checkNoResetFlg3(daPy_py_c::FLG3_UNK_100000))) break;
        const auto& lamp = player.mpHIO->mItem.mLanternPL.m;
        if (lamp.mPower > 0.f) {
            append_actor_light(lights, scene, actor, 0, *flame, 5.f, 42.f, player.field_0x33fc / lamp.mPower,
                               lamp.mColorR, lamp.mColorG, lamp.mColorB);
        }
        break;
    }
    case fpcNm_TBOX_e: {
        auto& box = *static_cast<daTbox_c*>(actor);
        // OpenInit_com enables the effect only for special rewards. The game
        // cuts it on frame 152 even though demoProcOpen keeps writing mPow.
        if (box.flagCheck(8) && box.flagCheck(0x10) && box.mDemoFrame < 152) {
            emit({12.f, 80.f}, box.mLight.mPosition, box.mLight.mPow / 70.f, &box.mLight);
        }
        break;
    }
    case fpcNm_OBJ_MAKI_e: {
        const auto& a = *static_cast<obj_maki_class*>(actor);
        // The burning model owns the five emitters. Its vanilla point is cut on
        // execute, and the roast variant never initializes it. Use the authored
        // Maki hue (approximate gamma 2 conversion, preserving red power).
        if (a.field_0x57e == 0) {
            const auto center = a.current.pos + cXyz(0.f, 94.f, 0.f);
            append_actor_light(lights, scene, actor, 0, center, 85.f, 1000.f, 1.f, 175.f, 93.f * 93.f / 175.f, 0.f);
        }
        break;
    }
    case fpcNm_Obj_FireWood_e: {
        const auto& a = *static_cast<daFireWood_c*>(actor);
        emit(fire, a.mLightPos, a.mIsLit, &a.mLightInfluence);
        break;
    }
    case fpcNm_Obj_FireWood2_e: {
        const auto& a = *static_cast<daFireWood2_c*>(actor);
        const bool standard = a.mFlameType != 1;
        emit(standard ? brazier : alternateBrazier, a.mLightPos, a.mIsPLight ? a.mIsLit : a.mBossLightStrength,
             a.mIsPLight ? &a.mLightInfluence : nullptr);
        break;
    }
    case fpcNm_Obj_TimeFire_e: {
        const auto& a = *static_cast<daTimeFire_c*>(actor);
        // The actor already evaluated the switch and time interval, including midnight.
        emit(fire, a.mLightInfluence.mPosition, a.field_0x56d, &a.mLightInfluence);
        break;
    }
    case fpcNm_Tag_KtOnFire_e: {
        const auto& a = *static_cast<daKtOnFire_c*>(actor);
        emit(fire, a.mLightPos, a.field_0x6e2, &a.mLight);
        break;
    }
    case fpcNm_Obj_Lv1Cdl00_e: {
        const auto& a = *static_cast<daLv1Cdl00_c*>(actor);
        // Type 2 drives both vanilla paths. Use the fade once for the single flame.
        // Gerudo Desert's woodpile has a second, buried Cldst00 on the
        // same switch. Only the pile should light this fire.
        if (fopAcM_GetParam(actor) == 0x102 && fopAcM_GetRoomNo(actor) == 0 &&
            std::string_view(dComIfGp_getStartStageName()) == "F_SP124") break;
        emit(candle, a.mLightPos, a.mLightType == 1 ? a.mIsLit : a.mIntensity,
             a.mLightType == 1 || a.mLightType == 2 ? &a.mLight : nullptr);
        break;
    }
    case fpcNm_Obj_Lv1Cdl01_e: {
        const auto& a = *static_cast<daLv1Cdl01_c*>(actor);
        emit(candle, a.mLightPos, a.mLightType ? a.mIsLit : a.mIntensity, a.mLightType ? &a.mLight : nullptr);
        break;
    }
    case fpcNm_Obj_Lv2Candle_e: {
        const auto& a = *static_cast<daLv2Candle_c*>(actor);
        // Animated point lights freeze mIntensity on cut. The temporary path
        // continues to ramp it down. Unanimated point lights never write it.
        if (a.mLightType) {
            if (a.mIsLit) emit(candle, a.mLightPos, a.mLightAnm == 0xf ? 1.f : a.mIntensity, &a.mLight);
        } else {
            emit(candle, a.mLightPos, a.mIntensity);
        }
        break;
    }
    case fpcNm_Obj_Lv3Candle_e: {
        const auto& a = *static_cast<daLv3Candle_c*>(actor);
        // mIsLit selects the light path. Both variants burn continuously.
        emit(candle, a.mLightPos, a.mIsLit ? 1.f : a.mIntensity, a.mIsLit ? &a.mLight : nullptr);
        break;
    }
    case fpcNm_Obj_TvCdlst_e: {
        const auto& a = *static_cast<daTvCdlst_c*>(actor);
        emit(candle, a.field_0x700, a.mLightType ? a.field_0x6f8 : a.field_0x710,
             a.mLightType ? &a.mLight : nullptr);
        break;
    }
    case fpcNm_Obj_poCandle_e: {
        const auto& a = *static_cast<daPoCandle_c*>(actor);
        emit(candle, a.mLightPos, a.mLightType ? a.mOnPlight : a.mPlightRefDist,
             a.mLightType ? &a.mLight : nullptr);
        break;
    }
    }
}

// Paint observes the same world as the draws in both coupled and decoupled
// simulation. Walk the live queue, including off-screen lamps casting into view.
inline void submit_actor_lights() {
    if (!aurora_d3d9_has_local_lights()) return;
    static std::vector<AuroraLocalLight> lights;
    lights.clear();
    unsigned scene = dStage_roomControl_c::getProcID();
    fopAcIt_Executor([](void* object, void* data) {
        auto* actor = static_cast<fopAc_ac_c*>(object);
        // fpcEx_ToLineQ marks active processes 2, fpcEx_ExecuteQTo marks removal 3.
        if (actor->state.init_state == 2) {
            append_fixture_lights(actor, *static_cast<const unsigned*>(data), lights);
        }
        return 1;
    }, &scene);
    aurora_d3d9_set_local_lights(lights.data(), static_cast<unsigned>(lights.size()));
}

} // namespace dusk
