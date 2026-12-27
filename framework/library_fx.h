/* SPDX-License-Identifier: MPL-2.0 */
#ifndef FM1_FRAMEWORK_LIBRARY_FX_H
#define FM1_FRAMEWORK_LIBRARY_FX_H

#include <stdint.h>

#include "foundation_library/rad_bone.h"

/* The product owns the slot state and the UI; Foundation Library owns the
 * effect model and its parameter metadata. This adapter keeps that boundary
 * explicit while the first product slot is Rad Bone. */
typedef struct {
    const FoundationLibraryEffect *descriptor;
    FoundationLibraryRadBone rad_bone;
    uint8_t parameters[4];
    uint8_t calibration[4];
    uint8_t enabled;
} FmLibraryFx;

static inline void fm_library_fx_init(FmLibraryFx *fx, uint32_t sample_rate)
{
    if (!fx)
        return;
    *fx = (FmLibraryFx){0};
    fx->descriptor = &foundation_library_rad_bone_effect;
    fx->descriptor->init(&fx->rad_bone, sample_rate);
    for (uint32_t index = 0u;
         index < fx->descriptor->parameter_count && index < 4u; ++index)
        fx->parameters[index] =
            (uint8_t)fx->descriptor->parameters[index].initial;
    /* The Elk's calibrated player default starts Rad Bone at its slowest
     * visible RATE; the Library descriptor default remains shared. */
    fx->parameters[FOUNDATION_LIBRARY_RAD_BONE_PARAM_RATE] = 0u;
    fx->rad_bone.rate = 0u;
    if (fx->descriptor->calibration) {
        for (uint32_t index = 0u;
             index < fx->descriptor->calibration->parameter_count
                 && index < 4u; ++index)
            fx->calibration[index] = (uint8_t)fx->descriptor->calibration
                ->parameters[index].initial;
    }
    fx->enabled = 0u;
}

static inline void fm_library_fx_set_parameter(FmLibraryFx *fx,
                                                uint8_t index,
                                                int32_t value)
{
    const FoundationLibraryParameter *parameter;

    if (!fx || !fx->descriptor || index >= fx->descriptor->parameter_count
        || index >= 4u)
        return;
    parameter = &fx->descriptor->parameters[index];
    value = foundation_library_clamp_parameter(parameter, value);
    fx->parameters[index] = (uint8_t)value;
    switch (index) {
    case FOUNDATION_LIBRARY_RAD_BONE_PARAM_RATE:
        fx->rad_bone.rate = (uint8_t)value;
        break;
    case FOUNDATION_LIBRARY_RAD_BONE_PARAM_FEEDBACK:
        fx->rad_bone.feedback = (uint8_t)value;
        break;
    case FOUNDATION_LIBRARY_RAD_BONE_PARAM_SHIFT:
        fx->rad_bone.shift = (uint8_t)value;
        break;
    case FOUNDATION_LIBRARY_RAD_BONE_PARAM_MODE:
        fx->rad_bone.mode = (uint8_t)value;
        break;
    default:
        break;
    }
}

static inline void fm_library_fx_set_calibration(FmLibraryFx *fx,
                                                  uint8_t index,
                                                  int32_t value)
{
    const FoundationLibraryCalibrationParameter *parameter;

    if (!fx || !fx->descriptor || !fx->descriptor->calibration
        || index >= fx->descriptor->calibration->parameter_count || index >= 4u)
        return;
    parameter = &fx->descriptor->calibration->parameters[index];
    value = foundation_library_clamp_calibration_parameter(parameter, value);
    fx->calibration[index] = (uint8_t)value;
    if (index == 0u)
        fx->rad_bone.phase_mix = (uint8_t)value;
}

static inline void fm_library_fx_reset(FmLibraryFx *fx)
{
    if (!fx || !fx->descriptor || !fx->descriptor->reset)
        return;
    fx->descriptor->reset(&fx->rad_bone);
}

static inline void fm_library_fx_process(FmLibraryFx *fx, int32_t *lr,
                                          uint32_t frames)
{
    if (!fx || !fx->enabled || !fx->descriptor || !lr)
        return;
    for (uint32_t frame = 0u; frame < frames; ++frame) {
        int32_t left = lr[2u * frame];
        int32_t right = lr[2u * frame + 1u];
        fx->descriptor->process(&fx->rad_bone, &left, &right, 1u);
        lr[2u * frame] = left;
        lr[2u * frame + 1u] = right;
    }
}

#endif
