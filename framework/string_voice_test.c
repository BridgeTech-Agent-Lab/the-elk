/* SPDX-License-Identifier: MPL-2.0 */
#include <stdio.h>

#include "framework/string_voice.c"

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "FAIL: %s\n", #condition); \
        return 1; \
    } \
} while (0)

static uint64_t block_rms_squared_1024(const int32_t *block)
{
    uint64_t sum = 0u;

    for (uint32_t frame = 0; frame < 1024u; ++frame) {
        int32_t sample = block[2u * frame] >> 8;
        sum += (uint64_t)((int64_t)sample * sample);
    }
    /* The fixed 1024-frame window makes division an exact bounded shift. */
    return sum >> 10;
}

int main(void)
{
    FmStringEngine engine;
    int32_t block[2u * 512u] = {0};

    fm_string_engine_init(&engine);
    CHECK(fm_string_engine_active_voices(&engine) == 0u);
    CHECK(engine.tone == 64u);
    fm_string_engine_note_on(&engine, 60u, 127u);
    CHECK(fm_string_engine_active_voices(&engine) == 1u);
    CHECK(engine.voices[0].increment[FM_STRING_BANK_WARM]
          < engine.voices[0].increment[FM_STRING_BANK_CORE]);
    CHECK(engine.voices[0].increment[FM_STRING_BANK_SHIMMER]
          > engine.voices[0].increment[FM_STRING_BANK_CORE]);
    CHECK(engine.voices[0].phase[FM_STRING_BANK_CORE] == 0u);
    CHECK(engine.voices[0].phase[FM_STRING_BANK_WARM] == 0xF8000000u);
    CHECK(engine.voices[0].phase[FM_STRING_BANK_SHIMMER] == 0x08000000u);
    fm_string_engine_render(&engine, block, 512u, 4096u);
    CHECK(engine.output_peak > 1000000);
    CHECK(engine.output_clip == 0u);

    {
        int32_t warm_block[2u * 1024u] = {0};
        int32_t bright_block[2u * 1024u] = {0};
        uint32_t difference = 0u;

        fm_string_engine_init(&engine);
        fm_string_engine_set_tone(&engine, 0u);
        fm_string_engine_note_on(&engine, 60u, 127u);
        fm_string_engine_render(&engine, block, 512u, 4096u);
        fm_string_engine_render(&engine, warm_block, 1024u, 4096u);

        fm_string_engine_init(&engine);
        fm_string_engine_set_tone(&engine, 127u);
        fm_string_engine_note_on(&engine, 60u, 127u);
        fm_string_engine_render(&engine, block, 512u, 4096u);
        fm_string_engine_render(&engine, bright_block, 1024u, 4096u);
        for (uint32_t frame = 0; frame < 1024u; ++frame) {
            int32_t delta = warm_block[2u * frame]
                - bright_block[2u * frame];
            difference += (uint32_t)(delta < 0 ? -delta : delta);
        }
        CHECK(difference > 100000u);
    }

    for (uint8_t note = 36u; note < 85u; ++note)
        fm_string_engine_note_on(&engine, note, 127u);
    CHECK(fm_string_engine_active_voices(&engine) == FM_STRING_VOICE_COUNT);
    fm_string_engine_render(&engine, block, 512u, 4096u);
    CHECK(fm_string_engine_active_voices(&engine) == FM_STRING_VOICE_COUNT);
    CHECK(engine.output_clip == 0u);
    /* Notes 36..84 fill the 20 slots; the oldest retained note is 65. */
    fm_string_engine_note_off(&engine, 65u);
    for (uint32_t block_count = 0u; block_count < 22u; ++block_count)
        fm_string_engine_render(&engine, block, 512u, 4096u);
    CHECK(fm_string_engine_active_voices(&engine) == FM_STRING_VOICE_COUNT - 1u);

    /* DECAY 127 produces a six-second tail; the short default still clears
     * promptly while the long setting keeps the voice alive. */
    fm_string_engine_init(&engine);
    fm_string_engine_set_release(&engine, 127u);
    fm_string_engine_note_on(&engine, 60u, 127u);
    fm_string_engine_render(&engine, block, 512u, 4096u);
    fm_string_engine_note_off(&engine, 60u);
    for (uint32_t block_count = 0u; block_count < 195u; ++block_count)
        fm_string_engine_render(&engine, block, 512u, 4096u);
    CHECK(fm_string_engine_active_voices(&engine) == 1u);
    for (uint32_t block_count = 0u; block_count < 333u; ++block_count)
        fm_string_engine_render(&engine, block, 512u, 4096u);
    CHECK(fm_string_engine_active_voices(&engine) == 0u);

    /* A four-note chord should retain useful energy instead of falling to
     * one quarter of a single note merely because four voices are active. */
    {
        int32_t single_block[2u * 1024u] = {0};
        int32_t chord_block[2u * 1024u] = {0};
        uint64_t single_rms_squared;
        uint64_t chord_rms_squared;

        fm_string_engine_init(&engine);
        fm_string_engine_note_on(&engine, 60u, 127u);
        fm_string_engine_render(&engine, block, 512u, 4096u);
        fm_string_engine_render(&engine, single_block, 1024u, 4096u);

        fm_string_engine_init(&engine);
        fm_string_engine_note_on(&engine, 60u, 127u);
        fm_string_engine_note_on(&engine, 64u, 127u);
        fm_string_engine_note_on(&engine, 67u, 127u);
        fm_string_engine_note_on(&engine, 71u, 127u);
        fm_string_engine_render(&engine, block, 512u, 4096u);
        fm_string_engine_render(&engine, chord_block, 1024u, 4096u);

        single_rms_squared = block_rms_squared_1024(single_block);
        chord_rms_squared = block_rms_squared_1024(chord_block);
        CHECK(chord_rms_squared * 2u >= single_rms_squared);
    }

    fm_string_engine_panic(&engine);
    CHECK(fm_string_engine_active_voices(&engine) == 0u);
    return 0;
}
