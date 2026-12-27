/* SPDX-License-Identifier: MPL-2.0 */
#include "framework/string_voice.h"

#include <limits.h>

/* Normalize a polyphonic mix by 1/sqrt(active voices).  Averaging by the
 * voice count keeps peaks conservative, but makes chords progressively
 * quieter because unrelated voices add by energy rather than amplitude. */
static const uint16_t voice_mix_gain_q15[FM_STRING_VOICE_COUNT + 1u] = {
    0u, 32768u, 23170u, 18919u, 16384u, 14654u, 13377u, 12385u,
    11585u, 10923u, 10362u, 9880u, 9459u, 9088u, 8758u, 8461u,
    8192u, 7947u, 7723u, 7517u, 7327u, 7151u, 6986u, 6833u,
    6689u, 6554u, 6426u, 6306u, 6193u, 6085u, 5983u, 5885u,
    5793u, 5704u, 5620u, 5539u, 5461u, 5387u, 5316u, 5247u,
    5181u, 5118u, 5056u, 4997u, 4940u, 4885u, 4831u, 4780u,
    4730u, 4681u
};

/* The player-facing DECAY control is a release time. Keep the mapping
 * integer-only for the FM-1 target: 250 ms at zero and 6 s at 127. */
static uint32_t string_release_step_q16(uint8_t release)
{
    uint32_t squared = (uint32_t)release * (uint32_t)release;
    uint32_t duration_ms = 250u + (squared * 5750u) / 16129u;
    uint32_t frames = (duration_ms * 441u + 9u) / 10u;
    uint32_t step = (65535u << 16) / frames;

    return step ? step : 1u;
}

/* Phase increments for C0 through B0 at 44.1 kHz. */
static const uint32_t semitone_increment[12] = {
    1592507u, 1687203u, 1787529u, 1893821u,
    2006434u, 2125742u, 2252146u, 2386065u,
    2527948u, 2678268u, 2837526u, 3006254u
};

static uint32_t note_phase_increment(uint8_t note)
{
    uint32_t octave = note / 12u;
    uint32_t increment = semitone_increment[note % 12u];

    if (octave >= 8u)
        return UINT32_MAX;
    if (increment > (UINT32_MAX >> octave))
        return UINT32_MAX;
    return increment << octave;
}

static int32_t oscillator_sample(uint32_t phase)
{
    return (int32_t)(phase >> 16) - 32768;
}

static uint32_t detuned_increment(uint32_t increment, int bank)
{
    if (bank == FM_STRING_BANK_WARM)
        return increment - (increment >> 8);
    if (bank == FM_STRING_BANK_SHIMMER)
        return increment + (increment >> 8);
    return increment;
}

static void voice_start(FmStringVoice *voice, uint8_t note,
                        uint8_t velocity, uint32_t age)
{
    uint32_t increment = note_phase_increment(note);

    voice->active = 1u;
    voice->gate = 1u;
    voice->note = note;
    voice->velocity = velocity ? velocity : 1u;
    voice->envelope = 0u;
    voice->age = age;
    voice->phase[0] = 0u;
        voice->phase[FM_STRING_BANK_CORE] = 0u;
        voice->phase[FM_STRING_BANK_WARM] = 0xF8000000u;
        voice->phase[FM_STRING_BANK_SHIMMER] = 0x08000000u;
    for (uint32_t bank = 0; bank < FM_STRING_BANK_COUNT; ++bank)
        voice->increment[bank] = detuned_increment(increment, (int)bank);
}

/* Keep the total bank level at Q15 unity while moving from a warm blend to a
 * bright shimmer blend. The center preserves the original 1/2, 1/4, 1/4
 * Core/Warm/Shimmer balance. */
static void string_bank_levels(uint8_t tone, uint16_t *levels)
{
    uint32_t position;

    if (tone < 64u) {
        position = tone;
        levels[FM_STRING_BANK_CORE] = (uint16_t)(21299u
            - (4915u * position) / 64u);
        levels[FM_STRING_BANK_WARM] = (uint16_t)(11469u
            - (3277u * position) / 64u);
        levels[FM_STRING_BANK_SHIMMER] = (uint16_t)((8192u * position)
                                                    / 64u);
    } else {
        position = tone - 64u;
        levels[FM_STRING_BANK_CORE] = (uint16_t)(16384u
            - (6554u * position) / 63u);
        levels[FM_STRING_BANK_WARM] = (uint16_t)(8192u
            - (4915u * position) / 63u);
        levels[FM_STRING_BANK_SHIMMER] = (uint16_t)(8192u
            + ((19661 - 8192) * position) / 63u);
    }
}

void fm_string_engine_init(FmStringEngine *engine)
{
    if (!engine)
        return;
    *engine = (FmStringEngine){0};
    engine->tone = 64u;
}

void fm_string_engine_panic(FmStringEngine *engine)
{
    fm_string_engine_init(engine);
}

void fm_string_engine_note_on(FmStringEngine *engine, uint8_t note,
                              uint8_t velocity)
{
    FmStringVoice *chosen = 0;
    uint32_t oldest = UINT32_MAX;

    if (!engine || note >= 128u)
        return;
    ++engine->age;
    for (uint32_t index = 0; index < FM_STRING_VOICE_COUNT; ++index) {
        FmStringVoice *voice = &engine->voices[index];
        if (voice->active && voice->note == note) {
            chosen = voice;
            break;
        }
        if (!voice->active) {
            chosen = voice;
            break;
        }
        if (voice->age < oldest) {
            oldest = voice->age;
            chosen = voice;
        }
    }
    voice_start(chosen, note, velocity, engine->age);
}

void fm_string_engine_note_off(FmStringEngine *engine, uint8_t note)
{
    if (!engine || note >= 128u)
        return;
    for (uint32_t index = 0; index < FM_STRING_VOICE_COUNT; ++index) {
        FmStringVoice *voice = &engine->voices[index];
        if (voice->active && voice->note == note)
            voice->gate = 0u;
    }
}

void fm_string_engine_set_tone(FmStringEngine *engine, uint8_t tone)
{
    if (engine)
        engine->tone = tone;
}

void fm_string_engine_set_release(FmStringEngine *engine, uint8_t release)
{
    if (engine)
        engine->release = release;
}

uint32_t fm_string_engine_active_voices(const FmStringEngine *engine)
{
    uint32_t count = 0u;

    if (!engine)
        return 0u;
    for (uint32_t index = 0; index < FM_STRING_VOICE_COUNT; ++index)
        count += engine->voices[index].active != 0u;
    return count;
}

void fm_string_engine_render(FmStringEngine *engine, int32_t *lr,
                             uint32_t frames, uint32_t master_q12)
{
    if (!engine || !lr)
        return;
    if (master_q12 > 4096u)
        master_q12 = 4096u;
    uint16_t bank_levels[FM_STRING_BANK_COUNT];
    string_bank_levels(engine->tone, bank_levels);
    uint32_t release_step = string_release_step_q16(engine->release);

    for (uint32_t frame = 0; frame < frames; ++frame) {
        int32_t sum = 0;
        uint32_t active = 0u;

        for (uint32_t index = 0; index < FM_STRING_VOICE_COUNT; ++index) {
            FmStringVoice *voice = &engine->voices[index];
            int32_t bank_sum = 0;
            int32_t sample;
            uint32_t amplitude;

            if (!voice->active)
                continue;
            if (voice->gate) {
                voice->envelope = voice->envelope > ((65535u << 16)
                                                      - (768u << 16))
                    ? (65535u << 16) : voice->envelope + (768u << 16);
            } else if (voice->envelope > release_step) {
                voice->envelope -= release_step;
            } else {
                voice->envelope = 0u;
                voice->active = 0u;
                continue;
            }
            for (uint32_t bank = 0; bank < FM_STRING_BANK_COUNT; ++bank) {
                bank_sum += (oscillator_sample(voice->phase[bank])
                             * (int32_t)bank_levels[bank]) >> 15;
                voice->phase[bank] += voice->increment[bank];
            }
            sample = bank_sum;
            amplitude = ((voice->envelope >> 16) * voice->velocity
                         + 8128u) / FM_STRING_VELOCITY_MAX;
            sample = (sample * (int32_t)amplitude) >> 16;
            sum += sample;
            ++active;
        }

        if (active)
            sum = (int32_t)(((int64_t)sum * voice_mix_gain_q15[active])
                            >> 15);
        sum = (sum * 3) / 4;
        /* Oscillator samples are Q0.16; FM-1 audio buffers use the signed
         * 24-bit working range. Promote before MAIN attenuation. */
        sum <<= 8;
        sum = (int32_t)(((int64_t)sum * master_q12) >> 12);
        if (sum > 8388607) {
            sum = 8388607;
            engine->output_clip = 1u;
        } else if (sum < -8388608) {
            sum = -8388608;
            engine->output_clip = 1u;
        }
        if (sum < 0 ? -sum > engine->output_peak : sum > engine->output_peak)
            engine->output_peak = sum < 0 ? -sum : sum;
        lr[2u * frame] = sum;
        lr[2u * frame + 1u] = sum;
    }
}
