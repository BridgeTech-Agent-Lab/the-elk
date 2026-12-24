/* SPDX-License-Identifier: MPL-2.0 */
#include <stdio.h>

#include "framework/elkorus.c"

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "FAIL: %s\n", #condition); \
        return 1; \
    } \
} while (0)

int main(void)
{
    FmElkorus effect;
    int32_t block[2u * 512u];
    int32_t bypass[2u * 512u];
    uint32_t stereo_difference = 0u;

    for (uint32_t frame = 0; frame < 512u; ++frame) {
        block[2u * frame] = (int32_t)((frame * 7919u) & 0x1FFFFFu)
            - 0x100000;
        block[2u * frame + 1u] = block[2u * frame];
        bypass[2u * frame] = block[2u * frame];
        bypass[2u * frame + 1u] = block[2u * frame + 1u];
    }
    fm_elkorus_init(&effect);
    fm_elkorus_process(&effect, block, 512u, 0u);
    for (uint32_t index = 0; index < 2u * 512u; ++index)
        CHECK(block[index] == bypass[index]);

    fm_elkorus_init(&effect);
    fm_elkorus_process(&effect, block, 512u, 127u);
    for (uint32_t frame = 256u; frame < 512u; ++frame) {
        int32_t difference = block[2u * frame] - block[2u * frame + 1u];
        stereo_difference += (uint32_t)(difference < 0 ? -difference
                                                        : difference);
        CHECK(block[2u * frame] <= 8388607);
        CHECK(block[2u * frame] >= -8388608);
        CHECK(block[2u * frame + 1u] <= 8388607);
        CHECK(block[2u * frame + 1u] >= -8388608);
    }
    CHECK(stereo_difference > 100000u);
    return 0;
}
