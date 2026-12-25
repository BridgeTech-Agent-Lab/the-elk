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

static uint32_t elkorus_rate_increment(uint8_t rate, uint32_t minimum,
                                       uint32_t maximum)
{
    return minimum + ((uint32_t)rate * (maximum - minimum)) / 127u;
}

void fm_elkorus_init(FmElkorus *effect)
{
    if (effect)
        *effect = (FmElkorus){0};
}

void fm_elkorus_process(FmElkorus *effect, int32_t *lr, uint32_t frames,
                        uint8_t gain, uint8_t phase_180,
                        uint8_t high_rate, uint8_t high_level,
                        uint8_t low_rate, uint8_t low_level)
{
    if (!effect || !lr)
        return;
    if (gain > 127u)
        gain = 127u;
    phase_180 = phase_180 ? 1u : 0u;
    uint32_t gain_q12 = ((uint32_t)gain * 8192u + 63u) / 127u;
    uint32_t high_increment = elkorus_rate_increment(
        high_rate, 101000u, 2058000u);
    uint32_t low_increment = elkorus_rate_increment(
        low_rate, 26800u, 572000u);

    for (uint32_t frame = 0; frame < frames; ++frame) {
        const uint32_t phase_offset[3] = {
            0u, phase_180 ? 0x80000000u : 0x55555555u,
            phase_180 ? 0x80000000u : 0xAAAAAAAAu
        };
        int32_t input_left = lr[2u * frame];
        int32_t input_right = lr[2u * frame + 1u];
        int32_t wet_left = 0;
        int32_t wet_right = 0;

        for (uint32_t line = 0; line < 3u; ++line) {
            uint32_t phase = phase_offset[line];
            int32_t routed_input = line == 0u ? input_left
                : line == 1u ? (input_left + input_right) / 2
                              : input_right;
            routed_input = (int32_t)(((int64_t)routed_input * gain_q12)
                                     >> 12);
            int32_t low_modulation = elkorus_sine(effect->low_phase + phase);
            int32_t high_modulation = elkorus_sine(effect->high_phase + phase);
            int32_t modulation = (low_modulation * (int32_t)low_level
                                  + high_modulation * (int32_t)high_level)
                / 127;
            if (modulation > 32767)
                modulation = 32767;
            if (modulation < -32767)
                modulation = -32767;
            int32_t delay_q8 = (48 << 8)
                + ((modulation * (12 << 8)) >> 15);
            int32_t delayed = elkorus_delay_read(
                effect->delay[line], effect->write, delay_q8);

            effect->delay[line][effect->write] = routed_input;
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
         * the full-wet path at unity maximum before returning it. */
        wet_left = (wet_left * 2) / 3;
        wet_right = (wet_right * 2) / 3;

        effect->write = (effect->write + 1u)
            & (FM_ELKORUS_DELAY_SAMPLES - 1u);
        effect->low_phase += low_increment;
        effect->high_phase += high_increment;
        lr[2u * frame] = elkorus_clamp(wet_left);
        lr[2u * frame + 1u] = elkorus_clamp(wet_right);
    }
}
