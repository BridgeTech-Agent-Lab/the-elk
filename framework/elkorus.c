/* SPDX-License-Identifier: MPL-2.0 */
#include "framework/elkorus.h"

static const int16_t elkorus_sine_q15[64] = {
    0, 3212, 6393, 9512, 12539, 15446, 18204, 20787,
    23170, 25329, 27245, 28898, 30273, 31356, 32137, 32609,
    32767, 32609, 32137, 31356, 30273, 28898, 27245, 25329,
    23170, 20787, 18204, 15446, 12539, 9512, 6393, 3212,
    0, -3212, -6393, -9512, -12539, -15446, -18204, -20787,
    -23170, -25329, -27245, -28898, -30273, -31356, -32137, -32609,
    -32767, -32609, -32137, -31356, -30273, -28898, -27245, -25329,
    -23170, -20787, -18204, -15446, -12539, -9512, -6393, -3212
};

static int32_t elkorus_sine(uint32_t phase)
{
    return elkorus_sine_q15[phase >> 26];
}

static int32_t elkorus_delay_read(const int32_t *delay, uint32_t write,
                                  int32_t delay_q8)
{
    int32_t read_q8 = ((int32_t)write << 8) - delay_q8;
    uint32_t index;
    uint32_t fraction;
    uint32_t next;
    int32_t difference;

    while (read_q8 < 0)
        read_q8 += (int32_t)(FM_ELKORUS_DELAY_SAMPLES << 8);
    index = ((uint32_t)read_q8 >> 8)
        & (FM_ELKORUS_DELAY_SAMPLES - 1u);
    fraction = (uint32_t)read_q8 & 255u;
    next = (index + 1u) & (FM_ELKORUS_DELAY_SAMPLES - 1u);
    difference = delay[next] - delay[index];
    return delay[index]
        + (int32_t)(((int64_t)difference * fraction) >> 8);
}

static int32_t elkorus_clamp(int32_t sample)
{
    if (sample > 8388607)
        return 8388607;
    if (sample < -8388608)
        return -8388608;
    return sample;
}

void fm_elkorus_init(FmElkorus *effect)
{
    if (effect)
        *effect = (FmElkorus){0};
}

void fm_elkorus_process(FmElkorus *effect, int32_t *lr, uint32_t frames,
                        uint8_t mix)
{
    if (!effect || !lr)
        return;
    if (mix > 127u)
        mix = 127u;

    for (uint32_t frame = 0; frame < frames; ++frame) {
        const uint32_t phase_offset[3] = {
            0u, 0x55555555u, 0xAAAAAAAAu
        };
        int32_t input = (lr[2u * frame] + lr[2u * frame + 1u]) / 2;
        int32_t wet_left = 0;
        int32_t wet_right = 0;
        uint32_t target_mix = ((uint32_t)mix * 32768u + 63u) / 127u;
        uint32_t current_mix = effect->mix_q15;

        /* Move the wet/dry balance over a few samples so a K4 move cannot
         * create a discontinuity in the output waveform. */
        if (current_mix < target_mix) {
            current_mix += 256u;
            if (current_mix > target_mix)
                current_mix = target_mix;
        } else if (current_mix > target_mix) {
            if (current_mix > 256u
                && current_mix - 256u > target_mix)
                current_mix -= 256u;
            else
                current_mix = target_mix;
        }
        effect->mix_q15 = (uint16_t)current_mix;

        for (uint32_t line = 0; line < 3u; ++line) {
            uint32_t phase = phase_offset[line];
            int32_t modulation = (elkorus_sine(effect->low_phase + phase)
                + elkorus_sine(effect->high_phase + phase)) / 2;
            int32_t delay_q8 = (48 << 8)
                + ((modulation * (12 << 8)) >> 15);
            int32_t delayed = elkorus_delay_read(
                effect->delay[line], effect->write, delay_q8);

            effect->delay[line][effect->write] = input;
            if (line == 0u) {
                wet_left += delayed / 2;
                wet_right += delayed / 2;
            } else if (line == 1u) {
                wet_left += (delayed * 3) / 4;
                wet_right += delayed / 4;
            } else {
                wet_left += delayed / 4;
                wet_right += (delayed * 3) / 4;
            }
        }

        /* The three panned lines can sum to 1.5x in one output lane. Keep
         * the wet path at unity maximum before applying the mix control. */
        wet_left = (wet_left * 2) / 3;
        wet_right = (wet_right * 2) / 3;

        effect->write = (effect->write + 1u)
            & (FM_ELKORUS_DELAY_SAMPLES - 1u);
        effect->low_phase += 24348u;
        effect->high_phase += 243478u;
        lr[2u * frame] = elkorus_clamp(
            (int32_t)(((int64_t)input * (32768u - current_mix)
                + (int64_t)wet_left * current_mix) >> 15));
        lr[2u * frame + 1u] = elkorus_clamp(
            (int32_t)(((int64_t)input * (32768u - current_mix)
                + (int64_t)wet_right * current_mix) >> 15));
    }
}
