/* SPDX-License-Identifier: MPL-2.0 */
#include "app.h"

#include "build_id.h"
#include "identity.h"
#include "version.h"
#include "framework/arp.h"
#include "framework/calibration.h"
#include "framework/dev.h"
#include "framework/display.h"
#include "framework/encoder.h"
#include "framework/gesture.h"
#include "framework/instrument.c"
#include "framework/input.h"
#include "framework/led.h"
#include "framework/elkorus.c"
#include "framework/library_fx.h"
#include "framework/mono_voice.c"
#include "framework/note.h"
#include "framework/output.h"
#include "framework/render.h"
#include "framework/string_voice.c"
#include "framework/touch.h"
#include "ui/elk_credits_elk_assets.h"
#include "ui/elk_credits_ocean_assets.h"
#include "ui/howlin_elk_audio.h"
#include "ui/howlin_elk_assets.h"
#include "ui/the_elk_splash_assets.h"

static FmDevState starter_dev_state;
static FmDisplayState starter_display;
static FmGestureRouter starter_gestures;
static FmLedFrame starter_leds;
static FmInputPump starter_input;
static FmNoteTracker starter_notes;
static FmArpeggiator starter_arpeggiator;
static FmStringEngine string_engine;
static FmMonoVoice bass_voice;
static FmElkorus ensemble;
static FmLibraryFx library_fx;
static FmMainOutput main_output;
static int32_t starter_output_peak;
static uint8_t starter_output_clip;
static uint8_t starter_boot_sampled;
static uint8_t starter_dev;
static uint8_t starter_credits;
static uint8_t starter_edit;
static uint8_t starter_glo;
static uint8_t starter_glo_page;
static uint8_t starter_midi_channel_slot;
static uint8_t starter_fx;
static uint8_t starter_fx_page;
static FmCalibrationState starter_library_fx_calibration;
static FmCalibrationDescriptor starter_library_fx_calibration_descriptor;
static FmCalibrationParameter starter_library_fx_calibration_parameters[
    FM_CALIBRATION_MAX_PARAMETERS];
/* HOME family page 0 is The Elk; pages 1-5 are Stagline. */
static uint8_t starter_home_page;
static uint8_t starter_howlin_active;
static uint8_t starter_howlin_phase;
static uint8_t starter_howlin_frame;
static uint32_t starter_howlin_next_ms;
static uint8_t starter_howlin_audio_active;
static uint8_t starter_howlin_audio_clip;
static uint32_t starter_howlin_audio_position;
static uint32_t starter_howlin_background_only_until_ms;
static uint8_t starter_arp_enabled;
static uint8_t starter_arp_velocity;
static int starter_arp_output_note;
static uint32_t starter_arp_last_ms;
static uint8_t starter_fingerbot;
static uint8_t starter_seq;
static int starter_fingerbot_root;
static uint8_t starter_fingerbot_velocity;
static uint8_t starter_fingerbot_chord;
static uint8_t starter_fingerbot_spread;
static uint8_t starter_fingerbot_notes[22];
static uint8_t starter_fingerbot_note_count;
static uint32_t starter_fingerbot_arp_played_mask;
static uint8_t starter_controls[4] = {127u, 48u, 64u, 32u};
static uint8_t starter_ensemble_gain = 64u;
static uint8_t starter_ensemble_phase;
static uint8_t starter_ensemble_high_rate = 10u;
static uint8_t starter_ensemble_high_level = 32u;
static uint8_t starter_ensemble_low_rate;
static uint8_t starter_ensemble_low_level = 64u;
/* Current calibrated Stagline defaults. */
static uint8_t starter_ensemble_line1_level = 64u;
static uint8_t starter_ensemble_line1_pan = 7u;
static uint8_t starter_ensemble_line1_eq;
static uint8_t starter_ensemble_line2_level = 97u;
static uint8_t starter_ensemble_line2_pan = 64u;
static uint8_t starter_ensemble_line2_eq;
static uint8_t starter_ensemble_line3_level = 86u;
static uint8_t starter_ensemble_line3_pan = 121u;
static uint8_t starter_ensemble_line3_eq;
static FmEncoderAcceleration starter_encoder_acceleration[NE];

enum {
    THE_ELK_FINGERBOT_CHORD_COUNT = 32u,
    THE_ELK_FINGERBOT_MAX_NOTES = FM_STRING_VOICE_COUNT,
    THE_ELK_FINGERBOT_SPREAD_MIN = 1u,
    THE_ELK_FINGERBOT_SPREAD_MAX = 16u
};

typedef struct {
    const char *label;
    uint8_t note_count;
    int8_t intervals[7];
} StarterFingerbotChord;

static const StarterFingerbotChord starter_fingerbot_chords[
    THE_ELK_FINGERBOT_CHORD_COUNT] = {
    {"Maj", 3u, {0, 4, 7}},
    {"6", 4u, {0, 4, 7, 9}},
    {"7", 4u, {0, 4, 7, 10}},
    {"Maj7", 4u, {0, 4, 7, 11}},
    {"9", 5u, {0, 4, 7, 10, 14}},
    {"Maj9", 5u, {0, 4, 7, 11, 14}},
    {"Maj11", 6u, {0, 4, 7, 11, 14, 17}},
    {"Maj13", 7u, {0, 4, 7, 11, 14, 17, 21}},
    {"m", 3u, {0, 3, 7}},
    {"m6", 4u, {0, 3, 7, 9}},
    {"m7", 4u, {0, 3, 7, 10}},
    {"mMaj7", 4u, {0, 3, 7, 11}},
    {"m7b5", 4u, {0, 3, 6, 10}},
    {"m9", 5u, {0, 3, 7, 10, 14}},
    {"m11", 6u, {0, 3, 7, 10, 14, 17}},
    {"m13", 7u, {0, 3, 7, 10, 14, 17, 21}},
    {"dim", 3u, {0, 3, 6}},
    {"dim7", 4u, {0, 3, 6, 9}},
    {"7b5", 4u, {0, 4, 6, 10}},
    {"7b9", 5u, {0, 4, 7, 10, 13}},
    {"sus2", 3u, {0, 2, 7}},
    {"sus4", 3u, {0, 5, 7}},
    {"7sus2", 4u, {0, 2, 7, 10}},
    {"7sus4", 4u, {0, 5, 7, 10}},
    {"aug", 3u, {0, 4, 8}},
    {"aug7", 4u, {0, 4, 8, 11}},
    {"7#5", 4u, {0, 4, 8, 10}},
    {"7#9", 5u, {0, 4, 7, 10, 15}},
    {"3tone", 3u, {0, 4, 10}},
    {"3tone+9", 4u, {0, 4, 10, 14}},
    {"6/9", 5u, {0, 4, 7, 9, 14}},
    {"9sus4", 5u, {0, 5, 7, 10, 14}}
};

static void starter_fingerbot_set_enabled(uint8_t enabled);

static uint8_t starter_fingerbot_target_count(
    const StarterFingerbotChord *chord)
{
    uint32_t target_count;
    uint32_t spread;

    if (!chord)
        return 0u;
    spread = starter_fingerbot_spread > THE_ELK_FINGERBOT_SPREAD_MIN
        ? (uint32_t)(starter_fingerbot_spread
                     - THE_ELK_FINGERBOT_SPREAD_MIN) : 0u;
    target_count = chord->note_count
        + (spread * 2u * chord->note_count) / 15u;
    if (target_count > THE_ELK_FINGERBOT_MAX_NOTES)
        target_count = THE_ELK_FINGERBOT_MAX_NOTES;
    return (uint8_t)target_count;
}

static void elk_render_begin(void *context)
{
    (void)context;
    cv_begin(FM_DISPLAY_WIDTH, FM_DISPLAY_HEIGHT, C_BLACK);
}

static void elk_render_text(void *context, int32_t x, int32_t y,
                            const char *text, FmRenderStyle style)
{
    (void)context;
    switch (style) {
    case FM_RENDER_TITLE:
        cv_text(x, y, &FONT_B, text, C_HI);
        break;
    case FM_RENDER_HEADING:
        cv_text(x, y, &FONT_M, text, C_HI);
        break;
    case FM_RENDER_VALUE:
        cv_text(x, y, &FONT_B, text, C_HI);
        break;
    case FM_RENDER_SMALL_VALUE:
        cv_text(x, y, &FONT_XS, text, C_HI);
        break;
    case FM_RENDER_UNIT:
        cv_text(x, y, &FONT_XS, text, C_WHITE);
        break;
    case FM_RENDER_DIM:
        cv_text(x, y, &FONT_XS, text, C_DIM);
        break;
    case FM_RENDER_LABEL:
    case FM_RENDER_HELP:
    default:
        cv_text(x, y, &FONT_XS, text, C_GRAY);
        break;
    }
}

static void elk_render_rect(void *context, int32_t x, int32_t y,
                            int32_t width, int32_t height,
                            FmRenderStyle style)
{
    int color = style == FM_RENDER_BAR_VALUE ? C_HI
        : style == FM_RENDER_DIM ? C_BLACK : C_DIM;
    (void)context;
    cv_rect(x, y, width, height, color);
}

static void elk_render_end(void *context)
{
    (void)context;
    cv_blit(0, 0);
}

static const FmStandardRenderOps elk_render_ops = {
    elk_render_begin,
    elk_render_text,
    elk_render_rect,
    elk_render_end,
    0
};

static const FmCreditsDescriptor elk_credits = {
    APP_NAME,
    PRODUCT_VERSION_LABEL,
    PRODUCT_PACKAGE_ID,
    "CHARLES VESTAL",
    "FM1-BASE",
    "MPL-2.0",
    "INDEPENDENT PROJECT",
    B_HOME
};

enum {
    THE_ELK_OCTAVE_MIN = -4,
    THE_ELK_OCTAVE_MAX = 0,
    THE_ELK_OCTAVE_DEFAULT = -2,
    THE_ELK_DEV_OCTAVE_MIN = -4,
    THE_ELK_DEV_OCTAVE_MAX = 4,
    THE_ELK_NOTE_MIN = 5,
    THE_ELK_NOTE_MAX = 79,
    THE_ELK_BASS_NOTE_MIN = 5,
    THE_ELK_BASS_NOTE_MAX = 36,
    THE_ELK_STRING_NOTE_MIN = 24,
    THE_ELK_STRING_NOTE_MAX = 79,
    THE_ELK_HOWLIN_FORWARD = 0,
    THE_ELK_HOWLIN_PEAK_HOLD = 1,
    THE_ELK_HOWLIN_REVERSE = 2,
    THE_ELK_HOWLIN_START_HOLD = 3,
    THE_ELK_HOWLIN_FORWARD_MS = 67,
    THE_ELK_HOWLIN_PEAK_HOLD_MS = 2000,
    THE_ELK_HOWLIN_REVERSE_MS = 33,
    THE_ELK_HOWLIN_START_HOLD_MS = 5000,
    THE_ELK_HOWLIN_AUDIO_RANDOM_DENOMINATOR = 10,
    THE_ELK_HOWLIN_AUDIO_ALTERNATE_CHANCE = 1,
    THE_ELK_HOWLIN_AUDIO_ALTERNATE_BACKGROUND_MS = 5000,
    THE_ELK_GLO_PAGE_COUNT = 2,
    THE_ELK_HOME_PAGE_COUNT = 6
};

static int starter_key_to_note(void *context, uint8_t key)
{
    int note;

    (void)context;
    note = 53 + (int)key + 12 * (int)starter_dev_state.octave;
    if (starter_dev)
        return note >= FM_MIDI_NOTE_MIN && note <= FM_MIDI_NOTE_MAX
            ? note : -1;
    if (note < THE_ELK_NOTE_MIN || note > THE_ELK_NOTE_MAX)
        return -1;
    return note;
}

static void starter_int_text(int32_t value, char *out)
{
    char digits[12];
    int count = 0;
    uint32_t magnitude = (uint32_t)(value < 0 ? -value : value);

    do {
        digits[count++] = (char)('0' + magnitude % 10u);
        magnitude /= 10u;
    } while (magnitude && count < (int)sizeof digits);
    if (value < 0)
        *out++ = '-';
    while (count)
        *out++ = digits[--count];
    *out = 0;
}

static void starter_spread_text(char *out)
{
    starter_int_text(starter_fingerbot_spread, out);
    while (*out)
        ++out;
    *out++ = '/';
    *out++ = '1';
    *out++ = '6';
    *out = 0;
}

static void starter_note_name(int32_t note, char *out)
{
    static const char *const pitch_name[12] = {
        "C", "C#", "D", "D#", "E", "F",
        "F#", "G", "G#", "A", "A#", "B"
    };
    const char *name = pitch_name[note % 12];

    while (*name)
        *out++ = *name++;
    starter_int_text(note / 12, out);
}

static void starter_hz_text(uint8_t rate, uint8_t high, char *out)
{
    uint32_t tenths = high ? 11u + ((uint32_t)rate * 219u) / 127u
                           : 3u + ((uint32_t)rate * 61u) / 127u;
    uint32_t whole = tenths / 10u;
    uint32_t index = 0u;
    if (whole >= 10u) {
        out[index++] = (char)('0' + whole / 10u);
        out[index++] = (char)('0' + whole % 10u);
    } else {
        out[index++] = (char)('0' + whole);
    }
    out[index++] = '.';
    out[index++] = (char)('0' + tenths % 10u);
    out[index++] = 'H';
    out[index++] = 'Z';
    out[index] = 0;
}

static uint8_t starter_howlin_window[4096];

static void starter_draw_howlin_row(const uint8_t *row, uint32_t width,
                                    int32_t origin_x, int32_t origin_y,
                                    const int *colors, uint32_t transparent)
{
    uint32_t x = 0u;

    while (x < width) {
        uint32_t color_index =
            (row[x >> 1] >> ((x & 1u) * 4u)) & 0x0Fu;
        uint32_t start = x++;
        while (x < width &&
               (((row[x >> 1] >> ((x & 1u) * 4u)) & 0x0Fu) ==
                color_index))
            ++x;
        if (color_index != transparent)
            cv_rect(origin_x + (int32_t)start, origin_y,
                    (int32_t)(x - start), 1, colors[color_index]);
    }
}

static void starter_draw_credits_icon_row(int32_t origin_x, int32_t origin_y,
                                          const uint8_t *row, uint32_t width,
                                          const int *colors)
{
    for (uint32_t x = 0u; x < width; ++x) {
        uint32_t color_index =
            (row[x >> 1] >> ((x & 1u) * 4u)) & 0x0Fu;
        cv_rect(origin_x + (int32_t)x, origin_y, 1, 1,
                colors[color_index]);
    }
}

static void starter_draw_credits_icon(int32_t origin_x, int32_t origin_y,
                                      const uint8_t *data, uint32_t data_size,
                                      uint32_t packed_size, uint32_t width,
                                      const int *colors)
{
    static uint8_t window[4096];
    static uint8_t row[32];
    uint32_t input = 0u;
    uint32_t output = 0u;
    uint32_t window_position = 0u;
    uint32_t row_bytes = 0u;
    uint8_t control = 0u;
    uint8_t control_bits = 0u;

    while (output < packed_size && input < data_size) {
        if (!control_bits) {
            control = data[input++];
            control_bits = 8u;
        }
        if (control & 1u) {
            uint8_t value = data[input++];
            window[window_position] = value;
            row[row_bytes++] = value;
            window_position = (window_position + 1u) & 4095u;
            ++output;
            if (row_bytes == (width + 1u) / 2u) {
                starter_draw_credits_icon_row(origin_x, origin_y, row, width,
                                              colors);
                ++origin_y;
                row_bytes = 0u;
            }
        } else {
            uint32_t offset = ((uint32_t)data[input] << 4)
                | ((uint32_t)data[input + 1u] >> 4);
            uint32_t length = (data[input + 1u] & 0x0Fu) + 3u;
            input += 2u;
            for (uint32_t index = 0u;
                 index < length && output < packed_size; ++index) {
                uint8_t value = window[(window_position - offset) & 4095u];
                window[window_position] = value;
                row[row_bytes++] = value;
                window_position = (window_position + 1u) & 4095u;
                ++output;
                if (row_bytes == (width + 1u) / 2u) {
                    starter_draw_credits_icon_row(origin_x, origin_y, row,
                                                  width, colors);
                    ++origin_y;
                    row_bytes = 0u;
                }
            }
        }
        control >>= 1;
        --control_bits;
    }
}

static void elk_credits_decoration(void *context)
{
    (void)context;
    starter_draw_credits_icon(
        168, 91, elk_credits_elk_data, elk_credits_elk_data_size,
        elk_credits_elk_packed_size, elk_credits_elk_width,
        elk_credits_elk_colors);
    starter_draw_credits_icon(
        196, 94, elk_credits_ocean_data, elk_credits_ocean_data_size,
        elk_credits_ocean_packed_size, elk_credits_ocean_width,
        elk_credits_ocean_colors);
}

static void starter_draw_howlin_background(void)
{
    static uint8_t row[(240u + 1u) / 2u];
    uint32_t input = 0u;
    uint32_t output = 0u;
    uint32_t window_position = 0u;
    uint32_t row_bytes = 0u;
    uint8_t control = 0u;
    uint8_t control_bits = 0u;

    while (output < howlin_elk_background_packed_size &&
           input < howlin_elk_background_data_size) {
        if (!control_bits) {
            control = howlin_elk_background_data[input++];
            control_bits = 8u;
        }
        if (control & 1u) {
            uint8_t value = howlin_elk_background_data[input++];
            starter_howlin_window[window_position] = value;
            row[row_bytes++] = value;
            window_position = (window_position + 1u) & 4095u;
            ++output;
            if (row_bytes == sizeof row) {
                starter_draw_howlin_row(
                    row, howlin_elk_display_size, 0,
                    (int32_t)(output / sizeof row) - 1,
                    howlin_elk_background_colors, 16u);
                row_bytes = 0u;
            }
        } else {
            uint32_t offset =
                ((uint32_t)howlin_elk_background_data[input] << 4) |
                ((uint32_t)howlin_elk_background_data[input + 1u] >> 4);
            uint32_t length =
                (howlin_elk_background_data[input + 1u] & 0x0Fu) + 3u;
            input += 2u;
            for (uint32_t index = 0u;
                 index < length && output < howlin_elk_background_packed_size;
                 ++index) {
                uint8_t value = starter_howlin_window[
                    (window_position - offset) & 4095u];
                starter_howlin_window[window_position] = value;
                row[row_bytes++] = value;
                window_position = (window_position + 1u) & 4095u;
                ++output;
                if (row_bytes == sizeof row) {
                    starter_draw_howlin_row(
                        row, howlin_elk_display_size, 0,
                        (int32_t)(output / sizeof row) - 1,
                        howlin_elk_background_colors, 16u);
                    row_bytes = 0u;
                }
            }
        }
        control >>= 1;
        --control_bits;
    }
}

static void starter_howlin_decode_frame(uint32_t frame_index,
                                        uint8_t *frame)
{
    uint32_t input = 0u;
    uint32_t output = 0u;
    uint32_t window_position = 0u;
    uint8_t control = 0u;
    uint8_t control_bits = 0u;
    uint32_t start = frame_index * howlin_elk_frame_packed_size;
    uint32_t end = start + howlin_elk_frame_packed_size;
    uint32_t total = howlin_elk_frames_packed_size;

    while (output < total && input < howlin_elk_frames_data_size) {
        if (!control_bits) {
            control = howlin_elk_frames_data[input++];
            control_bits = 8u;
        }
        if (control & 1u) {
            uint8_t value = howlin_elk_frames_data[input++];
            starter_howlin_window[window_position] = value;
            if (output >= start && output < end)
                frame[output - start] = value;
            window_position = (window_position + 1u) & 4095u;
            ++output;
        } else {
            uint32_t offset =
                ((uint32_t)howlin_elk_frames_data[input] << 4) |
                ((uint32_t)howlin_elk_frames_data[input + 1u] >> 4);
            uint32_t length =
                (howlin_elk_frames_data[input + 1u] & 0x0Fu) + 3u;
            input += 2u;
            for (uint32_t index = 0u;
                 index < length && output < total; ++index) {
                uint8_t value = starter_howlin_window[
                    (window_position - offset) & 4095u];
                starter_howlin_window[window_position] = value;
                if (output >= start && output < end)
                    frame[output - start] = value;
                window_position = (window_position + 1u) & 4095u;
                ++output;
            }
        }
        control >>= 1;
        --control_bits;
    }
}

static void starter_draw_howlin(void)
{
    static uint8_t frame[240u * 240u / 2u];
    static int32_t cached_frame = -1;

    cv_begin(FM_DISPLAY_WIDTH, FM_DISPLAY_HEIGHT, C_BLACK);
    if (cached_frame != (int32_t)starter_howlin_frame) {
        starter_howlin_decode_frame(starter_howlin_frame, frame);
        cached_frame = starter_howlin_frame;
    }
    starter_draw_howlin_background();
    if (!starter_howlin_background_only_until_ms
        || (int32_t)(plat_ms() -
                     starter_howlin_background_only_until_ms) >= 0) {
        for (uint32_t y = 0u; y < howlin_elk_frame_height; ++y)
            starter_draw_howlin_row(
                &frame[y * ((howlin_elk_frame_width + 1u) / 2u)],
                howlin_elk_frame_width,
                (int32_t)howlin_elk_frame_origin_x,
                (int32_t)howlin_elk_frame_origin_y + (int32_t)y,
                howlin_elk_frame_colors, 0u);
    }
    cv_blit(0, 0);
}

static void starter_howlin_select_audio(void)
{
#ifdef PLAT_HOST
    starter_howlin_audio_clip = 0u;
#else
    starter_howlin_audio_clip =
        (plat_ms() % THE_ELK_HOWLIN_AUDIO_RANDOM_DENOMINATOR)
        < THE_ELK_HOWLIN_AUDIO_ALTERNATE_CHANCE;
#endif
}

static void starter_howlin_audio_start(void)
{
    starter_howlin_background_only_until_ms = starter_howlin_audio_clip
        ? plat_ms() + THE_ELK_HOWLIN_AUDIO_ALTERNATE_BACKGROUND_MS : 0u;
    starter_howlin_audio_active = 1u;
    starter_howlin_audio_position = 0u;
}

static int32_t starter_howlin_audio_sample(uint32_t master_q12)
{
    const int8_t *audio = starter_howlin_audio_clip
        ? howlin_elk_audio_2 : howlin_elk_audio_1;
    uint32_t source_frames = starter_howlin_audio_clip
        ? howlin_elk_audio_2_source_frames
        : howlin_elk_audio_1_source_frames;
    uint32_t output_frames = source_frames * 2u;
    uint32_t position = starter_howlin_audio_position;
    uint32_t source_index;
    int32_t sample;

    if (!starter_howlin_audio_active || position >= output_frames)
        return 0;
    source_index = position >> 1;
    sample = audio[source_index];
    if ((position & 1u) && source_index + 1u <
        source_frames)
        sample = (sample + audio[source_index + 1u]) / 2;
    ++starter_howlin_audio_position;
    if (starter_howlin_audio_position >= output_frames)
        starter_howlin_audio_active = 0u;
    return sample * (int32_t)master_q12 * 16;
}

static void starter_howlin_start(void)
{
    uint32_t now_ms = plat_ms();

    starter_howlin_active = 1u;
    starter_howlin_phase = THE_ELK_HOWLIN_FORWARD;
    starter_howlin_frame = 0u;
    starter_howlin_next_ms = now_ms + THE_ELK_HOWLIN_FORWARD_MS;
    starter_howlin_audio_active = 0u;
    starter_howlin_audio_position = 0u;
    starter_howlin_background_only_until_ms = 0u;
    starter_howlin_select_audio();
    if (starter_howlin_audio_clip)
        starter_howlin_audio_start();
}

static void starter_howlin_stop(void)
{
    starter_howlin_active = 0u;
    starter_howlin_frame = 0u;
    starter_howlin_audio_active = 0u;
    starter_howlin_audio_position = 0u;
}

static void starter_howlin_tick(uint32_t now_ms)
{
    if (!starter_howlin_active)
        return;
    while ((int32_t)(now_ms - starter_howlin_next_ms) >= 0) {
        switch (starter_howlin_phase) {
        case THE_ELK_HOWLIN_FORWARD:
            if (starter_howlin_frame + 1u < howlin_elk_frame_count) {
                ++starter_howlin_frame;
                if (starter_howlin_frame == 7u
                    && !starter_howlin_audio_active)
                    starter_howlin_audio_start();
                starter_howlin_next_ms += THE_ELK_HOWLIN_FORWARD_MS;
            } else {
                starter_howlin_phase = THE_ELK_HOWLIN_PEAK_HOLD;
                starter_howlin_next_ms = now_ms +
                    THE_ELK_HOWLIN_PEAK_HOLD_MS;
            }
            break;
        case THE_ELK_HOWLIN_PEAK_HOLD:
            starter_howlin_phase = THE_ELK_HOWLIN_REVERSE;
            starter_howlin_frame = howlin_elk_frame_count - 2u;
            starter_howlin_next_ms = now_ms + THE_ELK_HOWLIN_REVERSE_MS;
            break;
        case THE_ELK_HOWLIN_REVERSE:
            if (starter_howlin_frame > 0u) {
                --starter_howlin_frame;
                starter_howlin_next_ms += THE_ELK_HOWLIN_REVERSE_MS;
            } else {
                starter_howlin_phase = THE_ELK_HOWLIN_START_HOLD;
                starter_howlin_next_ms = now_ms +
                    THE_ELK_HOWLIN_START_HOLD_MS;
            }
            break;
        default:
            starter_howlin_phase = THE_ELK_HOWLIN_FORWARD;
            starter_howlin_frame = 0u;
            starter_howlin_select_audio();
            if (starter_howlin_audio_clip)
                starter_howlin_audio_start();
            starter_howlin_next_ms = now_ms + THE_ELK_HOWLIN_FORWARD_MS;
            break;
        }
    }
}

static void starter_voice_note_on(int note, uint8_t velocity)
{
    if (note < FM_MIDI_NOTE_MIN || note > FM_MIDI_NOTE_MAX)
        return;
    if (starter_dev) {
        fm_string_engine_note_on(&string_engine, (uint8_t)note, velocity);
        return;
    }
    if (note >= THE_ELK_BASS_NOTE_MIN && note <= THE_ELK_BASS_NOTE_MAX)
        fm_mono_voice_note_on(&bass_voice, (uint8_t)note, velocity);
    if (note >= THE_ELK_STRING_NOTE_MIN && note <= THE_ELK_STRING_NOTE_MAX)
        fm_string_engine_note_on(&string_engine, (uint8_t)note, velocity);
}

static void starter_voice_note_off(int note)
{
    if (note < FM_MIDI_NOTE_MIN || note > FM_MIDI_NOTE_MAX)
        return;
    if (starter_dev) {
        fm_string_engine_note_off(&string_engine, (uint8_t)note);
        return;
    }
    if (note >= THE_ELK_BASS_NOTE_MIN && note <= THE_ELK_BASS_NOTE_MAX)
        fm_mono_voice_note_off(&bass_voice, (uint8_t)note);
    if (note >= THE_ELK_STRING_NOTE_MIN && note <= THE_ELK_STRING_NOTE_MAX)
        fm_string_engine_note_off(&string_engine, (uint8_t)note);
}

static void starter_string_note_on(int note, uint8_t velocity)
{
    if (note >= THE_ELK_STRING_NOTE_MIN && note <= THE_ELK_STRING_NOTE_MAX)
        fm_string_engine_note_on(&string_engine, (uint8_t)note, velocity);
}

static void starter_string_note_off(int note)
{
    if (note >= THE_ELK_STRING_NOTE_MIN && note <= THE_ELK_STRING_NOTE_MAX)
        fm_string_engine_note_off(&string_engine, (uint8_t)note);
}

static int starter_fingerbot_string_note(int note)
{
    for (uint32_t attempt = 0u; attempt < 8u; ++attempt) {
        if (note < THE_ELK_STRING_NOTE_MIN)
            note += 12;
        else if (note > THE_ELK_STRING_NOTE_MAX)
            note -= 12;
        else
            return note;
    }
    return -1;
}

static int starter_fingerbot_string_member(int note)
{
    for (uint32_t index = 1u;
         index < starter_fingerbot_note_count; ++index) {
        if (starter_fingerbot_notes[index] == (uint8_t)note)
            return 1;
    }
    return 0;
}

static int starter_fingerbot_note_index(int note)
{
    for (uint32_t index = 0u;
         index < starter_fingerbot_note_count; ++index) {
        if (starter_fingerbot_notes[index] == (uint8_t)note)
            return (int)index;
    }
    return -1;
}

static uint32_t starter_fingerbot_arp_target_mask(void)
{
    if (!starter_fingerbot_note_count)
        return 0u;
    return (1u << starter_fingerbot_note_count) - 1u;
}

static uint32_t starter_fingerbot_home_keys(void)
{
    uint32_t active_mask;
    uint32_t keys = 0u;

    if (!starter_fingerbot)
        return 0u;
    active_mask = starter_arp_enabled
        ? starter_fingerbot_arp_played_mask
        : starter_fingerbot_arp_target_mask();
    for (uint32_t index = 0u;
         index < starter_fingerbot_note_count; ++index) {
        int key;

        if (!(active_mask & (1u << index)))
            continue;
        key = ((int)starter_fingerbot_notes[index] - THE_ELK_NOTE_MIN) % 12;
        {
            /* The HOME graphic ignores octave, so use one central visual
             * position for each active pitch class. */
            uint32_t display_key = (uint32_t)key + 12u;
            if (display_key < NKEYS)
                keys |= 1u << display_key;
        }
    }
    return keys;
}

static void starter_arp_note(void *context, int note)
{
    int note_index;

    (void)context;
    if (starter_fingerbot) {
        note_index = starter_fingerbot_note_index(note);
        if (note_index < 0)
            return;
        if (!(starter_fingerbot_arp_played_mask
              & (1u << (uint32_t)note_index))) {
            if (starter_fingerbot_string_member(note))
                starter_string_note_on(note, starter_arp_velocity);
            else
                starter_voice_note_on(note, starter_arp_velocity);
            starter_fingerbot_arp_played_mask |=
                1u << (uint32_t)note_index;
            starter_arp_output_note = note;
            if (starter_fingerbot_arp_played_mask
                == starter_fingerbot_arp_target_mask()) {
                /* Fingerbot ARP is a one-shot chord expansion: once every
                 * selected note has joined, leave them held until the
                 * player's root key is released. */
                starter_arpeggiator.active = 0u;
                starter_arpeggiator.clock_running = 0u;
            }
        }
        return;
    }
    if (starter_arp_output_note >= FM_MIDI_NOTE_MIN) {
        starter_voice_note_off(starter_arp_output_note);
    }
    starter_voice_note_on(note, starter_arp_velocity);
    starter_arp_output_note = note;
}

static void starter_arp_silence(void *context)
{
    (void)context;
    if (starter_fingerbot) {
        starter_arp_output_note = -1;
        return;
    }
    if (starter_arp_output_note >= FM_MIDI_NOTE_MIN) {
        starter_voice_note_off(starter_arp_output_note);
    }
    starter_arp_output_note = -1;
}

static void starter_fingerbot_clear_chord(void)
{
    if (starter_arp_enabled) {
        fm_arp_panic(&starter_arpeggiator);
    }
    if (starter_fingerbot_root >= FM_MIDI_NOTE_MIN)
        starter_voice_note_off(starter_fingerbot_root);
    for (uint32_t index = 1u;
         index < starter_fingerbot_note_count; ++index)
        starter_string_note_off(starter_fingerbot_notes[index]);
    starter_fingerbot_root = -1;
    starter_fingerbot_note_count = 0u;
    starter_fingerbot_arp_played_mask = 0u;
    starter_arp_output_note = -1;
    for (uint32_t index = 0u; index < THE_ELK_FINGERBOT_MAX_NOTES;
         ++index)
        starter_fingerbot_notes[index] = 0u;
}

static void starter_fingerbot_start(int note, uint8_t velocity)
{
    const StarterFingerbotChord *chord =
        &starter_fingerbot_chords[starter_fingerbot_chord];
    uint8_t target_count = starter_fingerbot_target_count(chord);

    starter_fingerbot_clear_chord();
    starter_fingerbot_root = note;
    starter_fingerbot_velocity = velocity;
    starter_fingerbot_notes[0] = (uint8_t)note;
    starter_fingerbot_note_count = 1u;
    for (uint32_t octave = 0u;
         octave < 3u && starter_fingerbot_note_count < target_count;
         ++octave) {
        for (uint32_t index = 0u;
             index < chord->note_count
             && starter_fingerbot_note_count < target_count
             && starter_fingerbot_note_count < THE_ELK_FINGERBOT_MAX_NOTES;
             ++index) {
            int chord_note;

            if (!octave && !index)
                continue;
            chord_note = starter_fingerbot_string_note(
                note + (int)chord->intervals[index]
                + (int)(octave * 12u));
            if (chord_note < FM_MIDI_NOTE_MIN
                || chord_note > FM_MIDI_NOTE_MAX
                || chord_note == note)
                continue;
            for (uint32_t prior = 0u;
                 prior < starter_fingerbot_note_count; ++prior) {
                if (starter_fingerbot_notes[prior] == (uint8_t)chord_note)
                    chord_note = -1;
            }
            if (chord_note < FM_MIDI_NOTE_MIN)
                continue;
            starter_fingerbot_notes[starter_fingerbot_note_count++] =
                (uint8_t)chord_note;
        }
    }
    if (starter_arp_enabled) {
        for (uint32_t index = 0u;
             index < starter_fingerbot_note_count; ++index)
            fm_arp_note_on(&starter_arpeggiator,
                           starter_fingerbot_notes[index]);
        /* Register the complete chord before starting the clock. This keeps
         * the first timed step on the next chord note instead of repeating
         * the root that was used to seed an empty arpeggiator. */
        fm_arp_start(&starter_arpeggiator);
    } else {
        starter_voice_note_on(note, velocity);
        for (uint32_t index = 1u;
             index < starter_fingerbot_note_count; ++index)
            starter_string_note_on(starter_fingerbot_notes[index], velocity);
    }
}

static void starter_fingerbot_adjust_chord(int32_t delta)
{
    int32_t next;

    if (!delta)
        return;
    next = (int32_t)starter_fingerbot_chord + delta;
    next %= (int32_t)THE_ELK_FINGERBOT_CHORD_COUNT;
    if (next < 0)
        next += THE_ELK_FINGERBOT_CHORD_COUNT;
    if ((uint8_t)next == starter_fingerbot_chord)
        return;
    starter_fingerbot_chord = (uint8_t)next;
    if (starter_fingerbot_root >= FM_MIDI_NOTE_MIN)
        starter_fingerbot_start(starter_fingerbot_root,
                                starter_fingerbot_velocity);
}

static void starter_fingerbot_set_enabled(uint8_t enabled)
{
    if (enabled) {
        if (starter_fingerbot)
            return;
        starter_fingerbot = 1u;
        starter_fingerbot_root = -1;
        starter_fingerbot_velocity = 127u;
        starter_fingerbot_note_count = 0u;
        fm_string_engine_panic(&string_engine);
        fm_mono_voice_panic(&bass_voice);
        fm_arp_panic(&starter_arpeggiator);
        if (starter_arp_enabled)
            fm_arp_start(&starter_arpeggiator);
    } else {
        if (!starter_fingerbot)
            return;
        starter_fingerbot_clear_chord();
        starter_fingerbot = 0u;
        if (starter_arp_enabled)
            fm_arp_start(&starter_arpeggiator);
    }
}

static void starter_arp_set_enabled(uint8_t enabled)
{
    int root = starter_fingerbot_root;
    uint8_t velocity = starter_fingerbot_velocity;

    if (enabled == starter_arp_enabled)
        return;
    if (enabled) {
        if (starter_fingerbot && root >= FM_MIDI_NOTE_MIN)
            starter_fingerbot_clear_chord();
        starter_arp_enabled = 1u;
        starter_arp_velocity = 127u;
        if (starter_fingerbot && root >= FM_MIDI_NOTE_MIN)
            starter_fingerbot_start(root, velocity);
        else {
            fm_arp_panic(&starter_arpeggiator);
            fm_arp_start(&starter_arpeggiator);
        }
    } else {
        if (starter_fingerbot && root >= FM_MIDI_NOTE_MIN)
            starter_fingerbot_clear_chord();
        else
            fm_arp_panic(&starter_arpeggiator);
        starter_arp_enabled = 0u;
        if (starter_fingerbot && root >= FM_MIDI_NOTE_MIN)
            starter_fingerbot_start(root, velocity);
    }
}

static void starter_input_note(void *context, const FmInputNoteEvent *event)
{
    (void)context;
    if (!event || (event->on && !event->transition.became_held)
        || (!event->on && !event->transition.became_released))
        return;
    fm_dev_note_event(&starter_dev_state, &starter_notes, event->source,
                      event->on, event->note);
    if (starter_fingerbot) {
        if (event->on) {
            starter_fingerbot_start(event->note, event->velocity);
        } else if (starter_fingerbot_root == (int)event->note) {
            starter_fingerbot_clear_chord();
            if (starter_arp_enabled)
                fm_arp_start(&starter_arpeggiator);
        }
        return;
    }
    if (starter_arp_enabled) {
        if (event->on) {
            starter_arp_velocity = event->velocity;
            fm_arp_note_on(&starter_arpeggiator, event->note);
        } else {
            fm_arp_note_off(&starter_arpeggiator, event->note);
        }
        return;
    }
    if (event->on)
        starter_voice_note_on(event->note, event->velocity);
    else
        starter_voice_note_off(event->note);
}

static void starter_input_panic(void *context)
{
    (void)context;
    fm_dev_clear_note(&starter_dev_state);
    fm_arp_panic(&starter_arpeggiator);
    starter_arp_enabled = 0u;
    starter_seq = 0u;
    starter_fingerbot = 0u;
    starter_fingerbot_root = -1;
    starter_fingerbot_note_count = 0u;
    fm_string_engine_panic(&string_engine);
    fm_mono_voice_panic(&bass_voice);
    fm_elkorus_init(&ensemble);
    fm_library_fx_init(&library_fx, 48000u);
}

static void starter_input_cc(void *context, const FmMidiMessage *message)
{
    (void)context;
    (void)message;
}

static void starter_input_realtime(void *context, uint8_t status)
{
    (void)context;
    fm_arp_realtime(&starter_arpeggiator, status);
}

static void starter_drain_midi(void)
{
    uint32_t packet;
    int port;
    while (plat_midi_in(&packet, &port))
        fm_input_pump_midi(&starter_input, packet,
                           port == PORT_USB ? FM_MIDI_SOURCE_USB
                                            : port == PORT_TRS
                                                ? FM_MIDI_SOURCE_TRS
                                                : FM_MIDI_SOURCE_UNKNOWN);
}

static void starter_apply_midi_policy(void)
{
    const FmMidiNoteRange range = starter_dev
        ? (FmMidiNoteRange){FM_MIDI_NOTE_MIN, FM_MIDI_NOTE_MAX}
        : (FmMidiNoteRange){THE_ELK_NOTE_MIN, THE_ELK_NOTE_MAX};
    const uint8_t channel = starter_midi_channel_slot
        ? (uint8_t)(starter_midi_channel_slot - 1u)
        : FM_MIDI_CHANNEL_OMNI;

    fm_input_pump_set_midi_policy(
        &starter_input, range, channel,
        FM_MIDI_INPUT_ALL, starter_dev);
}

static const FmCalibrationDescriptor *starter_library_fx_descriptor(void)
{
    return fm_library_fx_calibration_descriptor(
        &library_fx, &starter_library_fx_calibration_descriptor,
        starter_library_fx_calibration_parameters,
        FM_CALIBRATION_MAX_PARAMETERS);
}

static void starter_library_fx_set_enabled(uint8_t slot_index,
                                            uint8_t enabled)
{
    FmLibraryFxSlot *slot;

    if (slot_index >= FM_LIBRARY_FX_SLOT_COUNT)
        return;
    slot = &library_fx.slots[slot_index];
    slot->enabled = enabled;
    if (!enabled && slot->descriptor && slot->descriptor->reset)
        slot->descriptor->reset(&slot->state);
}

static void starter_drain_encoders(void)
{
    FmLibraryFxSlot *library_slot = fm_library_fx_current(&library_fx);

    for (int role = EN_SELECT; role <= EN_K4; ++role) {
        int32_t delta = fm_encoder_accelerated_delta(
            &starter_encoder_acceleration[role], plat_enc(role));
        if (starter_glo && starter_glo_page == 0u && delta) {
            if (role == EN_SELECT) {
                int32_t value = (int32_t)starter_arpeggiator.tempo + delta;
                if (value < FM_ARP_TEMPO_MIN)
                    value = FM_ARP_TEMPO_MIN;
                if (value > FM_ARP_TEMPO_MAX)
                    value = FM_ARP_TEMPO_MAX;
                fm_arp_set_tempo(&starter_arpeggiator, (uint16_t)value);
            } else if (role == EN_K1) {
                int32_t value = (int32_t)starter_midi_channel_slot + delta;
                if (value < 0)
                    value = 0;
                if (value > 16)
                    value = 16;
                starter_midi_channel_slot = (uint8_t)value;
            } else if (role == EN_K2) {
                fm_arp_set_clock_source(
                    &starter_arpeggiator,
                    starter_arpeggiator.clock_source == FM_ARP_CLOCK_INTERNAL
                        ? FM_ARP_CLOCK_MIDI : FM_ARP_CLOCK_INTERNAL);
            } else if (role == EN_K3) {
                int32_t value = (int32_t)starter_arpeggiator.clock_rate
                    + delta;
                if (value < FM_ARP_RATE_MIN)
                    value = FM_ARP_RATE_MIN;
                if (value > FM_ARP_RATE_MAX)
                    value = FM_ARP_RATE_MAX;
                fm_arp_set_rate(&starter_arpeggiator, (uint8_t)value);
            } else if (role == EN_K4) {
                int32_t value = (int32_t)starter_arpeggiator.type + delta;
                if (value < FM_ARP_TYPE_UP)
                    value = FM_ARP_TYPE_UP;
                if (value > FM_ARP_TYPE_RANDOM)
                    value = FM_ARP_TYPE_RANDOM;
                fm_arp_set_type(&starter_arpeggiator, (uint8_t)value);
            }
        } else if (role == EN_K1 && starter_glo && delta) {
            int32_t value = (int32_t)main_output.db + delta;
            fm_main_output_set_db(&main_output, value);
        } else if (starter_seq && role == EN_SELECT && delta) {
            starter_fingerbot_set_enabled(delta > 0 ? 1u : 0u);
        } else if (starter_seq && role == EN_K1 && delta) {
            starter_fingerbot_adjust_chord(delta);
        } else if (starter_seq && role == EN_K2 && delta) {
            int32_t value = (int32_t)starter_fingerbot_spread + delta;
            if (value < THE_ELK_FINGERBOT_SPREAD_MIN)
                value = THE_ELK_FINGERBOT_SPREAD_MIN;
            if (value > THE_ELK_FINGERBOT_SPREAD_MAX)
                value = THE_ELK_FINGERBOT_SPREAD_MAX;
            if ((uint8_t)value != starter_fingerbot_spread) {
                starter_fingerbot_spread = (uint8_t)value;
                if (starter_fingerbot_root >= FM_MIDI_NOTE_MIN)
                    starter_fingerbot_start(starter_fingerbot_root,
                                            starter_fingerbot_velocity);
            }
        } else if (!starter_dev && !starter_credits
                   && !starter_howlin_active && !starter_glo
                   && !starter_edit && !starter_seq && !starter_fx
                   && starter_home_page == 0u && role == EN_PRESET && delta) {
            starter_fingerbot_adjust_chord(delta);
        } else if (!starter_dev && !starter_credits
                   && !starter_howlin_active && !starter_glo
                   && !starter_edit && !starter_seq && !starter_fx
                   && starter_home_page == 0u && role == EN_ALGO && delta) {
            int32_t value = (int32_t)starter_fingerbot_spread + delta;
            if (value < THE_ELK_FINGERBOT_SPREAD_MIN)
                value = THE_ELK_FINGERBOT_SPREAD_MIN;
            if (value > THE_ELK_FINGERBOT_SPREAD_MAX)
                value = THE_ELK_FINGERBOT_SPREAD_MAX;
            if ((uint8_t)value != starter_fingerbot_spread) {
                starter_fingerbot_spread = (uint8_t)value;
                if (starter_fingerbot_root >= FM_MIDI_NOTE_MIN)
                    starter_fingerbot_start(starter_fingerbot_root,
                                            starter_fingerbot_velocity);
            }
        } else if (!starter_dev && !starter_credits
                   && !starter_howlin_active && !starter_glo
                   && !starter_edit && !starter_seq && !starter_fx
                   && starter_home_page == 0u && role >= EN_K1
                   && role <= EN_K4 && delta) {
            if (role == EN_K1) {
                starter_library_fx_set_enabled(
                    FM_LIBRARY_FX_SLOT_RAD_BONE, delta > 0 ? 1u : 0u);
            } else if (role == EN_K2) {
                starter_library_fx_set_enabled(
                    FM_LIBRARY_FX_SLOT_TREMOLO, delta > 0 ? 1u : 0u);
            } else if (role == EN_K3) {
                int32_t value = (int32_t)starter_controls[3] + delta;
                if (value < 0)
                    value = 0;
                if (value > 127)
                    value = 127;
                starter_controls[3] = (uint8_t)value;
            } else if (role == EN_K4) {
                int32_t value = (int32_t)starter_arpeggiator.type + delta;
                if (value < FM_ARP_TYPE_UP)
                    value = FM_ARP_TYPE_UP;
                if (value > FM_ARP_TYPE_RANDOM)
                    value = FM_ARP_TYPE_RANDOM;
                fm_arp_set_type(&starter_arpeggiator, (uint8_t)value);
            }
        } else if (starter_fx && !fm_calibration_active(
                       &starter_library_fx_calibration)
                   && role == EN_SELECT && delta) {
            starter_library_fx_set_enabled(
                library_fx.selected, delta > 0 ? 1u : 0u);
        } else if (starter_fx && fm_calibration_active(
                       &starter_library_fx_calibration)
                   && role == EN_K1 && delta) {
            const FmCalibrationDescriptor *descriptor =
                starter_library_fx_descriptor();
            int32_t next;
            uint8_t page = starter_library_fx_calibration.page;
            const FmCalibrationParameter *parameter =
                fm_calibration_parameter(descriptor, page);
            if (parameter && fm_calibration_adjust(
                    descriptor, page,
                    library_slot->calibration[page - 1u], delta, &next))
                fm_library_fx_set_calibration(&library_fx,
                                              (uint8_t)(page - 1u), next);
        } else if (starter_fx && !fm_calibration_active(
                       &starter_library_fx_calibration) && delta
                   && role >= EN_K1 && role <= EN_K4) {
            uint32_t parameter = (uint32_t)(role - EN_K1);
            fm_library_fx_set_parameter(
                &library_fx, (uint8_t)parameter,
                (int32_t)library_slot->parameters[parameter] + delta);
        } else if (starter_home_page == 1u
                   && role == EN_K1 && delta) {
            int32_t value = (int32_t)starter_ensemble_gain + delta;
            if (value < 0)
                value = 0;
            if (value > 127)
                value = 127;
            starter_ensemble_gain = (uint8_t)value;
        } else if (starter_home_page == 1u
                   && role == EN_K2 && delta) {
            starter_ensemble_phase = delta > 0 ? 1u : 0u;
        } else if (starter_home_page == 2u && delta) {
            uint8_t *control = 0;
            if (role == EN_K1)
                control = &starter_ensemble_high_rate;
            else if (role == EN_K2)
                control = &starter_ensemble_high_level;
            else if (role == EN_K3)
                control = &starter_ensemble_low_rate;
            else if (role == EN_K4)
                control = &starter_ensemble_low_level;
            if (control) {
                int32_t value = (int32_t)*control + delta;
                if (value < 0)
                    value = 0;
                if (value > 127)
                    value = 127;
                *control = (uint8_t)value;
            }
        } else if (starter_home_page == 3u && delta) {
            if (role == EN_K1 || role == EN_K2) {
                uint8_t *control = role == EN_K1
                    ? &starter_ensemble_line1_level
                    : &starter_ensemble_line1_pan;
                int32_t value = (int32_t)*control + delta;
                if (value < 0)
                    value = 0;
                if (value > 127)
                    value = 127;
                *control = (uint8_t)value;
            } else if (role == EN_K3) {
                starter_ensemble_line1_eq = delta > 0 ? 1u : 0u;
            }
        } else if (starter_home_page == 4u && delta) {
            if (role == EN_K1 || role == EN_K2) {
                uint8_t *control = role == EN_K1
                    ? &starter_ensemble_line2_level
                    : &starter_ensemble_line2_pan;
                int32_t value = (int32_t)*control + delta;
                if (value < 0)
                    value = 0;
                if (value > 127)
                    value = 127;
                *control = (uint8_t)value;
            } else if (role == EN_K3) {
                starter_ensemble_line2_eq = delta > 0 ? 1u : 0u;
            }
        } else if (starter_home_page == 5u && delta) {
            if (role == EN_K1 || role == EN_K2) {
                uint8_t *control = role == EN_K1
                    ? &starter_ensemble_line3_level
                    : &starter_ensemble_line3_pan;
                int32_t value = (int32_t)*control + delta;
                if (value < 0)
                    value = 0;
                if (value > 127)
                    value = 127;
                *control = (uint8_t)value;
            } else if (role == EN_K3) {
                starter_ensemble_line3_eq = delta > 0 ? 1u : 0u;
            }
        } else if (starter_edit && role >= EN_K1 && role <= EN_K4 && delta) {
            uint32_t control = (uint32_t)(role - EN_K1);
            int32_t value = (int32_t)starter_controls[control] + delta;
            if (value < 0)
                value = 0;
            if (value > 127)
                value = 127;
            starter_controls[control] = (uint8_t)value;
        } else if (role == EN_SELECT && delta && !starter_dev
                   && !starter_credits && !starter_howlin_active
                   && !starter_edit && !starter_glo && !starter_fx
                   && starter_home_page == 0u) {
            starter_fingerbot_set_enabled(delta > 0 ? 1u : 0u);
        } else if (role >= EN_K1 && role <= EN_K4 &&
                   !starter_dev && !starter_credits && !starter_glo
                   && !starter_edit && !starter_fx && starter_home_page == 0u
                   && delta) {
            uint32_t control = (uint32_t)(role - EN_K1);
            int32_t value = (int32_t)starter_controls[control] + delta;
            if (value < 0)
                value = 0;
            if (value > 127)
                value = 127;
            starter_controls[control] = (uint8_t)value;
        }
    }
}

static void starter_update_octave(uint32_t pressed)
{
    const int minimum = THE_ELK_OCTAVE_MIN;
    const int maximum = THE_ELK_OCTAVE_MAX;

    if (starter_dev) {
        if (pressed & (1u << B_OCTDN))
            fm_dev_set_octave(&starter_dev_state, -1);
        if (pressed & (1u << B_OCTUP))
            fm_dev_set_octave(&starter_dev_state, 1);
        return;
    }

    if ((pressed & (1u << B_OCTDN))
        && starter_dev_state.octave > minimum)
        --starter_dev_state.octave;
    if ((pressed & (1u << B_OCTUP))
        && starter_dev_state.octave < maximum)
        ++starter_dev_state.octave;
}

static uint8_t starter_fx_parameter_bar(
    const FoundationLibraryParameter *parameter, int32_t value)
{
    int32_t span;
    int32_t bar;

    if (!parameter)
        return 0u;
    span = parameter->maximum - parameter->minimum;
    if (span <= 0)
        return 0u;
    bar = (value - parameter->minimum) * 40 / span;
    if (bar < 0)
        bar = 0;
    if (bar > 40)
        bar = 40;
    return (uint8_t)bar;
}

/* The Library descriptor is deliberately not coupled to Foundation's generic
 * product FX descriptor. Adapt its metadata at the rendering boundary so the
 * shared Foundation renderer remains the single normal-FX layout. */
static FmFxDescriptor starter_render_fx_descriptor;
static FmControlDescriptor starter_render_fx_parameters[
    FM_FX_PARAMETER_COUNT];

static const FmFxDescriptor *starter_fx_render_descriptor(
    const FmLibraryFxSlot *slot)
{
    if (!slot || !slot->descriptor)
        return 0;
    for (uint32_t parameter = 0u;
         parameter < FM_FX_PARAMETER_COUNT; ++parameter) {
        const FoundationLibraryParameter *source = parameter <
            slot->descriptor->parameter_count
            ? &slot->descriptor->parameters[parameter] : 0;
        starter_render_fx_parameters[parameter] = (FmControlDescriptor){
            (uint16_t)parameter,
            source ? source->name : "--",
            source ? source->unit : "",
            source ? source->minimum : 0,
            source ? source->maximum : 0,
            source ? source->initial : 0,
            FM_CONTROL_EDITABLE
        };
    }
    starter_render_fx_descriptor = (FmFxDescriptor){
        0u,
        slot->descriptor->name,
        slot->descriptor->parameter_count,
        starter_render_fx_parameters
    };
    return &starter_render_fx_descriptor;
}

static void starter_draw_seq(void)
{
    const StarterFingerbotChord *chord =
        &starter_fingerbot_chords[starter_fingerbot_chord];
    char note_count[12];
    char spread[12];

    starter_int_text(starter_fingerbot_target_count(chord), note_count);
    starter_spread_text(spread);
    const FmStandardFamilyRenderModel model = {
        starter_fingerbot ? "CHORD MAKER: ON" : "CHORD MAKER: OFF",
        "ACTIVE",
        {"CHORD", "SPREAD", "NOTES", 0},
        {chord->label, spread, note_count, 0},
        starter_arp_enabled ? "FINGERBOT ARP: ON" : "FINGERBOT ARP: OFF",
        "HOME: EXIT FINGERBOT",
        0,
        0
    };

    fm_standard_render_fingerbot(&elk_render_ops, &model);
}

static void starter_draw(void)
{
    const FmLibraryFxSlot *library_slot =
        fm_library_fx_current_const(&library_fx);
    char value[12];
    char phase[16];
    char home_page[4];
    uint32_t signature = 2166136261u;
    signature = fm_display_signature_mix(signature, starter_dev);
    signature = fm_display_signature_mix(signature, starter_credits);
    signature = fm_display_signature_mix(signature, starter_edit);
    signature = fm_display_signature_mix(signature, starter_glo);
    signature = fm_display_signature_mix(signature, starter_glo_page);
    signature = fm_display_signature_mix(signature, starter_midi_channel_slot);
    signature = fm_display_signature_mix(signature, starter_fx);
    signature = fm_display_signature_mix(signature,
                                         fm_calibration_active(
                                             &starter_library_fx_calibration));
    signature = fm_display_signature_mix(signature,
                                         starter_library_fx_calibration.page);
    signature = fm_display_signature_mix(signature, starter_home_page);
    signature = fm_display_signature_mix(signature, library_slot->enabled);
    signature = fm_display_signature_mix(signature,
        library_fx.slots[FM_LIBRARY_FX_SLOT_RAD_BONE].enabled);
    signature = fm_display_signature_mix(signature,
        library_fx.slots[FM_LIBRARY_FX_SLOT_TREMOLO].enabled);
    for (uint32_t parameter = 0u; parameter < 4u; ++parameter)
        signature = fm_display_signature_mix(signature,
                                             library_slot->parameters[parameter]);
    for (uint32_t parameter = 0u; parameter < 4u; ++parameter)
        signature = fm_display_signature_mix(signature,
                                             library_slot->calibration[parameter]);
    signature = fm_display_signature_mix(signature, starter_howlin_active);
    signature = fm_display_signature_mix(signature, starter_howlin_phase);
    signature = fm_display_signature_mix(signature, starter_howlin_frame);
    signature = fm_display_signature_mix(signature,
                                         starter_howlin_audio_active);
    signature = fm_display_signature_mix(signature, starter_howlin_audio_clip);
    signature = fm_display_signature_mix(signature, starter_fingerbot);
    signature = fm_display_signature_mix(signature, starter_seq);
    signature = fm_display_signature_mix(signature, starter_fingerbot_chord);
    signature = fm_display_signature_mix(signature, starter_fingerbot_spread);
    signature = fm_display_signature_mix(signature,
                                         (uint32_t)(starter_fingerbot_root + 1));
    signature = fm_display_signature_mix(signature,
                                         starter_fingerbot_note_count);
    signature = fm_display_signature_mix(signature, starter_arp_enabled);
    signature = fm_display_signature_mix(signature,
                                         starter_arpeggiator.tempo);
    signature = fm_display_signature_mix(signature,
                                         starter_arpeggiator.clock_source);
    signature = fm_display_signature_mix(signature,
                                         starter_arpeggiator.clock_rate);
    signature = fm_display_signature_mix(signature,
                                         starter_arpeggiator.type);
    signature = fm_display_signature_mix(signature, main_output.db);
    signature = fm_display_signature_mix(signature, starter_dev_state.note);
    signature = fm_display_signature_mix(signature,
                                         starter_dev_state.octave);
    signature = fm_display_signature_mix(signature, starter_dev_state.page);
    signature = fm_display_signature_mix(signature, starter_ensemble_gain);
    signature = fm_display_signature_mix(signature, starter_ensemble_phase);
    signature = fm_display_signature_mix(signature, starter_fx_page);
    signature = fm_display_signature_mix(signature,
                                         starter_ensemble_high_rate);
    signature = fm_display_signature_mix(signature,
                                         starter_ensemble_high_level);
    signature = fm_display_signature_mix(signature,
                                         starter_ensemble_low_rate);
    signature = fm_display_signature_mix(signature,
                                         starter_ensemble_low_level);
    signature = fm_display_signature_mix(signature,
                                         starter_ensemble_line1_level);
    signature = fm_display_signature_mix(signature,
                                         starter_ensemble_line1_pan);
    signature = fm_display_signature_mix(signature,
                                         starter_ensemble_line1_eq);
    signature = fm_display_signature_mix(signature,
                                         starter_ensemble_line2_level);
    signature = fm_display_signature_mix(signature,
                                         starter_ensemble_line2_pan);
    signature = fm_display_signature_mix(signature,
                                         starter_ensemble_line2_eq);
    signature = fm_display_signature_mix(signature,
                                         starter_ensemble_line3_level);
    signature = fm_display_signature_mix(signature,
                                         starter_ensemble_line3_pan);
    signature = fm_display_signature_mix(signature,
                                         starter_ensemble_line3_eq);
    for (uint32_t control = 0; control < 4u; ++control)
        signature = fm_display_signature_mix(signature,
                                             starter_controls[control]);
    if (!fm_display_should_redraw(&starter_display, signature))
        return;

    if (starter_howlin_active) {
        starter_draw_howlin();
        return;
    }

    if (starter_credits) {
        const FmCreditsRenderModel model = {
            &elk_credits, "HAZE ANDERSON / OPEN CODEX ASSIST",
            elk_credits_decoration
        };
        fm_standard_render_credits(&elk_render_ops, &model);
        return;
    }

    if (starter_glo && starter_glo_page == 0u) {
        static const char *const rate_names[] = {
            "1/4", "1/8", "1/16", "1/32",
            "1/4T", "1/8T", "1/16T", "1/32T"
        };
        static const char *const type_names[] = {
            "UP", "DOWN", "P-P", "RANDOM"
        };
        char tempo[8];
        char channel[8];
        char page_number[4];
        char page_count[4];
        const char *channel_value = "OMNI";
        FmMidiRenderModel model;

        starter_int_text(starter_arpeggiator.tempo, tempo);
        if (starter_midi_channel_slot) {
            starter_int_text(starter_midi_channel_slot, channel);
            channel_value = channel;
        }
        starter_int_text(1, page_number);
        starter_int_text(THE_ELK_GLO_PAGE_COUNT, page_count);
        model = (FmMidiRenderModel){
            FM_RENDER_MIDI_MANAGEMENT,
            tempo,
            channel_value,
            starter_arpeggiator.clock_source == FM_ARP_CLOCK_MIDI
                ? "MIDI" : "INTERNAL",
            rate_names[starter_arpeggiator.clock_rate],
            type_names[starter_arpeggiator.type],
            "ALL", "--", "--", "IDLE", "--", 0u,
            page_number, page_count
        };
        fm_standard_render_midi(&elk_render_ops, &model);
        return;
    }

    if (starter_dev) {
        char note_value[12];
        char note_name[8];
        char octave[12];
        char held[12];
        char page[8];
        char pages[8];
        const char *note = "--";
        const char *source = "--";

        starter_int_text((int32_t)starter_dev_state.page + 1, page);
        starter_int_text(FM_DEV_PAGE_COUNT, pages);
        starter_int_text(starter_dev_state.octave, octave);
        starter_int_text((int32_t)starter_notes.held_count, held);
        if (starter_dev_state.note >= FM_MIDI_NOTE_MIN) {
            starter_int_text(starter_dev_state.note, note_value);
            starter_note_name(starter_dev_state.note, note_name);
            note = note_value;
        } else {
            note_name[0] = '-';
            note_name[1] = '-';
            note_name[2] = 0;
        }
        if (starter_dev_state.note_source == FM_NOTE_SOURCE_KEYBED)
            source = "KEYBED";
        else if (starter_dev_state.note_source == FM_NOTE_SOURCE_MIDI)
            source = "MIDI";
        FmDevRenderModel model = {
            starter_dev_state.page, starter_dev_state.capabilities,
            PRODUCT_VERSION_LABEL, PRODUCT_BUILD_ID, PRODUCT_PACKAGE_ID,
            note, note_name, source,
            starter_dev_state.gate ? "ACTIVE" : "IDLE", held, octave,
            page, pages
        };
        fm_standard_render_dev(&elk_render_ops, &model);
        return;
    }

    if (starter_edit) {
        char strings[12];
        char bass[12];
        char tone[12];
        char decay[12];
        const FmStandardFamilyRenderModel model = {
            "STRING MACHINE",
            "ACTIVE CONTROLS",
            {"STRINGS", "BASS/PERC", "TONE", "DECAY"},
            {strings, bass, tone, decay},
            "K1-K4 EDIT PARAMETERS",
            "HOME: EXIT EDIT",
            0,
            0
        };

        starter_int_text(starter_controls[0], strings);
        starter_int_text(starter_controls[1], bass);
        starter_int_text(starter_controls[2], tone);
        starter_int_text(starter_controls[3], decay);
        fm_standard_render_edit(&elk_render_ops, &model);
        return;
    }

    if (starter_seq) {
        starter_draw_seq();
        return;
    }

    if (starter_glo) {
        char page_number[4];
        char main_db[12];
        char master[12];
        const FmMainOutputRenderModel model = {
            main_db,
            "-24 dB",
            master,
            "-24..0",
            "K1",
            "LOW",
            page_number,
            "2"
        };

        starter_int_text(starter_glo_page + 1u, page_number);
        starter_int_text(main_output.db, main_db);
        starter_int_text((int32_t)(plat_master() * 100u / 4096u), master);
        if (starter_glo_page == 1u) {
            fm_standard_render_main_output(&elk_render_ops, &model);
            return;
        }
    }

    if (starter_fx && fm_calibration_active(
                   &starter_library_fx_calibration)) {
        const FmCalibrationDescriptor *descriptor =
            starter_library_fx_descriptor();
        const FmCalibrationParameter *parameter = fm_calibration_parameter(
            descriptor, starter_library_fx_calibration.page);
        char calibration_label[32];
        char calibration_value[12];
        char calibration_page[4];
        char calibration_count[4];
        uint8_t page_count = fm_calibration_page_count(descriptor);

        fm_calibration_label(parameter ? parameter->name : "CALIBRATE",
                             calibration_label, sizeof calibration_label);
        starter_int_text(
            parameter ? library_slot->calibration[
                starter_library_fx_calibration.page - 1u] : 0,
            calibration_value);
        starter_int_text(starter_library_fx_calibration.page,
                         calibration_page);
        starter_int_text(page_count, calibration_count);
        {
            const FmCalibrationRenderModel model = {
                1u,
                library_slot->descriptor ? library_slot->descriptor->name : "FX",
                calibration_page,
                calibration_count,
                calibration_label,
                calibration_value,
                parameter ? parameter->unit : ""
            };
            fm_standard_render_calibration(&elk_render_ops, &model);
        }
        return;
    }

    if (starter_fx) {
        char formatted[FM_FX_PARAMETER_COUNT][16];
        char page_number[4];
        const char *parameter_values[FM_FX_PARAMETER_COUNT];
        uint8_t parameter_bars[FM_FX_PARAMETER_COUNT];
        const FmFxDescriptor *descriptor = starter_fx_render_descriptor(
            library_slot);

        starter_int_text(starter_fx_page + 1u, page_number);
        for (uint32_t parameter = 0u;
             parameter < FM_FX_PARAMETER_COUNT; ++parameter) {
            const FoundationLibraryParameter *source = parameter <
                library_slot->descriptor->parameter_count
                ? &library_slot->descriptor->parameters[parameter] : 0;
            if (!source) {
                parameter_values[parameter] = "--";
                parameter_bars[parameter] = 0u;
            } else if (parameter == 3u) {
                parameter_values[parameter] = starter_fx_page ==
                    FM_LIBRARY_FX_SLOT_RAD_BONE
                    ? (library_slot->parameters[parameter]
                        ? "MANUAL" : "AUTO")
                    : (library_slot->parameters[parameter]
                        ? "STEREO" : "MONO");
                parameter_bars[parameter] = library_slot->parameters[
                    parameter] ? 40u : 0u;
            } else {
                starter_int_text(library_slot->parameters[parameter],
                                 formatted[parameter]);
                parameter_values[parameter] = formatted[parameter];
                parameter_bars[parameter] = starter_fx_parameter_bar(
                    source, library_slot->parameters[parameter]);
            }
        }
        {
            const FmFxRenderModel model = {
                descriptor,
                starter_fx_page,
                starter_fx_page == FM_LIBRARY_FX_SLOT_RAD_BONE
                    ? "SLOT 1" : "SLOT 2",
                library_slot->enabled ? "ACTIVE" : "BYPASS",
                {
                    parameter_values[0], parameter_values[1],
                    parameter_values[2], parameter_values[3]
                },
                {
                    parameter_bars[0], parameter_bars[1],
                    parameter_bars[2], parameter_bars[3]
                },
                page_number,
                "2"
            };
            fm_standard_render_fx(&elk_render_ops, &model);
        }
        return;
    }

    fm_render_begin(&elk_render_ops);
    if (starter_home_page) {
        starter_int_text(starter_home_page + 1u, home_page);
        fm_standard_render_page_indicator(&elk_render_ops,
                                          home_page, "6");
    }
    if (starter_home_page == 1u) {
        fm_render_text(&elk_render_ops, 8, 10, "ALWAYS ON EFFECT",
                       FM_RENDER_TITLE);
        fm_render_text(&elk_render_ops, 8, 42, "STAGLINE ENSEMBLE",
                       FM_RENDER_HEADING);
        fm_render_text(&elk_render_ops, 8, 96, "GAIN", FM_RENDER_LABEL);
        starter_int_text(starter_ensemble_gain, value);
        fm_render_text(&elk_render_ops, 8, 116, value, FM_RENDER_VALUE);
        fm_render_rect(&elk_render_ops, 8, 148, 40, 3,
                       FM_RENDER_BAR_BACKGROUND);
        fm_render_rect(&elk_render_ops, 8, 148,
                       (int32_t)starter_ensemble_gain * 40 / 127, 3,
                       FM_RENDER_BAR_VALUE);
        fm_render_text(&elk_render_ops, 68, 96, "PHASE", FM_RENDER_LABEL);
        fm_render_text(&elk_render_ops, 68, 116,
                       starter_ensemble_phase ? "180 DEG" : "120 DEG",
                       FM_RENDER_VALUE);
        fm_render_rect(&elk_render_ops, 68, 148, 40, 3,
                       FM_RENDER_BAR_BACKGROUND);
        fm_render_rect(&elk_render_ops, 68, 148,
                       starter_ensemble_phase ? 40 : 0, 3,
                       FM_RENDER_BAR_VALUE);
        fm_render_text(&elk_render_ops, 8, 214, "K1 GAIN / K2 PHASE",
                       FM_RENDER_DIM);
    } else if (starter_home_page == 2u) {
        char high_hz[8];
        char low_hz[8];
        starter_hz_text(starter_ensemble_high_rate, 1u, high_hz);
        starter_hz_text(starter_ensemble_low_rate, 0u, low_hz);
        fm_render_text(&elk_render_ops, 8, 10, "STAGLINE",
                       FM_RENDER_TITLE);
        fm_render_text(&elk_render_ops, 8, 42, "LFO MODULATION",
                       FM_RENDER_HEADING);
        fm_render_text(&elk_render_ops, 8, 82, "HIGH FREQ", FM_RENDER_LABEL);
        fm_render_text(&elk_render_ops, 8, 102, high_hz, FM_RENDER_VALUE);
        fm_render_text(&elk_render_ops, 68, 82, "HIGH LEVEL",
                       FM_RENDER_LABEL);
        starter_int_text(starter_ensemble_high_level, value);
        fm_render_text(&elk_render_ops, 68, 102, value, FM_RENDER_VALUE);
        fm_render_text(&elk_render_ops, 8, 140, "LOW FREQ", FM_RENDER_LABEL);
        fm_render_text(&elk_render_ops, 8, 160, low_hz, FM_RENDER_VALUE);
        fm_render_text(&elk_render_ops, 68, 140, "LOW LEVEL",
                       FM_RENDER_LABEL);
        starter_int_text(starter_ensemble_low_level, value);
        fm_render_text(&elk_render_ops, 68, 160, value, FM_RENDER_VALUE);
        fm_render_text(&elk_render_ops, 8, 196,
                       "TWO INDEPENDENT SINE LFOs", FM_RENDER_LABEL);
        fm_render_text(&elk_render_ops, 10, 214,
                       "K1 HFREQ / K2 HLVL / K3 LFREQ / K4 LLVL",
                       FM_RENDER_DIM);
    } else if (starter_home_page == 3u) {
        fm_render_text(&elk_render_ops, 8, 10, "STAGLINE",
                       FM_RENDER_TITLE);
        fm_render_text(&elk_render_ops, 8, 42, "DELAY LINE 1",
                       FM_RENDER_HEADING);
        fm_render_text(&elk_render_ops, 8, 82, "LEVEL", FM_RENDER_LABEL);
        starter_int_text(starter_ensemble_line1_level, value);
        fm_render_text(&elk_render_ops, 8, 102, value, FM_RENDER_VALUE);
        fm_render_text(&elk_render_ops, 68, 82, "PAN", FM_RENDER_LABEL);
        starter_int_text(starter_ensemble_line1_pan, value);
        fm_render_text(&elk_render_ops, 68, 102, value, FM_RENDER_VALUE);
        fm_render_text(&elk_render_ops, 128, 82, "EQ", FM_RENDER_LABEL);
        fm_render_text(&elk_render_ops, 128, 102,
                       starter_ensemble_line1_eq ? "EQ2" : "EQ1",
                       FM_RENDER_VALUE);
        fm_render_text(&elk_render_ops, 8, 196,
                       "STEREO DELAY-LINE VOICING", FM_RENDER_LABEL);
        fm_render_text(&elk_render_ops, 10, 214,
                       "K1 LEVEL / K2 PAN / K3 EQ",
                       FM_RENDER_DIM);
    } else if (starter_home_page == 4u) {
        fm_render_text(&elk_render_ops, 8, 10, "STAGLINE",
                       FM_RENDER_TITLE);
        fm_render_text(&elk_render_ops, 8, 42, "DELAY LINE 2",
                       FM_RENDER_HEADING);
        fm_render_text(&elk_render_ops, 8, 82, "LEVEL", FM_RENDER_LABEL);
        starter_int_text(starter_ensemble_line2_level, value);
        fm_render_text(&elk_render_ops, 8, 102, value, FM_RENDER_VALUE);
        fm_render_text(&elk_render_ops, 68, 82, "PAN", FM_RENDER_LABEL);
        starter_int_text(starter_ensemble_line2_pan, value);
        fm_render_text(&elk_render_ops, 68, 102, value, FM_RENDER_VALUE);
        fm_render_text(&elk_render_ops, 128, 82, "EQ", FM_RENDER_LABEL);
        fm_render_text(&elk_render_ops, 128, 102,
                       starter_ensemble_line2_eq ? "EQ2" : "EQ1",
                       FM_RENDER_VALUE);
        fm_render_text(&elk_render_ops, 8, 196,
                       "STEREO DELAY-LINE VOICING", FM_RENDER_LABEL);
        fm_render_text(&elk_render_ops, 10, 214,
                       "K1 LEVEL / K2 PAN / K3 EQ",
                       FM_RENDER_DIM);
    } else if (starter_home_page == 5u) {
        fm_render_text(&elk_render_ops, 8, 10, "STAGLINE",
                       FM_RENDER_TITLE);
        fm_render_text(&elk_render_ops, 8, 42, "DELAY LINE 3",
                       FM_RENDER_HEADING);
        fm_render_text(&elk_render_ops, 8, 82, "LEVEL", FM_RENDER_LABEL);
        starter_int_text(starter_ensemble_line3_level, value);
        fm_render_text(&elk_render_ops, 8, 102, value, FM_RENDER_VALUE);
        fm_render_text(&elk_render_ops, 68, 82, "PAN", FM_RENDER_LABEL);
        starter_int_text(starter_ensemble_line3_pan, value);
        fm_render_text(&elk_render_ops, 68, 102, value, FM_RENDER_VALUE);
        fm_render_text(&elk_render_ops, 128, 82, "EQ", FM_RENDER_LABEL);
        fm_render_text(&elk_render_ops, 128, 102,
                       starter_ensemble_line3_eq ? "EQ2" : "EQ1",
                       FM_RENDER_VALUE);
        fm_render_text(&elk_render_ops, 8, 196,
                       "STEREO DELAY-LINE VOICING", FM_RENDER_LABEL);
        fm_render_text(&elk_render_ops, 10, 214,
                       "K1 LEVEL / K2 PAN / K3 EQ",
                       FM_RENDER_DIM);
    } else {
        /* The root HOME title is long enough to overlap the standard
         * centered page indicator, so keep this product-local indicator at
         * the upper-right without changing the shared Foundation renderer. */
        fm_render_text(&elk_render_ops, 208, 10, "1",
                       FM_RENDER_SMALL_VALUE);
        fm_render_text(&elk_render_ops, 220, 10, "/", FM_RENDER_LABEL);
        fm_render_text(&elk_render_ops, 226, 10, "6",
                       FM_RENDER_SMALL_VALUE);
        static const char *const arp_type_names[] = {
            "UP", "DOWN", "P-P", "RANDOM"
        };
        const char *phaser = library_fx.slots[
            FM_LIBRARY_FX_SLOT_RAD_BONE].enabled ? "ACTIVE" : "BYPASS";
        const char *tremolo = library_fx.slots[
            FM_LIBRARY_FX_SLOT_TREMOLO].enabled ? "ACTIVE" : "BYPASS";
        const StarterFingerbotChord *chord =
            &starter_fingerbot_chords[starter_fingerbot_chord];
        char spread[12];

        starter_spread_text(spread);

        fm_render_text(&elk_render_ops, 8, 10,
                       "SELECT: TOGGLE FINGERBOT",
                       FM_RENDER_TITLE);
        fm_render_text(&elk_render_ops, 8, 42, APP_NAME, FM_RENDER_HEADING);
        fm_render_text(&elk_render_ops, 8, 82, "AUTO", FM_RENDER_LABEL);
        fm_render_text(&elk_render_ops, 8, 100,
                       starter_fingerbot ? "ON" : "OFF", FM_RENDER_VALUE);
        fm_render_text(&elk_render_ops, 68, 82, "PHASER",
                       FM_RENDER_LABEL);
        fm_render_text(&elk_render_ops, 68, 100, phaser, FM_RENDER_VALUE);
        fm_render_text(&elk_render_ops, 128, 82, "TREMOLO",
                       FM_RENDER_LABEL);
        fm_render_text(&elk_render_ops, 128, 100, tremolo, FM_RENDER_VALUE);
        fm_render_text(&elk_render_ops, 188, 82, "DECAY", FM_RENDER_LABEL);
        starter_int_text(starter_controls[3], value);
        fm_render_text(&elk_render_ops, 188, 100, value, FM_RENDER_VALUE);
        fm_render_text(&elk_render_ops, 8, 130, "CHORD",
                       FM_RENDER_LABEL);
        fm_render_text(&elk_render_ops, 8, 148, chord->label, FM_RENDER_VALUE);
        fm_render_text(&elk_render_ops, 88, 130, "SPREAD", FM_RENDER_LABEL);
        fm_render_text(&elk_render_ops, 88, 148, spread, FM_RENDER_VALUE);
        fm_render_text(&elk_render_ops, 168, 130, "DIRECTION",
                       FM_RENDER_LABEL);
        fm_render_text(&elk_render_ops, 168, 148,
                       arp_type_names[starter_arpeggiator.type],
                       FM_RENDER_VALUE);
        {
            static const uint8_t white_keys[16] = PLAT_WHITE_KEYS;
            static const uint8_t black_keys[11] = PLAT_BLACK_KEYS;
            static const uint8_t black_after_white[11] = {
                1u, 2u, 3u, 5u, 6u, 8u, 9u, 10u, 12u, 13u, 15u
            };
            const int32_t key_x = 16;
            const int32_t key_y = 184;
            const int32_t key_w = 13;
            const int32_t key_h = 32;
            const int32_t black_w = 8;
            const uint32_t key_mask = starter_input.touch_keys
                | starter_fingerbot_home_keys();

            for (uint32_t white = 0u; white < 16u; ++white) {
                uint8_t key = white_keys[white];
                uint32_t color = key_mask & (1u << key) ? C_HI : C_WHITE;
                cv_rect(key_x + (int32_t)white * key_w, key_y,
                        key_w - 1, key_h, color);
            }
            for (uint32_t black = 0u; black < 11u; ++black) {
                uint8_t key = black_keys[black];
                uint32_t color = key_mask & (1u << key) ? C_HI : C_BLACK;
                cv_rect(key_x + (int32_t)black_after_white[black] * key_w
                            - black_w / 2,
                        key_y, black_w, 18, color);
            }
        }
        {
            const char *fingerbot_label = "FINGERBOT: ";
            const char *fingerbot_value = starter_fingerbot ? "ON" : "OFF";
            const char *arp_label = "ARP: ";
            const char *arp_value = starter_arp_enabled ? "ON" : "OFF";
            const int32_t status_y = 222;
            const int32_t status_margin = 8;
            int32_t fingerbot_x = status_margin;
            int32_t arp_x = FM_DISPLAY_WIDTH - status_margin
                - text_w(&FONT_XS, arp_label)
                - text_w(&FONT_XS, arp_value);

            fm_render_text(&elk_render_ops, fingerbot_x, status_y,
                           fingerbot_label, FM_RENDER_LABEL);
            fingerbot_x += text_w(&FONT_XS, fingerbot_label);
            fm_render_text(&elk_render_ops, fingerbot_x, status_y,
                           fingerbot_value, FM_RENDER_VALUE);
            fm_render_text(&elk_render_ops, arp_x, status_y,
                           arp_label, FM_RENDER_LABEL);
            arp_x += text_w(&FONT_XS, arp_label);
            fm_render_text(&elk_render_ops, arp_x, status_y,
                           arp_value, FM_RENDER_VALUE);
        }
    }
    fm_render_end(&elk_render_ops);
}

static void starter_update_lights(void)
{
    const uint32_t all_buttons = (1u << NB) - 1u;
    const uint32_t all_keys = (1u << NKEYS) - 1u;
    uint32_t bright_buttons = 0u;
    const int octave_min = starter_dev ? THE_ELK_DEV_OCTAVE_MIN
                                       : THE_ELK_OCTAVE_MIN;
    const int octave_max = starter_dev ? THE_ELK_DEV_OCTAVE_MAX
                                       : THE_ELK_OCTAVE_MAX;
    uint32_t fingerbot_keys = 0u;

    if (starter_fingerbot) {
        int base_note = 53 + 12 * (int)starter_dev_state.octave;
        if (starter_arp_enabled) {
            for (uint32_t index = 0u;
                 index < starter_fingerbot_note_count; ++index) {
                int key;

                if (!(starter_fingerbot_arp_played_mask
                      & (1u << index)))
                    continue;
                key = (int)starter_fingerbot_notes[index] - base_note;
                if (key >= 0 && key < NKEYS)
                    fingerbot_keys |= 1u << (uint32_t)key;
            }
        } else {
            for (uint32_t index = 0u;
                 index < starter_fingerbot_note_count; ++index) {
                int key = (int)starter_fingerbot_notes[index] - base_note;
                if (key >= 0 && key < NKEYS)
                    fingerbot_keys |= 1u << (uint32_t)key;
            }
        }
    }

    if (starter_howlin_active)
        bright_buttons |= 1u << B_HOME;
    else if (starter_credits)
        bright_buttons |= (1u << B_EDIT) | (1u << B_HOME);
    else if (starter_dev)
        bright_buttons |= (1u << B_EDIT) | (1u << B_HOME)
            | (1u << B_SEL);
    else if (starter_edit)
        bright_buttons |= (1u << B_EDIT) | (1u << B_HOME)
            | (1u << B_GLO) | (1u << B_FX) | (1u << B_SEQ);
    else if (starter_seq)
        bright_buttons |= (1u << B_SEQ) | (1u << B_FX)
            | (1u << B_EDIT) | (1u << B_HOME) | (1u << B_GLO);
    else if (starter_glo)
        bright_buttons |= (1u << B_GLO) | (1u << B_HOME)
            | (1u << B_EDIT) | (1u << B_FX) | (1u << B_SEQ);
    else if (starter_home_page)
        bright_buttons |= (1u << B_HOME) | (1u << B_EDIT)
            | (1u << B_GLO) | (1u << B_FX) | (1u << B_SEQ);
    else if (starter_fx)
        bright_buttons |= (1u << B_FX) | (1u << B_HOME)
            | (1u << B_SEL) | (1u << B_EDIT) | (1u << B_GLO)
            | (1u << B_SEQ);
    else
        bright_buttons |= (1u << B_HOME) | (1u << B_EDIT) | (1u << B_GLO)
            | (1u << B_FX) | (1u << B_SEQ);
    if (starter_arp_enabled && !starter_howlin_active && !starter_credits
        && !starter_dev)
        bright_buttons |= 1u << B_ARP;
    fm_led_compose(&starter_leds, all_buttons, all_keys, bright_buttons,
                   fingerbot_keys, 0u, 1);
    fm_led_range_indicate(&starter_leds, starter_dev_state.octave,
                          octave_min, octave_max,
                          1u << B_OCTDN, 1u << B_OCTUP);
    plat_lights(starter_leds.bright_buttons, starter_leds.bright_keys,
                starter_leds.dim_buttons, starter_leds.dim_keys,
                starter_leds.enabled);
    plat_lights_mid(starter_leds.mid_buttons, starter_leds.mid_keys);
}

void app_init(void)
{
    fm_dev_init(&starter_dev_state, FM_DEV_PAGE_COUNT,
                FM_DEV_CAP_MIDI | FM_DEV_CAP_KEYBED | FM_DEV_CAP_OCTAVE,
                THE_ELK_DEV_OCTAVE_MIN, THE_ELK_DEV_OCTAVE_MAX,
                THE_ELK_OCTAVE_DEFAULT);
    starter_display = (FmDisplayState){0};
    starter_gestures = (FmGestureRouter){0};
    starter_leds = (FmLedFrame){0};
    starter_input = (FmInputPump){0};
    fm_note_tracker_init(&starter_notes);
    {
        const FmArpOutput output = {
            starter_arp_note, starter_arp_silence, 0
        };
        fm_arp_init(&starter_arpeggiator, 120u, FM_ARP_CLOCK_INTERNAL,
                    1u, FM_ARP_TYPE_UP, output);
    }
    fm_string_engine_init(&string_engine);
    fm_mono_voice_init(&bass_voice);
    fm_elkorus_init(&ensemble);
    fm_library_fx_init(&library_fx, 48000u);
    fm_main_output_init(&main_output);
    starter_output_peak = 0;
    starter_output_clip = 0u;
    for (uint32_t role = 0; role < NE; ++role)
        starter_encoder_acceleration[role] = (FmEncoderAcceleration){0};
    starter_controls[0] = 127u;
    starter_controls[1] = 48u;
    starter_controls[2] = 64u;
    starter_controls[3] = 32u;
    starter_ensemble_gain = 64u;
    starter_ensemble_phase = 0u;
    starter_ensemble_high_rate = 10u;
    starter_ensemble_high_level = 32u;
    starter_ensemble_low_rate = 0u;
    starter_ensemble_low_level = 64u;
    starter_ensemble_line1_level = 64u;
    starter_ensemble_line1_pan = 7u;
    starter_ensemble_line1_eq = 0u;
    starter_ensemble_line2_level = 97u;
    starter_ensemble_line2_pan = 64u;
    starter_ensemble_line2_eq = 0u;
    starter_ensemble_line3_level = 86u;
    starter_ensemble_line3_pan = 121u;
    starter_ensemble_line3_eq = 0u;
    {
        const FmInputCallbacks callbacks = {
            starter_input_note, starter_input_cc,
            starter_input_realtime, starter_input_panic
        };
        fm_input_pump_init(&starter_input, &starter_notes, NKEYS,
                           starter_key_to_note, 0, callbacks, 0);
        fm_input_pump_set_midi_policy(
            &starter_input,
            (FmMidiNoteRange){THE_ELK_NOTE_MIN, THE_ELK_NOTE_MAX},
            FM_MIDI_CHANNEL_OMNI, FM_MIDI_INPUT_ALL, 0);
    }
    starter_boot_sampled = 0u;
    starter_dev = 0u;
    starter_credits = 0u;
    starter_edit = 0u;
    starter_glo = 0u;
    starter_glo_page = 0u;
    starter_midi_channel_slot = 0u;
    starter_seq = 0u;
    starter_fx = 0u;
    starter_fx_page = 0u;
    fm_calibration_init(&starter_library_fx_calibration);
    starter_home_page = 0u;
    starter_howlin_active = 0u;
    starter_howlin_phase = THE_ELK_HOWLIN_FORWARD;
    starter_howlin_frame = 0u;
    starter_howlin_next_ms = 0u;
    starter_howlin_audio_active = 0u;
    starter_howlin_audio_clip = 0u;
    starter_howlin_audio_position = 0u;
    starter_howlin_background_only_until_ms = 0u;
    starter_arp_enabled = 0u;
    starter_arp_velocity = 127u;
    starter_arp_output_note = -1;
    starter_arp_last_ms = plat_ms();
    starter_fingerbot = 0u;
    starter_fingerbot_chord = 0u;
    starter_fingerbot_spread = THE_ELK_FINGERBOT_SPREAD_MIN;
    starter_fingerbot_root = -1;
    starter_fingerbot_velocity = 127u;
    starter_fingerbot_arp_played_mask = 0u;
    for (uint32_t index = 0u; index < THE_ELK_FINGERBOT_MAX_NOTES;
         ++index)
        starter_fingerbot_notes[index] = 0u;
    starter_fingerbot_note_count = 0u;
#ifdef FM1B_DBGSTATS
    plat_stats_enable(1);
#endif
}

void app_render(int32_t *lr, uint32_t n, uint32_t master_q12)
{
    uint32_t string_master = (master_q12 * starter_controls[0] + 63u) / 127u;

    starter_apply_midi_policy();
    starter_drain_midi();
    fm_string_engine_set_tone(&string_engine, starter_controls[2]);
    fm_string_engine_set_release(&string_engine, starter_controls[3]);
    fm_string_engine_render(&string_engine, lr, n, string_master);
    {
        uint32_t bass_master = (master_q12 * starter_controls[1] + 63u)
            / 127u;
        fm_mono_voice_set_release(&bass_voice, starter_controls[3]);
        fm_mono_voice_render(&bass_voice, lr, n, bass_master);
    }
    fm_elkorus_set_line(&ensemble, 0u, starter_ensemble_line1_level,
                        starter_ensemble_line1_pan,
                        starter_ensemble_line1_eq);
    fm_elkorus_set_line(&ensemble, 1u, starter_ensemble_line2_level,
                        starter_ensemble_line2_pan,
                        starter_ensemble_line2_eq);
    fm_elkorus_set_line(&ensemble, 2u, starter_ensemble_line3_level,
                        starter_ensemble_line3_pan,
                        starter_ensemble_line3_eq);
    fm_elkorus_process(&ensemble, lr, n, starter_ensemble_gain,
                       starter_ensemble_phase,
                       starter_ensemble_high_rate,
                       starter_ensemble_high_level,
                       starter_ensemble_low_rate,
                       starter_ensemble_low_level);
    fm_library_fx_process(&library_fx, lr, n);
    uint32_t master = master_q12 > 4096u ? 4096u : master_q12;
    for (uint32_t index = 0; index < 2u * n; ++index) {
        if (!(index & 1u)) {
            int32_t sample = starter_howlin_audio_sample(master);
            lr[index] += sample;
            lr[index + 1u] += sample;
        }
        lr[index] = fm_main_output_apply(&main_output, lr[index]);
        if (lr[index] > 8388607 || lr[index] < -8388608)
            starter_output_clip = 1u;
        {
            int32_t magnitude = lr[index] < 0 ? -lr[index] : lr[index];
            if (magnitude > starter_output_peak)
                starter_output_peak = magnitude;
        }
    }
}

void app_panic(void)
{
    app_init();
}

void app_ui_init(void)
{
    fm_touch_enable();
    lcd_fill(0, 0, FM_DISPLAY_WIDTH, FM_DISPLAY_HEIGHT, C_BLACK);
}

static void starter_draw_splash_row(const uint8_t *row, uint32_t y)
{
    uint32_t x = 0u;

    while (x < the_elk_splash_width) {
        uint32_t color_index =
            (row[x >> 1] >> ((x & 1u) * 4u)) & 0x0Fu;
        uint32_t start = x++;
        while (x < the_elk_splash_width
               && (((row[x >> 1] >> ((x & 1u) * 4u)) & 0x0Fu)
                   == color_index))
            ++x;
        cv_rect((int32_t)start, (int32_t)y, (int32_t)(x - start), 1,
                the_elk_splash_colors[color_index]);
    }
}

static void starter_draw_splash(void)
{
    static uint8_t window[4096];
    static uint8_t row[120];
    uint32_t input = 0u;
    uint32_t output = 0u;
    uint32_t window_position = 0u;
    uint32_t row_bytes = 0u;
    uint8_t control = 0u;
    uint8_t control_bits = 0u;

    cv_begin(the_elk_splash_width, the_elk_splash_height,
             the_elk_splash_colors[0]);
    while (output < the_elk_splash_packed_size
           && input < the_elk_splash_data_size) {
        if (!control_bits) {
            control = the_elk_splash_data[input++];
            control_bits = 8u;
        }
        if (control & 1u) {
            uint8_t value = the_elk_splash_data[input++];
            window[window_position] = value;
            row[row_bytes++] = value;
            window_position = (window_position + 1u) & 4095u;
            ++output;
            if (row_bytes == sizeof row) {
                starter_draw_splash_row(row, (output / sizeof row) - 1u);
                row_bytes = 0u;
            }
        } else {
            uint32_t offset =
                ((uint32_t)the_elk_splash_data[input] << 4)
                | ((uint32_t)the_elk_splash_data[input + 1u] >> 4);
            uint32_t length =
                (the_elk_splash_data[input + 1u] & 0x0Fu) + 3u;
            input += 2u;
            for (uint32_t index = 0u;
                 index < length && output < the_elk_splash_packed_size;
                 ++index) {
                uint8_t value = window[(window_position - offset) & 4095u];
                window[window_position] = value;
                row[row_bytes++] = value;
                window_position = (window_position + 1u) & 4095u;
                ++output;
                if (row_bytes == sizeof row) {
                    starter_draw_splash_row(row, (output / sizeof row) - 1u);
                    row_bytes = 0u;
                }
            }
        }
        control >>= 1;
        --control_bits;
    }
    cv_text(160, 219, &FONT_T, PRODUCT_VERSION_LABEL, C_WHITE);
    cv_blit(0, 0);
}

void app_splash(void)
{
    starter_draw_splash();
#ifndef PLAT_HOST
    fm1_delay_ms(3000u);
#endif
}

void app_redraw(void)
{
    fm_display_invalidate(&starter_display);
}

void app_frame(void)
{
    uint32_t now_ms = plat_ms();
    uint32_t elapsed_ms = now_ms - starter_arp_last_ms;

    starter_arp_last_ms = now_ms;
    if (starter_arp_enabled)
        fm_arp_tick_elapsed_ms(&starter_arpeggiator, elapsed_ms);
    if (!starter_boot_sampled) {
        starter_boot_sampled = 1u;
        if (plat_buttons() & (1u << B_EDIT))
            starter_dev = 1u;
    }
    starter_apply_midi_policy();
    fm_touch_poll();
    fm_input_pump_touch(&starter_input, fm_touch_keys());
    FmGestureEvents events = fm_gesture_update(
        &starter_gestures, plat_buttons(), 90u);
    starter_drain_encoders();
    if (!starter_howlin_active && !starter_credits && !starter_dev) {
        if (events.short_press & (1u << B_ARP))
            starter_arp_set_enabled(!starter_arp_enabled);
    }
    if (starter_howlin_active) {
        if (events.short_press & (1u << B_HOME))
            starter_howlin_stop();
    } else if (starter_credits) {
        if (events.short_press & (1u << B_HOME))
            starter_credits = 0u;
    } else if (starter_dev) {
        if (events.short_press & (1u << B_HOME))
            starter_dev = 0u;
        else if (events.short_press & (1u << B_SEL))
            fm_dev_next_page(&starter_dev_state);
        else
            starter_update_octave(events.pressed);
    } else if (starter_edit) {
        starter_update_octave(events.pressed);
        if (events.short_press & (1u << B_HOME)) {
            starter_edit = 0u;
            starter_home_page = 0u;
        }
        else if (events.short_press & (1u << B_GLO)) {
            starter_edit = 0u;
            starter_glo = 1u;
            starter_glo_page = 0u;
        } else if (events.short_press & (1u << B_SEQ)) {
            starter_edit = 0u;
            starter_seq = 1u;
        } else if (events.short_press & (1u << B_FX)) {
            starter_edit = 0u;
            starter_fx = 1u;
            starter_fx_page = 0u;
            fm_library_fx_select(&library_fx, starter_fx_page);
        }
    } else if (starter_seq) {
        starter_update_octave(events.pressed);
        if (events.short_press & (1u << B_HOME)) {
            starter_seq = 0u;
            starter_home_page = 0u;
        } else if (events.short_press & (1u << B_EDIT)) {
            starter_seq = 0u;
            starter_edit = 1u;
        }
        else if (events.short_press & (1u << B_GLO)) {
            starter_seq = 0u;
            starter_glo = 1u;
            starter_glo_page = 0u;
        } else if (events.short_press & (1u << B_FX)) {
            starter_seq = 0u;
            starter_fx = 1u;
            starter_fx_page = 0u;
            fm_library_fx_select(&library_fx, starter_fx_page);
        }
    } else if (starter_glo) {
        starter_update_octave(events.pressed);
        if (events.short_press & (1u << B_HOME)) {
            starter_glo = 0u;
            starter_home_page = 0u;
        } else if (events.short_press & (1u << B_EDIT)) {
            starter_glo = 0u;
            starter_edit = 1u;
        }
        else if (events.short_press & (1u << B_GLO))
            starter_glo_page = (starter_glo_page + 1u)
                % THE_ELK_GLO_PAGE_COUNT;
        else if (events.short_press & (1u << B_SEQ)) {
            starter_glo = 0u;
            starter_seq = 1u;
        } else if (events.short_press & (1u << B_FX)) {
            starter_glo = 0u;
            starter_fx = 1u;
            starter_fx_page = 0u;
            fm_library_fx_select(&library_fx, starter_fx_page);
        }
    } else if (starter_fx) {
        starter_update_octave(events.pressed);
        if (events.short_press & (1u << B_HOME)) {
            starter_fx = 0u;
            fm_calibration_exit(&starter_library_fx_calibration);
            starter_home_page = 0u;
        }
        else if (events.short_press & (1u << B_EDIT)) {
            starter_fx = 0u;
            fm_calibration_exit(&starter_library_fx_calibration);
            starter_edit = 1u;
        }
        else if (events.short_press & (1u << B_FX)) {
            if (fm_calibration_active(&starter_library_fx_calibration)) {
                fm_calibration_exit(&starter_library_fx_calibration);
            } else {
                starter_fx_page = (starter_fx_page + 1u)
                    % FM_LIBRARY_FX_SLOT_COUNT;
                fm_library_fx_select(&library_fx, starter_fx_page);
            }
        } else if (events.short_press & (1u << B_GLO)) {
            starter_fx = 0u;
            fm_calibration_exit(&starter_library_fx_calibration);
            starter_glo = 1u;
            starter_glo_page = 0u;
        } else if (events.short_press & (1u << B_SEQ)) {
            starter_fx = 0u;
            fm_calibration_exit(&starter_library_fx_calibration);
            starter_seq = 1u;
        } else if (events.short_press & (1u << B_SEL))
            fm_calibration_advance(&starter_library_fx_calibration,
                                   starter_library_fx_descriptor());
    } else if (starter_home_page) {
        starter_update_octave(events.pressed);
        if (events.short_press & (1u << B_HOME))
            starter_home_page = (starter_home_page + 1u)
                % THE_ELK_HOME_PAGE_COUNT;
        else if (events.short_press & (1u << B_EDIT)) {
            starter_home_page = 0u;
            starter_edit = 1u;
        }
        else if (events.short_press & (1u << B_GLO)) {
            starter_home_page = 0u;
            starter_glo = 1u;
            starter_glo_page = 0u;
        } else if (events.short_press & (1u << B_SEQ)) {
            starter_home_page = 0u;
            starter_seq = 1u;
        } else if (events.short_press & (1u << B_FX)) {
            starter_home_page = 0u;
            starter_fx = 1u;
            starter_fx_page = 0u;
            fm_library_fx_select(&library_fx, starter_fx_page);
        }
    } else if (events.short_press & (1u << B_HOME)) {
        starter_home_page = 1u;
    } else if (events.short_press & (1u << B_GLO)) {
        starter_glo = 1u;
        starter_glo_page = 0u;
    } else if (events.short_press & (1u << B_SEQ)) {
        starter_seq = 1u;
    } else if (events.short_press & (1u << B_FX)) {
        starter_fx = 1u;
        starter_fx_page = 0u;
        fm_library_fx_select(&library_fx, starter_fx_page);
    } else if (events.long_press & (1u << B_LFO)) {
        starter_howlin_start();
    } else if (events.pressed & (1u << B_LFO)) {
        /* LFO is reserved for the hidden Easter egg on the root page. */
    } else if (events.long_press & (1u << B_EDIT)) {
        starter_credits = 1u;
    } else if (events.short_press & (1u << B_EDIT)) {
        starter_edit = 1u;
    } else {
        starter_update_octave(events.pressed);
    }
    starter_howlin_tick(plat_ms());
    starter_update_lights();
    starter_draw();
}

void app_input_only(void) {}
void app_say(const char *a, const char *b) { (void)a; (void)b; }

int app_expect(const char *what, int *got)
{
    if (!what || !got)
        return 0;
    if (what[0] == 'a' && what[1] == 'p' && what[2] == 'p'
        && what[3] == '_' && what[4] == 'n' && what[5] == 'a'
        && what[6] == 'm' && what[7] == 'e' && what[8] == 0) {
        *got = 10;
        return 1;
    }
    if (what[0] == 'n' && what[1] == 'o' && what[2] == 't'
        && what[3] == 'e' && what[4] == 0) {
        *got = starter_dev_state.note;
        return 1;
    }
    if (!__builtin_strcmp(what, "dev_ui")) {
        *got = starter_dev;
        return 1;
    }
    if (!__builtin_strcmp(what, "dev_page")) {
        *got = starter_dev_state.page;
        return 1;
    }
    if (!__builtin_strcmp(what, "credits_page")) {
        *got = starter_credits;
        return 1;
    }
    if (!__builtin_strcmp(what, "howlin_active")) {
        *got = starter_howlin_active;
        return 1;
    }
    if (!__builtin_strcmp(what, "howlin_frame")) {
        *got = starter_howlin_frame + 1u;
        return 1;
    }
    if (!__builtin_strcmp(what, "howlin_home_led")) {
        *got = (starter_leds.bright_buttons & (1u << B_HOME)) != 0u;
        return 1;
    }
    if (!__builtin_strcmp(what, "howlin_audio_active")) {
        *got = starter_howlin_audio_active;
        return 1;
    }
    if (!__builtin_strcmp(what, "howlin_audio_position")) {
        *got = starter_howlin_audio_position > 0u
            ? (int)starter_howlin_audio_position : 0;
        return 1;
    }
    if (!__builtin_strcmp(what, "arp_active")) {
        *got = starter_arp_enabled;
        return 1;
    }
    if (!__builtin_strcmp(what, "arp_held")) {
        *got = fm_arp_held_count(&starter_arpeggiator);
        return 1;
    }
    if (!__builtin_strcmp(what, "arp_note")) {
        *got = fm_arp_note(&starter_arpeggiator);
        return 1;
    }
    if (!__builtin_strcmp(what, "arp_steps")) {
        *got = fm_arp_steps(&starter_arpeggiator);
        return 1;
    }
    if (!__builtin_strcmp(what, "arp_led")) {
        *got = (starter_leds.bright_buttons & (1u << B_ARP)) != 0u;
        return 1;
    }
    if (!__builtin_strcmp(what, "fingerbot_active")) {
        *got = starter_fingerbot;
        return 1;
    }
    if (!__builtin_strcmp(what, "fingerbot_chord")) {
        *got = starter_fingerbot_chord;
        return 1;
    }
    if (!__builtin_strcmp(what, "fingerbot_root")) {
        *got = starter_fingerbot_root;
        return 1;
    }
    if (!__builtin_strcmp(what, "fingerbot_chord_count")) {
        *got = starter_fingerbot_note_count;
        return 1;
    }
    if (!__builtin_strcmp(what, "fingerbot_arp_held_count")) {
        uint32_t mask = starter_fingerbot_arp_played_mask;
        int count = 0;
        while (mask) {
            count += (int)(mask & 1u);
            mask >>= 1;
        }
        *got = count;
        return 1;
    }
    if (!__builtin_strcmp(what, "fingerbot_note0")) {
        *got = starter_fingerbot_note_count > 0u
            ? starter_fingerbot_notes[0] : -1;
        return 1;
    }
    if (!__builtin_strcmp(what, "fingerbot_note1")) {
        *got = starter_fingerbot_note_count > 1u
            ? starter_fingerbot_notes[1] : -1;
        return 1;
    }
    if (!__builtin_strcmp(what, "fingerbot_note2")) {
        *got = starter_fingerbot_note_count > 2u
            ? starter_fingerbot_notes[2] : -1;
        return 1;
    }
    if (!__builtin_strcmp(what, "fingerbot_note3")) {
        *got = starter_fingerbot_note_count > 3u
            ? starter_fingerbot_notes[3] : -1;
        return 1;
    }
    if (!__builtin_strcmp(what, "fingerbot_note4")) {
        *got = starter_fingerbot_note_count > 4u
            ? starter_fingerbot_notes[4] : -1;
        return 1;
    }
    if (!__builtin_strcmp(what, "fingerbot_note5")) {
        *got = starter_fingerbot_note_count > 5u
            ? starter_fingerbot_notes[5] : -1;
        return 1;
    }
    if (!__builtin_strcmp(what, "fingerbot_note6")) {
        *got = starter_fingerbot_note_count > 6u
            ? starter_fingerbot_notes[6] : -1;
        return 1;
    }
    if (!__builtin_strcmp(what, "seq_led")) {
        *got = (starter_leds.bright_buttons & (1u << B_SEQ)) != 0u;
        return 1;
    }
    if (!__builtin_strcmp(what, "home_led")) {
        *got = (starter_leds.bright_buttons & (1u << B_HOME)) != 0u;
        return 1;
    }
    if (!__builtin_strcmp(what, "glo_led")) {
        *got = (starter_leds.bright_buttons & (1u << B_GLO)) != 0u;
        return 1;
    }
    if (!__builtin_strcmp(what, "edit_page")) {
        *got = starter_edit;
        return 1;
    }
    if (!__builtin_strcmp(what, "edit_led")) {
        *got = (starter_leds.bright_buttons & (1u << B_EDIT)) != 0u;
        return 1;
    }
    if (!__builtin_strcmp(what, "edit_page_number")) {
        *got = starter_edit ? 1 : 0;
        return 1;
    }
    if (!__builtin_strcmp(what, "edit_page_count")) {
        *got = starter_edit ? 1 : 0;
        return 1;
    }
    if (!__builtin_strcmp(what, "edit_strings_level")) {
        *got = starter_controls[0];
        return 1;
    }
    if (!__builtin_strcmp(what, "edit_bass_level")) {
        *got = starter_controls[1];
        return 1;
    }
    if (!__builtin_strcmp(what, "edit_tone")) {
        *got = starter_controls[2];
        return 1;
    }
    if (!__builtin_strcmp(what, "edit_decay")) {
        *got = starter_controls[3];
        return 1;
    }
    if (!__builtin_strcmp(what, "seq_page")) {
        *got = starter_seq;
        return 1;
    }
    if (!__builtin_strcmp(what, "seq_page_number")) {
        *got = starter_seq ? 1 : 0;
        return 1;
    }
    if (!__builtin_strcmp(what, "seq_page_count")) {
        *got = starter_seq ? 1 : 0;
        return 1;
    }
    if (!__builtin_strcmp(what, "fingerbot_spread")) {
        *got = starter_fingerbot_spread;
        return 1;
    }
    if (!__builtin_strcmp(what, "fingerbot_target_count")) {
        *got = starter_fingerbot_target_count(
            &starter_fingerbot_chords[starter_fingerbot_chord]);
        return 1;
    }
    if (!__builtin_strcmp(what, "fingerbot_led_keys")) {
        *got = starter_leds.bright_keys;
        return 1;
    }
    if (!__builtin_strcmp(what, "fingerbot_led_key_count")) {
        uint32_t keys = starter_leds.bright_keys;
        int count = 0;
        while (keys) {
            count += (int)(keys & 1u);
            keys >>= 1;
        }
        *got = count;
        return 1;
    }
    if (!__builtin_strcmp(what, "glo_page")) {
        *got = starter_glo;
        return 1;
    }
    if (!__builtin_strcmp(what, "glo_page_number")) {
        *got = starter_glo ? starter_glo_page + 1u : 0;
        return 1;
    }
    if (!__builtin_strcmp(what, "glo_page_count")) {
        *got = starter_glo ? THE_ELK_GLO_PAGE_COUNT : 0;
        return 1;
    }
    if (!__builtin_strcmp(what, "midi_tempo")) {
        *got = starter_arpeggiator.tempo;
        return 1;
    }
    if (!__builtin_strcmp(what, "midi_channel")) {
        *got = starter_midi_channel_slot;
        return 1;
    }
    if (!__builtin_strcmp(what, "midi_clock_source")) {
        *got = starter_arpeggiator.clock_source;
        return 1;
    }
    if (!__builtin_strcmp(what, "midi_clock_rate")) {
        *got = starter_arpeggiator.clock_rate;
        return 1;
    }
    if (!__builtin_strcmp(what, "arp_type")) {
        *got = starter_arpeggiator.type;
        return 1;
    }
    if (!__builtin_strcmp(what, "fx_page")) {
        *got = starter_fx;
        return 1;
    }
    if (!__builtin_strcmp(what, "fx_page_number")) {
        *got = starter_fx ? starter_fx_page + 1u : 0;
        return 1;
    }
    if (!__builtin_strcmp(what, "home_page_number")) {
        *got = starter_home_page ? starter_home_page + 1u : 1u;
        return 1;
    }
    if (!__builtin_strcmp(what, "home_page_count")) {
        *got = THE_ELK_HOME_PAGE_COUNT;
        return 1;
    }
    if (!__builtin_strcmp(what, "library_fx_enabled")) {
        *got = fm_library_fx_current_const(&library_fx)->enabled;
        return 1;
    }
    if (!__builtin_strcmp(what, "rad_bone_enabled")) {
        *got = library_fx.slots[FM_LIBRARY_FX_SLOT_RAD_BONE].enabled;
        return 1;
    }
    if (!__builtin_strcmp(what, "tremolo_enabled")) {
        *got = library_fx.slots[FM_LIBRARY_FX_SLOT_TREMOLO].enabled;
        return 1;
    }
    if (!__builtin_strcmp(what, "fx_cal_page")) {
        *got = starter_fx && fm_calibration_active(
            &starter_library_fx_calibration);
        return 1;
    }
    if (!__builtin_strcmp(what, "fx_cal_page_number")) {
        *got = fm_calibration_active(&starter_library_fx_calibration)
            ? starter_library_fx_calibration.page : 0;
        return 1;
    }
    if (!__builtin_strcmp(what, "fx_cal_param0")) {
        *got = fm_library_fx_current_const(&library_fx)->calibration[0];
        return 1;
    }
    if (!__builtin_strcmp(what, "library_fx_param0")) {
        *got = fm_library_fx_current_const(&library_fx)->parameters[0];
        return 1;
    }
    if (!__builtin_strcmp(what, "library_fx_param1")) {
        *got = fm_library_fx_current_const(&library_fx)->parameters[1];
        return 1;
    }
    if (!__builtin_strcmp(what, "library_fx_param2")) {
        *got = fm_library_fx_current_const(&library_fx)->parameters[2];
        return 1;
    }
    if (!__builtin_strcmp(what, "library_fx_param3")) {
        *got = fm_library_fx_current_const(&library_fx)->parameters[3];
        return 1;
    }
    if (!__builtin_strcmp(what, "stagline_page")) {
        *got = starter_home_page ? starter_home_page : 0;
        return 1;
    }
    if (!__builtin_strcmp(what, "fx_led")) {
        *got = (starter_leds.bright_buttons & (1u << B_FX)) != 0u;
        return 1;
    }
    if (!__builtin_strcmp(what, "credits_home_led")) {
        *got = (starter_leds.bright_buttons & (1u << B_HOME)) != 0u;
        return 1;
    }
    if (!__builtin_strcmp(what, "octave")) {
        *got = starter_dev_state.octave;
        return 1;
    }
    if (!__builtin_strcmp(what, "strings_level")) {
        *got = starter_controls[0];
        return 1;
    }
    if (!__builtin_strcmp(what, "solo_level")) {
        *got = starter_controls[1];
        return 1;
    }
    if (!__builtin_strcmp(what, "tone")) {
        *got = starter_controls[2];
        return 1;
    }
    if (!__builtin_strcmp(what, "decay")) {
        *got = starter_controls[3];
        return 1;
    }
    if (!__builtin_strcmp(what, "ensemble_gain")) {
        *got = starter_ensemble_gain;
        return 1;
    }
    if (!__builtin_strcmp(what, "ensemble_phase")) {
        *got = starter_ensemble_phase;
        return 1;
    }
    if (!__builtin_strcmp(what, "ensemble_high_rate")) {
        *got = starter_ensemble_high_rate;
        return 1;
    }
    if (!__builtin_strcmp(what, "ensemble_high_level")) {
        *got = starter_ensemble_high_level;
        return 1;
    }
    if (!__builtin_strcmp(what, "ensemble_low_rate")) {
        *got = starter_ensemble_low_rate;
        return 1;
    }
    if (!__builtin_strcmp(what, "ensemble_low_level")) {
        *got = starter_ensemble_low_level;
        return 1;
    }
    if (!__builtin_strcmp(what, "ensemble_line1_level")) {
        *got = starter_ensemble_line1_level;
        return 1;
    }
    if (!__builtin_strcmp(what, "ensemble_line1_pan")) {
        *got = starter_ensemble_line1_pan;
        return 1;
    }
    if (!__builtin_strcmp(what, "ensemble_line1_eq")) {
        *got = starter_ensemble_line1_eq;
        return 1;
    }
    if (!__builtin_strcmp(what, "ensemble_line2_level")) {
        *got = starter_ensemble_line2_level;
        return 1;
    }
    if (!__builtin_strcmp(what, "ensemble_line2_pan")) {
        *got = starter_ensemble_line2_pan;
        return 1;
    }
    if (!__builtin_strcmp(what, "ensemble_line2_eq")) {
        *got = starter_ensemble_line2_eq;
        return 1;
    }
    if (!__builtin_strcmp(what, "ensemble_line3_level")) {
        *got = starter_ensemble_line3_level;
        return 1;
    }
    if (!__builtin_strcmp(what, "ensemble_line3_pan")) {
        *got = starter_ensemble_line3_pan;
        return 1;
    }
    if (!__builtin_strcmp(what, "ensemble_line3_eq")) {
        *got = starter_ensemble_line3_eq;
        return 1;
    }
    if (!__builtin_strcmp(what, "main_db")) {
        *got = main_output.db;
        return 1;
    }
    if (!__builtin_strcmp(what, "main_gain_q12")) {
        *got = main_output.gain_q12;
        return 1;
    }
    if (!__builtin_strcmp(what, "string_held")) {
        *got = starter_notes.held_count;
        return 1;
    }
    if (!__builtin_strcmp(what, "string_active_voices")) {
        *got = (int)fm_string_engine_active_voices(&string_engine);
        return 1;
    }
    if (!__builtin_strcmp(what, "bass_active")) {
        *got = (int)fm_mono_voice_is_active(&bass_voice);
        return 1;
    }
    if (!__builtin_strcmp(what, "bass_note")) {
        *got = fm_mono_voice_is_active(&bass_voice)
            ? (int)fm_mono_voice_current_note(&bass_voice) : -1;
        return 1;
    }
    if (!__builtin_strcmp(what, "string_output_peak")) {
        *got = starter_output_peak;
        return 1;
    }
    if (!__builtin_strcmp(what, "string_output_clip")) {
        *got = starter_output_clip;
        return 1;
    }
    if (!__builtin_strcmp(what, "splash_contract")) {
        *got = 1;
        return 1;
    }
    if (!__builtin_strcmp(what, "build_id_visible")) {
        *got = PRODUCT_BUILD_ID[0] != 0;
        return 1;
    }
    if (!__builtin_strcmp(what, "package_identity_visible")) {
        *got = PRODUCT_PACKAGE_ID[0] != 0;
        return 1;
    }
    return 0;
}
