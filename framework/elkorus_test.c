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
    int32_t phase_120[2u * 512u];
    int32_t stereo[2u * 512u];
    int32_t mono[2u * 512u];
    int32_t lfo_low[2u * 512u];
    int32_t lfo_high[2u * 512u];
    int32_t line_default[2u * 512u];
    int32_t line_muted[2u * 512u];
    uint32_t line_difference = 0u;
    uint32_t stereo_difference = 0u;

    for (uint32_t frame = 0; frame < 512u; ++frame) {
        block[2u * frame] = (int32_t)((frame * 7919u) & 0x1FFFFFu)
            - 0x100000;
        block[2u * frame + 1u] = block[2u * frame];
    }
    fm_elkorus_init(&effect);
    fm_elkorus_process(&effect, block, 512u, 0u, 0u, 10u, 32u, 0u, 64u);
    for (uint32_t index = 0; index < 2u * 512u; ++index)
        CHECK(block[index] == 0);

    for (uint32_t frame = 0; frame < 512u; ++frame) {
        block[2u * frame] = (int32_t)((frame * 7919u) & 0x1FFFFFu)
            - 0x100000;
        block[2u * frame + 1u] = block[2u * frame];
    }
    fm_elkorus_init(&effect);
    fm_elkorus_process(&effect, block, 512u, 64u, 0u, 10u, 32u, 0u, 64u);
    for (uint32_t index = 0; index < 2u * 512u; ++index)
        phase_120[index] = block[index];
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

    for (uint32_t frame = 0; frame < 512u; ++frame) {
        block[2u * frame] = (int32_t)((frame * 7919u) & 0x1FFFFFu)
            - 0x100000;
        block[2u * frame + 1u] = block[2u * frame];
    }
    fm_elkorus_init(&effect);
    fm_elkorus_process(&effect, block, 512u, 64u, 1u, 10u, 32u, 0u, 64u);
    stereo_difference = 0u;
    for (uint32_t index = 0; index < 2u * 512u; ++index) {
        int32_t difference = block[index] - phase_120[index];
        stereo_difference += (uint32_t)(difference < 0 ? -difference
                                                        : difference);
    }
    CHECK(stereo_difference > 100000u);

    for (uint32_t frame = 0; frame < 512u; ++frame) {
        int32_t sample = (int32_t)((frame * 7919u) & 0x1FFFFFu)
            - 0x100000;
        stereo[2u * frame] = sample;
        stereo[2u * frame + 1u] = -sample;
        mono[2u * frame] = 0;
        mono[2u * frame + 1u] = 0;
    }
    fm_elkorus_init(&effect);
    fm_elkorus_process(&effect, stereo, 512u, 64u, 0u, 10u, 32u, 0u, 64u);
    fm_elkorus_init(&effect);
    fm_elkorus_process(&effect, mono, 512u, 64u, 0u, 10u, 32u, 0u, 64u);
    stereo_difference = 0u;
    for (uint32_t index = 0; index < 2u * 512u; ++index) {
        int32_t difference = stereo[index] - mono[index];
        stereo_difference += (uint32_t)(difference < 0 ? -difference
                                                        : difference);
    }
    CHECK(stereo_difference > 100000u);

    for (uint32_t frame = 0; frame < 512u; ++frame) {
        block[2u * frame] = (int32_t)((frame * 7919u) & 0x1FFFFFu)
            - 0x100000;
        block[2u * frame + 1u] = block[2u * frame];
    }
    fm_elkorus_init(&effect);
    fm_elkorus_process(&effect, block, 512u, 64u, 0u, 0u, 0u, 0u, 127u);
    for (uint32_t index = 0; index < 2u * 512u; ++index)
        lfo_low[index] = block[index];
    for (uint32_t frame = 0; frame < 512u; ++frame) {
        block[2u * frame] = (int32_t)((frame * 7919u) & 0x1FFFFFu)
            - 0x100000;
        block[2u * frame + 1u] = block[2u * frame];
    }
    fm_elkorus_init(&effect);
    fm_elkorus_process(&effect, block, 512u, 64u, 0u, 127u, 0u, 0u, 0u);
    for (uint32_t index = 0; index < 2u * 512u; ++index)
        lfo_high[index] = block[index];
    stereo_difference = 0u;
    for (uint32_t index = 0; index < 2u * 512u; ++index) {
        int32_t difference = lfo_high[index] - lfo_low[index];
        stereo_difference += (uint32_t)(difference < 0 ? -difference
                                                        : difference);
    }
    CHECK(stereo_difference > 100000u);

    for (uint32_t frame = 0; frame < 512u; ++frame) {
        block[2u * frame] = (int32_t)((frame * 7919u) & 0x1FFFFFu)
            - 0x100000;
        block[2u * frame + 1u] = block[2u * frame];
    }
    fm_elkorus_init(&effect);
    fm_elkorus_process(&effect, block, 512u, 64u, 0u, 10u, 32u, 0u, 64u);
    for (uint32_t index = 0; index < 2u * 512u; ++index)
        line_default[index] = block[index];
    for (uint32_t frame = 0; frame < 512u; ++frame) {
        block[2u * frame] = (int32_t)((frame * 7919u) & 0x1FFFFFu)
            - 0x100000;
        block[2u * frame + 1u] = block[2u * frame];
    }
    fm_elkorus_init(&effect);
    fm_elkorus_set_line(&effect, 0u, 0u, 64u, 0u);
    fm_elkorus_process(&effect, block, 512u, 64u, 0u, 10u, 32u, 0u, 64u);
    for (uint32_t index = 0; index < 2u * 512u; ++index) {
        line_muted[index] = block[index];
        int32_t difference = line_default[index] - line_muted[index];
        if (difference < 0)
            difference = -difference;
        line_difference += (uint32_t)difference;
    }
    CHECK(line_difference > 100000u);

    fm_elkorus_init(&effect);
    fm_elkorus_set_line(&effect, 0u, 127u, 0u, 0u);
    fm_elkorus_process(&effect, block, 512u, 64u, 0u, 10u, 32u, 0u, 64u);
    CHECK(effect.line_pan[0] == 0u);
    fm_elkorus_set_line(&effect, 0u, 127u, 127u, 1u);
    CHECK(effect.line_pan[0] == 127u);
    CHECK(effect.line_eq[0] == 1u);
    return 0;
}
