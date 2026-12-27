Yes—Fingerbot is feasible, but the research surfaced two important corrections.

The KordBot’s Key+MOD workflow is:

1. Select a chord modifier.
2. Press a root note.
3. The unit emits the root-based chord and illuminates the chord tones on its keyboard. Its documented 32-button matrix is:

| Row | Chords |
|---|---|
| 1 | Maj, 6, 7, Maj7, 9, Maj9, Maj11, Maj13 |
| 2 | m, m6, m7, mMaj7, m7♭5, m9, m11, m13 |
| 3 | dim, dim7, 7♭5, 7♭9, sus2, sus4, 7sus2, 7sus4 |
| 4 | aug, aug7, 7#5, 7#9, 3tone, 3tone+9, 6/9, 9sus4 |

[KordBot beta user guide](https://www.islainstruments.com/files/KordBot-Manual_beta.pdf#page=8), [chord layout](https://www.islainstruments.com/files/KordBot-Manual_beta.pdf#page=1)

The important correction is Chord Spread. The documentation describes it as a ratio of available notes, not “one extra note per click.” At zero, the normal chord is played; higher values add notes from higher octaves; 100% uses all available notes across up to three octaves. Therefore, your 0–16 control should be 17 quantized spread positions mapped across that range. We should not assume that 16 always means exactly 19 notes. [KordBot spread documentation](https://www.islainstruments.com/files/KordBot-Manual_beta.pdf#page=21)

The arpeggiator operates on the expanded chord. Its note patterns select positions within the chord, so increasing Spread stretches the arpeggio across additional octaves. The KordBot also documents an EVEN behavior for making different chord sizes occupy consistent sequence lengths. [KordBot arpeggiator documentation](https://www.islainstruments.com/files/KordBot-Manual_beta.pdf#page=17)

## Fingerbot design

I recommend:

- Short SEQ toggles Fingerbot mode.
- A 6×6 visual grid shows 32 chord shapes plus four empty cells.
- K1/K2 navigate the grid.
- SEL selects the highlighted chord.
- K3 controls Spread, 0–16.
- ARP toggles chord arpeggiation.
- HOME exits Fingerbot.
- One keybed press supplies the root and triggers the selected chord.
- Releasing the root releases the generated chord.
- The existing Foundation ARP should receive the generated chord notes, rather than creating a second unrelated arpeggiator.

One important architectural fact: The Elk currently contains the generic `framework/arp.h` implementation and tests, but does not instantiate or route an ARP in `app.c`. So Fingerbot will require actual ARP integration; it is not merely a UI mode switch.

For The Elk’s split, I recommend this product-specific behavior:

- Bass/Perc receives the pressed root when it is within F0–C3.
- The generated chord tones feed the string section.
- Chord tones below C2 are folded upward by octaves into the string range.
- Chord tones above G6 are discarded.
- The 49-note string limit remains authoritative.

This preserves the pressed bass root while allowing Fingerbot chords to sound properly through the string section.

I could not find a public changelog specifically matching your BETA 4.05.06 build, so the official beta manual is the behavioral reference and your hardware remains the final authority. No code changes were made yet.
