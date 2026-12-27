/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>

#include "framework/library_fx.h"

int main(void)
{
    FmLibraryFx fx;
    FmLibraryFxSlot *slot;
    int32_t lr[256];

    fm_library_fx_init(&fx, 48000u);
    slot = fm_library_fx_current(&fx);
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
    }
    fm_library_fx_process(&fx, lr, 128u);
    for (uint32_t index = 0u; index < 256u; ++index) {
        assert(lr[index] <= FOUNDATION_LIBRARY_AUDIO_MAX);
        assert(lr[index] >= -FOUNDATION_LIBRARY_AUDIO_MAX - 1);
    }

    fm_library_fx_select(&fx, FM_LIBRARY_FX_SLOT_TREMOLO);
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
    }
    fm_library_fx_process(&fx, lr, 128u);
    for (uint32_t index = 0u; index < 256u; ++index) {
        assert(lr[index] <= FOUNDATION_LIBRARY_AUDIO_MAX);
        assert(lr[index] >= -FOUNDATION_LIBRARY_AUDIO_MAX - 1);
    }
    return 0;
}
