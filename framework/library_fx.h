/* SPDX-License-Identifier: MPL-2.0 */
#ifndef FM1_FRAMEWORK_LIBRARY_FX_H
#define FM1_FRAMEWORK_LIBRARY_FX_H

#include <stdint.h>

#include "calibration.h"
#include "foundation_library/rad_bone.h"
#include "foundation_library/tremolo.h"

/* The product owns slot state and presentation. Foundation Library owns the
 * effect models and their metadata. Every reusable effect enters The Elk
 * through this same adapter; product DSP remains separate. */
enum {
    FM_LIBRARY_FX_SLOT_RAD_BONE = 0u,
    FM_LIBRARY_FX_SLOT_TREMOLO = 1u,
    FM_LIBRARY_FX_SLOT_COUNT = 2u,
    /* APP_BLOCK is 256 frames. Library effects receive planar blocks, while
     * The Elk's product audio buffer is interleaved stereo. Keep the adapter
     * scratch bounded to the target callback block and split larger callers. */
    FM_LIBRARY_FX_BLOCK_SIZE = 256u,
};

typedef union {
    FoundationLibraryRadBone rad_bone;
    FoundationLibraryTremolo tremolo;
} FmLibraryFxState;

typedef struct {
    const FoundationLibraryEffect *descriptor;
    FmLibraryFxState state;
    uint8_t parameters[4];
    uint8_t calibration[4];
    uint8_t enabled;
} FmLibraryFxSlot;

typedef struct {
    FmLibraryFxSlot slots[FM_LIBRARY_FX_SLOT_COUNT];
    uint8_t selected;
    int32_t scratch_left[FM_LIBRARY_FX_BLOCK_SIZE];
    int32_t scratch_right[FM_LIBRARY_FX_BLOCK_SIZE];
} FmLibraryFx;

static inline FmLibraryFxSlot *fm_library_fx_current(FmLibraryFx *fx)
{
    if (!fx)
        return 0;
    return &fx->slots[fx->selected < FM_LIBRARY_FX_SLOT_COUNT
        ? fx->selected : 0u];
}

static inline const FmLibraryFxSlot *fm_library_fx_current_const(
    const FmLibraryFx *fx)
{
    if (!fx)
        return 0;
    return &fx->slots[fx->selected < FM_LIBRARY_FX_SLOT_COUNT
        ? fx->selected : 0u];
}

/* Adapt the selected Foundation Library calibration metadata to the shared
 * Foundation page contract. The product continues to own the stored values;
 * this helper only translates the descriptor shape used by the Library. */
static inline const FmCalibrationDescriptor *
fm_library_fx_calibration_descriptor(
    const FmLibraryFx *fx, FmCalibrationDescriptor *descriptor,
    FmCalibrationParameter *parameters, uint8_t capacity)
{
    const FmLibraryFxSlot *slot = fm_library_fx_current_const(fx);
    const FoundationLibraryCalibrationDescriptor *source;
    uint8_t count;

    if (!descriptor || !parameters || !capacity) {
        if (descriptor)
            *descriptor = (FmCalibrationDescriptor){0};
        return descriptor;
    }
    *descriptor = (FmCalibrationDescriptor){0};
    if (!slot || !slot->descriptor || !(source = slot->descriptor->calibration))
        return descriptor;
    count = source->parameter_count;
    if (count > capacity)
        count = capacity;
    if (count > FM_CALIBRATION_MAX_PARAMETERS)
        count = FM_CALIBRATION_MAX_PARAMETERS;
    for (uint8_t index = 0u; index < count; ++index) {
        const FoundationLibraryCalibrationParameter *parameter =
            &source->parameters[index];
        parameters[index] = (FmCalibrationParameter){
            parameter->id, parameter->name, parameter->unit,
            parameter->minimum, parameter->maximum, parameter->initial
        };
    }
    descriptor->parameter_count = count;
    descriptor->parameters = parameters;
    return descriptor;
}

static inline void fm_library_fx_init_slot(
    FmLibraryFxSlot *slot, const FoundationLibraryEffect *descriptor,
    uint32_t sample_rate)
{
    if (!slot || !descriptor)
        return;
    *slot = (FmLibraryFxSlot){0};
    slot->descriptor = descriptor;
    descriptor->init(&slot->state, sample_rate);
    for (uint32_t index = 0u;
         index < descriptor->parameter_count && index < 4u; ++index)
        slot->parameters[index] =
            (uint8_t)descriptor->parameters[index].initial;
    if (descriptor->calibration) {
        for (uint32_t index = 0u;
             index < descriptor->calibration->parameter_count
                 && index < 4u; ++index)
            slot->calibration[index] = (uint8_t)descriptor->calibration
                ->parameters[index].initial;
    }
    slot->enabled = 0u;
}

static inline void fm_library_fx_init(FmLibraryFx *fx, uint32_t sample_rate)
{
    if (!fx)
        return;
    *fx = (FmLibraryFx){0};
    fm_library_fx_init_slot(&fx->slots[FM_LIBRARY_FX_SLOT_RAD_BONE],
                            &foundation_library_rad_bone_effect,
                            sample_rate);
    /* The Elk's calibrated player default starts Rad Bone at its slowest
     * visible RATE; the shared Library descriptor default remains unchanged. */
    fx->slots[FM_LIBRARY_FX_SLOT_RAD_BONE].parameters[
        FOUNDATION_LIBRARY_RAD_BONE_PARAM_RATE] = 0u;
    fx->slots[FM_LIBRARY_FX_SLOT_RAD_BONE].state.rad_bone.rate = 0u;
    fm_library_fx_init_slot(&fx->slots[FM_LIBRARY_FX_SLOT_TREMOLO],
                            &foundation_library_tremolo_effect,
                            sample_rate);
    fx->selected = FM_LIBRARY_FX_SLOT_RAD_BONE;
}

static inline void fm_library_fx_select(FmLibraryFx *fx, uint8_t slot)
{
    if (fx && slot < FM_LIBRARY_FX_SLOT_COUNT)
        fx->selected = slot;
}

static inline void fm_library_fx_set_parameter(FmLibraryFx *fx,
                                                uint8_t index,
                                                int32_t value)
{
    FmLibraryFxSlot *slot = fm_library_fx_current(fx);
    const FoundationLibraryParameter *parameter;

    if (!slot || !slot->descriptor
        || index >= slot->descriptor->parameter_count || index >= 4u)
        return;
    parameter = &slot->descriptor->parameters[index];
    value = foundation_library_clamp_parameter(parameter, value);
    slot->parameters[index] = (uint8_t)value;
    if (slot->descriptor == &foundation_library_rad_bone_effect) {
        switch (index) {
        case FOUNDATION_LIBRARY_RAD_BONE_PARAM_RATE:
            slot->state.rad_bone.rate = (uint8_t)value;
            break;
        case FOUNDATION_LIBRARY_RAD_BONE_PARAM_FEEDBACK:
            slot->state.rad_bone.feedback = (uint8_t)value;
            break;
        case FOUNDATION_LIBRARY_RAD_BONE_PARAM_SHIFT:
            slot->state.rad_bone.shift = (uint8_t)value;
            break;
        case FOUNDATION_LIBRARY_RAD_BONE_PARAM_MODE:
            slot->state.rad_bone.mode = (uint8_t)value;
            break;
        default:
            break;
        }
    } else if (slot->descriptor == &foundation_library_tremolo_effect) {
        switch (index) {
        case FOUNDATION_LIBRARY_TREMOLO_PARAM_RATE:
            slot->state.tremolo.rate = (uint8_t)value;
            break;
        case FOUNDATION_LIBRARY_TREMOLO_PARAM_DEPTH:
            slot->state.tremolo.depth = (uint8_t)value;
            break;
        case FOUNDATION_LIBRARY_TREMOLO_PARAM_MIX:
            slot->state.tremolo.mix = (uint8_t)value;
            break;
        case FOUNDATION_LIBRARY_TREMOLO_PARAM_MODE:
            slot->state.tremolo.mode = (uint8_t)value;
            break;
        default:
            break;
        }
    }
}

static inline void fm_library_fx_set_calibration(FmLibraryFx *fx,
                                                  uint8_t index,
                                                  int32_t value)
{
    FmLibraryFxSlot *slot = fm_library_fx_current(fx);
    const FoundationLibraryCalibrationParameter *parameter;

    if (!slot || !slot->descriptor || !slot->descriptor->calibration
        || index >= slot->descriptor->calibration->parameter_count
        || index >= 4u)
        return;
    parameter = &slot->descriptor->calibration->parameters[index];
    value = foundation_library_clamp_calibration_parameter(parameter, value);
    slot->calibration[index] = (uint8_t)value;
    if (slot->descriptor == &foundation_library_rad_bone_effect && index == 0u)
        slot->state.rad_bone.phase_mix = (uint8_t)value;
    else if (slot->descriptor == &foundation_library_tremolo_effect
             && index == 0u)
        slot->state.tremolo.mix = (uint8_t)value;
}

static inline void fm_library_fx_reset(FmLibraryFx *fx)
{
    FmLibraryFxSlot *slot = fm_library_fx_current(fx);

    if (slot && slot->descriptor && slot->descriptor->reset)
        slot->descriptor->reset(&slot->state);
}

static inline void fm_library_fx_process(FmLibraryFx *fx, int32_t *lr,
                                          uint32_t frames)
{
    if (!fx || !lr)
        return;
    for (uint32_t slot_index = 0u;
         slot_index < FM_LIBRARY_FX_SLOT_COUNT; ++slot_index) {
        FmLibraryFxSlot *slot = &fx->slots[slot_index];
        if (!slot->enabled || !slot->descriptor || !slot->descriptor->process)
            continue;
        for (uint32_t offset = 0u; offset < frames;) {
            uint32_t count = frames - offset;
            if (count > FM_LIBRARY_FX_BLOCK_SIZE)
                count = FM_LIBRARY_FX_BLOCK_SIZE;
            for (uint32_t frame = 0u; frame < count; ++frame) {
                fx->scratch_left[frame] = lr[2u * (offset + frame)];
                fx->scratch_right[frame] =
                    lr[2u * (offset + frame) + 1u];
            }
            slot->descriptor->process(&slot->state, fx->scratch_left,
                                      fx->scratch_right, count);
            for (uint32_t frame = 0u; frame < count; ++frame) {
                lr[2u * (offset + frame)] = fx->scratch_left[frame];
                lr[2u * (offset + frame) + 1u] =
                    fx->scratch_right[frame];
            }
            offset += count;
        }
    }
}

#endif
