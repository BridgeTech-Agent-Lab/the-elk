/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>

#include "framework/library_fx.h"

int main(void)
{
    FmLibraryFx fx;
    int32_t lr[2] = {123456, -123456};

    fm_library_fx_init(&fx, 48000u);
    assert(fx.descriptor == &foundation_library_rad_bone_effect);
    assert(fx.parameters[0] == 64u);
    assert(fx.parameters[1] == 32u);
    assert(fx.parameters[2] == 64u);
    assert(fx.parameters[3] == 0u);
    fm_library_fx_process(&fx, lr, 1u);
    assert(lr[0] == 123456 && lr[1] == -123456);

    fm_library_fx_set_parameter(&fx, 0u, 127);
    fm_library_fx_set_parameter(&fx, 1u, 96);
    fm_library_fx_set_parameter(&fx, 2u, 0);
    fm_library_fx_set_parameter(&fx, 3u, 1);
    assert(fx.parameters[0] == 127u);
    assert(fx.parameters[1] == 96u);
    assert(fx.parameters[2] == 0u);
    assert(fx.parameters[3] == 1u);
    fx.enabled = 1u;
    fm_library_fx_process(&fx, lr, 1u);
    assert(lr[0] <= FOUNDATION_LIBRARY_AUDIO_MAX);
    assert(lr[0] >= -FOUNDATION_LIBRARY_AUDIO_MAX - 1);
    assert(lr[1] <= FOUNDATION_LIBRARY_AUDIO_MAX);
    assert(lr[1] >= -FOUNDATION_LIBRARY_AUDIO_MAX - 1);
    return 0;
}
