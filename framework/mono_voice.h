/* SPDX-License-Identifier: MPL-2.0 */
#ifndef FM1_FRAMEWORK_MONO_VOICE_H
#define FM1_FRAMEWORK_MONO_VOICE_H

#include <stdint.h>

typedef struct {
    uint8_t held[128];
    uint8_t velocity[128];
    uint8_t active;
    uint8_t gate;
    uint8_t note;
    uint8_t current_velocity;
    uint32_t envelope;
    uint32_t phase;
    uint32_t increment;
    uint8_t release;
} FmMonoVoice;

void fm_mono_voice_init(FmMonoVoice *voice);
void fm_mono_voice_panic(FmMonoVoice *voice);
void fm_mono_voice_note_on(FmMonoVoice *voice, uint8_t note,
                           uint8_t velocity);
void fm_mono_voice_note_off(FmMonoVoice *voice, uint8_t note);
uint32_t fm_mono_voice_is_active(const FmMonoVoice *voice);
uint8_t fm_mono_voice_current_note(const FmMonoVoice *voice);
void fm_mono_voice_set_release(FmMonoVoice *voice, uint8_t release);
void fm_mono_voice_render(FmMonoVoice *voice, int32_t *lr, uint32_t frames,
                          uint32_t level_q12);

#endif
