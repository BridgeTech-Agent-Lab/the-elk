/* SPDX-License-Identifier: MPL-2.0 */
#include <stdio.h>

#include "framework/mono_voice.c"

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "FAIL: %s\n", #condition); \
        return 1; \
    } \
} while (0)

int main(void)
{
    FmMonoVoice voice;
    int32_t block[2u * 512u] = {0};

    fm_mono_voice_init(&voice);
    CHECK(!fm_mono_voice_is_active(&voice));
    fm_mono_voice_note_on(&voice, 60u, 127u);
    CHECK(fm_mono_voice_is_active(&voice));
    CHECK(fm_mono_voice_current_note(&voice) == 60u);
    fm_mono_voice_note_on(&voice, 64u, 127u);
    CHECK(fm_mono_voice_current_note(&voice) == 60u);
    fm_mono_voice_note_on(&voice, 48u, 127u);
    CHECK(fm_mono_voice_current_note(&voice) == 48u);
    fm_mono_voice_note_off(&voice, 48u);
    CHECK(fm_mono_voice_current_note(&voice) == 60u);
    fm_mono_voice_note_off(&voice, 60u);
    CHECK(fm_mono_voice_current_note(&voice) == 64u);
    fm_mono_voice_render(&voice, block, 128u, 4096u);
    fm_mono_voice_note_off(&voice, 64u);
    for (uint32_t block_count = 0u; block_count < 4u; ++block_count)
        fm_mono_voice_render(&voice, block, 512u, 4096u);
    CHECK(!fm_mono_voice_is_active(&voice));

    fm_mono_voice_init(&voice);
    fm_mono_voice_set_release(&voice, 127u);
    fm_mono_voice_note_on(&voice, 60u, 127u);
    fm_mono_voice_render(&voice, block, 512u, 4096u);
    fm_mono_voice_note_off(&voice, 60u);
    for (uint32_t block_count = 0u; block_count < 79u; ++block_count)
        fm_mono_voice_render(&voice, block, 512u, 4096u);
    CHECK(!fm_mono_voice_is_active(&voice));
    return 0;
}
