/* SPDX-License-Identifier: MPL-2.0 */
#include "framework/mono_voice.h"

#include <limits.h>

/* Phase increments for C0 through B0 at 44.1 kHz. */
static const uint32_t mono_semitone_increment[12] = {
    1592507u, 1687203u, 1787529u, 1893821u,
    2006434u, 2125742u, 2252146u, 2386065u,
    2527948u, 2678268u, 2837526u, 3006254u
};

/* Bass/Perc shares HOME DECAY with the strings, but stays tight: 25 ms at
 * zero and 700 ms at 127, matching the intended percussive character. */
static uint32_t mono_release_step_q16(uint8_t release)
{
    uint32_t squared = (uint32_t)release * (uint32_t)release;
    uint32_t duration_ms = 25u + (squared * 675u) / 16129u;
    uint32_t frames = (duration_ms * 441u + 9u) / 10u;
    uint32_t step = (65535u << 16) / frames;

    return step ? step : 1u;
}

static uint32_t mono_note_phase_increment(uint8_t note)
{
    uint32_t octave = note / 12u;
    uint32_t increment = mono_semitone_increment[note % 12u];

    if (octave >= 8u)
        return UINT32_MAX;
    if (increment > (UINT32_MAX >> octave))
        return UINT32_MAX;
    return increment << octave;
}

static int lowest_held_note(const FmMonoVoice *voice)
{
    for (uint32_t note = 0; note < 128u; ++note) {
        if (voice->held[note])
            return (int)note;
    }
    return -1;
}

static void mono_voice_start(FmMonoVoice *voice, uint8_t note)
{
    voice->active = 1u;
    voice->gate = 1u;
    voice->note = note;
    voice->current_velocity = voice->velocity[note]
        ? voice->velocity[note] : 1u;
    voice->envelope = 0u;
    voice->phase = 0u;
    voice->increment = mono_note_phase_increment(note);
}

void fm_mono_voice_init(FmMonoVoice *voice)
{
    if (voice)
        *voice = (FmMonoVoice){0};
}

void fm_mono_voice_panic(FmMonoVoice *voice)
{
    fm_mono_voice_init(voice);
}

void fm_mono_voice_note_on(FmMonoVoice *voice, uint8_t note,
                           uint8_t velocity)
{
    int selected;

    if (!voice || note >= 128u)
        return;
    voice->held[note] = 1u;
    voice->velocity[note] = velocity ? velocity : 1u;
    selected = lowest_held_note(voice);
    if (!voice->active || selected < (int)voice->note)
        mono_voice_start(voice, (uint8_t)selected);
}

void fm_mono_voice_note_off(FmMonoVoice *voice, uint8_t note)
{
    int selected;

    if (!voice || note >= 128u)
        return;
    voice->held[note] = 0u;
    if (!voice->active || note != voice->note)
        return;
    selected = lowest_held_note(voice);
    if (selected < 0) {
        voice->gate = 0u;
        return;
    }
    mono_voice_start(voice, (uint8_t)selected);
}

uint32_t fm_mono_voice_is_active(const FmMonoVoice *voice)
{
    return voice && voice->active != 0u;
}

uint8_t fm_mono_voice_current_note(const FmMonoVoice *voice)
{
    return voice ? voice->note : 0u;
}

void fm_mono_voice_set_release(FmMonoVoice *voice, uint8_t release)
{
    if (voice)
        voice->release = release;
}

void fm_mono_voice_render(FmMonoVoice *voice, int32_t *lr, uint32_t frames,
                          uint32_t level_q12)
{
    if (!voice || !lr)
        return;
    if (level_q12 > 4096u)
        level_q12 = 4096u;
    uint32_t release_step = mono_release_step_q16(voice->release);

    for (uint32_t frame = 0; frame < frames; ++frame) {
        int32_t sample;
        uint32_t amplitude;

        if (!voice->active)
            continue;
        if (voice->gate) {
            voice->envelope = voice->envelope > ((65535u << 16)
                                                  - (1024u << 16))
                ? (65535u << 16) : voice->envelope + (1024u << 16);
        } else if (voice->envelope > release_step) {
            voice->envelope -= release_step;
        } else {
            voice->envelope = 0u;
            voice->active = 0u;
            continue;
        }
        sample = (int32_t)(voice->phase >> 16) - 32768;
        voice->phase += voice->increment;
        amplitude = ((voice->envelope >> 16) * voice->current_velocity
                     + 8128u) / 127u;
        sample = (sample * (int32_t)amplitude) >> 16;
        sample = (sample * 3) / 4;
        sample <<= 8;
        sample = (int32_t)(((int64_t)sample * level_q12) >> 12);
        lr[2u * frame] += sample;
        lr[2u * frame + 1u] += sample;
    }
}
