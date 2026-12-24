/* SPDX-License-Identifier: MPL-2.0 */
#include <stdio.h>

#include "framework/string_voice.c"

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "FAIL: %s\n", #condition); \
        return 1; \
    } \
} while (0)

int main(void)
{
    FmStringEngine engine;
    int32_t block[2u * 512u] = {0};

    fm_string_engine_init(&engine);
    CHECK(fm_string_engine_active_voices(&engine) == 0u);
    fm_string_engine_note_on(&engine, 60u, 127u);
    CHECK(fm_string_engine_active_voices(&engine) == 1u);
    fm_string_engine_render(&engine, block, 512u, 4096u);
    CHECK(engine.output_peak > 1000000);
    CHECK(engine.output_clip == 0u);

    for (uint8_t note = 36u; note < 85u; ++note)
        fm_string_engine_note_on(&engine, note, 127u);
    CHECK(fm_string_engine_active_voices(&engine) == FM_STRING_VOICE_COUNT);
    fm_string_engine_render(&engine, block, 512u, 4096u);
    CHECK(fm_string_engine_active_voices(&engine) == FM_STRING_VOICE_COUNT);
    fm_string_engine_note_off(&engine, 60u);
    fm_string_engine_render(&engine, block, 512u, 4096u);
    CHECK(fm_string_engine_active_voices(&engine) == FM_STRING_VOICE_COUNT - 1u);
    fm_string_engine_panic(&engine);
    CHECK(fm_string_engine_active_voices(&engine) == 0u);
    return 0;
}
