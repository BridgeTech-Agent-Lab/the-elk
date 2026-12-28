/* SPDX-License-Identifier: MPL-2.0 */
#ifndef FM1_FRAMEWORK_STRING_VOICE_H
#define FM1_FRAMEWORK_STRING_VOICE_H

#include <stdint.h>

enum {
    FM_STRING_VOICE_COUNT = 16u,
    FM_STRING_BANK_COUNT = 3u,
    FM_STRING_VELOCITY_MAX = 127u
};

enum {
    FM_STRING_BANK_CORE = 0u,
    FM_STRING_BANK_WARM = 1u,
    FM_STRING_BANK_SHIMMER = 2u
};

typedef struct {
    uint8_t active;
    uint8_t gate;
    uint8_t note;
    uint8_t velocity;
    uint32_t envelope;
    uint32_t age;
    uint32_t phase[FM_STRING_BANK_COUNT];
    uint32_t increment[FM_STRING_BANK_COUNT];
} FmStringVoice;

typedef struct {
    FmStringVoice voices[FM_STRING_VOICE_COUNT];
    uint32_t age;
    uint8_t tone;
    uint8_t release;
    int32_t output_peak;
    uint8_t output_clip;
} FmStringEngine;

void fm_string_engine_init(FmStringEngine *engine);
void fm_string_engine_panic(FmStringEngine *engine);
void fm_string_engine_note_on(FmStringEngine *engine, uint8_t note,
                              uint8_t velocity);
void fm_string_engine_note_off(FmStringEngine *engine, uint8_t note);
void fm_string_engine_set_tone(FmStringEngine *engine, uint8_t tone);
void fm_string_engine_set_release(FmStringEngine *engine, uint8_t release);
void fm_string_engine_render(FmStringEngine *engine, int32_t *lr,
                             uint32_t frames, uint32_t master_q12);
uint32_t fm_string_engine_active_voices(const FmStringEngine *engine);

#endif
