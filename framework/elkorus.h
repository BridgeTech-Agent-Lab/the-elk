/* SPDX-License-Identifier: MPL-2.0 */
#ifndef FM1_FRAMEWORK_ELKORUS_H
#define FM1_FRAMEWORK_ELKORUS_H

#include <stdint.h>

enum { FM_ELKORUS_DELAY_SAMPLES = 256u };

typedef struct {
    int32_t delay[3][FM_ELKORUS_DELAY_SAMPLES];
    int32_t eq_state[3];
    uint32_t write;
    uint32_t low_phase;
    uint32_t high_phase;
    uint8_t line_level[3];
    uint8_t line_pan[3];
    uint8_t line_eq[3];
} FmElkorus;

void fm_elkorus_init(FmElkorus *effect);
void fm_elkorus_set_line(FmElkorus *effect, uint8_t line, uint8_t level,
                         uint8_t pan, uint8_t eq2);
void fm_elkorus_process(FmElkorus *effect, int32_t *lr, uint32_t frames,
                        uint8_t gain, uint8_t phase_180,
                        uint8_t high_rate, uint8_t high_level,
                        uint8_t low_rate, uint8_t low_level);

#endif
