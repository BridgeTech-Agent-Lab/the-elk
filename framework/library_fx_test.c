/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>

#include "framework/library_fx.h"

int main(void)
{
    FmLibraryFx fx;
    FmLibraryFxSlot *slot;
    FmCalibrationDescriptor calibration;
    FmCalibrationParameter calibration_parameters[FM_CALIBRATION_MAX_PARAMETERS];
    int32_t lr[256];
    int32_t direct_left[128];
    int32_t direct_right[128];
    FoundationLibraryRadBone direct_rad_bone;
    FoundationLibraryTremolo direct_tremolo;

    fm_library_fx_init(&fx, 48000u);
    slot = fm_library_fx_current(&fx);
    fm_library_fx_calibration_descriptor(
        &fx, &calibration, calibration_parameters,
        FM_CALIBRATION_MAX_PARAMETERS);
    assert(fm_calibration_page_count(&calibration) == 1u);
    assert(calibration.parameters[0].id != 0);
    assert(calibration.parameters[0].minimum == 0);
    assert(calibration.parameters[0].maximum == 127);
    assert(slot->descriptor == &foundation_library_rad_bone_effect);
    assert(slot->parameters[0] == 0u);
    assert(slot->parameters[1] == 32u);
    assert(slot->parameters[2] == 64u);
    assert(slot->parameters[3] == 0u);

    fm_library_fx_set_parameter(&fx, 0u, 127);
    fm_library_fx_set_parameter(&fx, 1u, 96);
    fm_library_fx_set_parameter(&fx, 2u, 0);
    fm_library_fx_set_parameter(&fx, 3u, 1);
    assert(slot->parameters[0] == 127u);
    assert(slot->parameters[1] == 96u);
    assert(slot->parameters[2] == 0u);
    assert(slot->parameters[3] == 1u);
    slot->enabled = 1u;

    for (uint32_t index = 0u; index < 256u; index += 2u) {
        lr[index] = 123456;
        lr[index + 1u] = -123456;
        direct_left[index / 2u] = lr[index];
        direct_right[index / 2u] = lr[index + 1u];
    }
    foundation_library_rad_bone_init(&direct_rad_bone, 48000u);
    direct_rad_bone.rate = 127u;
    direct_rad_bone.feedback = 96u;
    direct_rad_bone.shift = 0u;
    direct_rad_bone.mode = FOUNDATION_LIBRARY_RAD_BONE_MODE_MANUAL;
    fm_library_fx_process(&fx, lr, 128u);
    foundation_library_rad_bone_process(&direct_rad_bone, direct_left,
                                        direct_right, 128u);
    for (uint32_t index = 0u; index < 256u; ++index) {
        assert(lr[index] <= FOUNDATION_LIBRARY_AUDIO_MAX);
        assert(lr[index] >= -FOUNDATION_LIBRARY_AUDIO_MAX - 1);
        if ((index & 1u) == 0u)
            assert(lr[index] == direct_left[index / 2u]);
        else
            assert(lr[index] == direct_right[index / 2u]);
    }

    fm_library_fx_select(&fx, FM_LIBRARY_FX_SLOT_TREMOLO);
    fx.slots[FM_LIBRARY_FX_SLOT_RAD_BONE].enabled = 0u;
    slot = fm_library_fx_current(&fx);
    assert(slot->descriptor == &foundation_library_tremolo_effect);
    assert(slot->parameters[0] == 32u);
    assert(slot->parameters[1] == 64u);
    assert(slot->parameters[2] == 127u);
    assert(slot->parameters[3] == 0u);
    assert(slot->calibration[0] == 127u);
    fm_library_fx_set_parameter(&fx, 0u, 96);
    fm_library_fx_set_parameter(&fx, 1u, 100);
    fm_library_fx_set_parameter(&fx, 2u, 127);
    fm_library_fx_set_parameter(&fx, 3u, 1);
    fm_library_fx_set_calibration(&fx, 0u, 100);
    assert(slot->parameters[0] == 96u);
    assert(slot->parameters[1] == 100u);
    assert(slot->parameters[2] == 127u);
    assert(slot->parameters[3] == 1u);
    assert(slot->calibration[0] == 100u);
    assert(slot->state.tremolo.mix == 100u);
    slot->enabled = 1u;
    for (uint32_t index = 0u; index < 256u; index += 2u) {
        lr[index] = 123456;
        lr[index + 1u] = -123456;
        direct_left[index / 2u] = lr[index];
        direct_right[index / 2u] = lr[index + 1u];
    }
    foundation_library_tremolo_init(&direct_tremolo, 48000u);
    direct_tremolo.rate = 96u;
    direct_tremolo.depth = 100u;
    direct_tremolo.mix = 100u;
    direct_tremolo.mode = FOUNDATION_LIBRARY_TREMOLO_MODE_STEREO;
    fm_library_fx_process(&fx, lr, 128u);
    foundation_library_tremolo_process(&direct_tremolo, direct_left,
                                       direct_right, 128u);
    for (uint32_t index = 0u; index < 256u; ++index) {
        assert(lr[index] <= FOUNDATION_LIBRARY_AUDIO_MAX);
        assert(lr[index] >= -FOUNDATION_LIBRARY_AUDIO_MAX - 1);
        if ((index & 1u) == 0u)
            assert(lr[index] == direct_left[index / 2u]);
        else
            assert(lr[index] == direct_right[index / 2u]);
    }
    return 0;
}
