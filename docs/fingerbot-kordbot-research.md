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

## Fingerbot chord vocabulary

The 32 labels below follow the KordBot beta guide's four-by-eight chord
layout. The interval sets are the proposed The Elk definitions: semitone
offsets from the pressed root, before octave expansion and The Elk's C2–G6
string-range clamp. They are implementation voicings, not a claim that every
KordBot shape uses these exact voicings internally.

The screen/code labels use ASCII `b` for flat because it is stable on the FM-1
font. The number in the last column is the nominal number of chord tones at
Spread 1, before range clamping.

| # | Label | Intervals from root | Base tones |
|---:|---|---|---:|
| 1 | `Maj` | `[0, 4, 7]` | 3 |
| 2 | `6` | `[0, 4, 7, 9]` | 4 |
| 3 | `7` | `[0, 4, 7, 10]` | 4 |
| 4 | `Maj7` | `[0, 4, 7, 11]` | 4 |
| 5 | `9` | `[0, 4, 7, 10, 14]` | 5 |
| 6 | `Maj9` | `[0, 4, 7, 11, 14]` | 5 |
| 7 | `Maj11` | `[0, 4, 7, 11, 14, 17]` | 6 |
| 8 | `Maj13` | `[0, 4, 7, 11, 14, 17, 21]` | 7 |
| 9 | `m` | `[0, 3, 7]` | 3 |
| 10 | `m6` | `[0, 3, 7, 9]` | 4 |
| 11 | `m7` | `[0, 3, 7, 10]` | 4 |
| 12 | `mMaj7` | `[0, 3, 7, 11]` | 4 |
| 13 | `m7b5` | `[0, 3, 6, 10]` | 4 |
| 14 | `m9` | `[0, 3, 7, 10, 14]` | 5 |
| 15 | `m11` | `[0, 3, 7, 10, 14, 17]` | 6 |
| 16 | `m13` | `[0, 3, 7, 10, 14, 17, 21]` | 7 |
| 17 | `dim` | `[0, 3, 6]` | 3 |
| 18 | `dim7` | `[0, 3, 6, 9]` | 4 |
| 19 | `7b5` | `[0, 4, 6, 10]` | 4 |
| 20 | `7b9` | `[0, 4, 7, 10, 13]` | 5 |
| 21 | `sus2` | `[0, 2, 7]` | 3 |
| 22 | `sus4` | `[0, 5, 7]` | 3 |
| 23 | `7sus2` | `[0, 2, 7, 10]` | 4 |
| 24 | `7sus4` | `[0, 5, 7, 10]` | 4 |
| 25 | `aug` | `[0, 4, 8]` | 3 |
| 26 | `aug7` | `[0, 4, 8, 11]` | 4 |
| 27 | `7#5` | `[0, 4, 8, 10]` | 4 |
| 28 | `7#9` | `[0, 4, 7, 10, 15]` | 5 |
| 29 | `3tone` | `[0, 4, 10]` | 3 |
| 30 | `3tone+9` | `[0, 4, 10, 14]` | 4 |
| 31 | `6/9` | `[0, 4, 7, 9, 14]` | 5 |
| 32 | `9sus4` | `[0, 5, 7, 10, 14]` | 5 |

`aug7` and `7#5` are intentionally distinct in this proposal: `aug7` uses
the major seventh, while `7#5` uses the dominant seventh. `3tone` and
`3tone+9` are provisional product definitions because the beta guide names
those shapes but does not publish their interval tables. They should receive
an ear/reference check before being treated as final.

For The Elk, the user-facing Spread control is implemented as 1–16. Spread 1
uses the base definition above; higher values add octave-displaced chord tones
subject to the voice-range clamp. `NOTES` reports the deterministic target
count for the selected chord and Spread; the actual runtime count can be
lower after range clamping and duplicate removal.

## Proposed 6×6 Fingerbot matrix

The proposed FM-1 layout places the 32 chord shapes in reading order and keeps
four cells empty. The empty cells are reserved for future chord types or
product functions.

|  |  |  |  |  |  |
|---|---|---|---|---|---|
| `Maj` | `6` | `7` | `Maj7` | `9` | `Maj9` |
| `Maj11` | `Maj13` | `m` | `m6` | `m7` | `mMaj7` |
| `m7♭5` | `m9` | `m11` | `m13` | `dim` | `dim7` |
| `7♭5` | `7♭9` | `sus2` | `sus4` | `7sus2` | `<empty>` |
| `7sus4` | `aug` | `aug7` | `7#5` | `7#9` | `<empty>` |
| `3tone` | `3tone+9` | `6/9` | `9sus4` | `<empty>` | `<empty>` |

This is a visual/navigation proposal; the chord definitions remain the
numbered vocabulary above. On the FM-1 display, flat labels may render with
ASCII `b` (`m7b5`, `7b5`, `7b9`) if the selected font cannot display `♭`.

## Proposed Fingerbot Spread mapping

The KordBot manual describes Chord Spread as a ratio: zero plays the normal
chord, higher values add notes from higher octaves, and 100% uses the
available notes across up to three octaves. It also makes clear that the
resulting count depends on the selected chord, so there is no single note
count that applies to every chord. [KordBot Spread documentation](https://www.islainstruments.com/files/KordBot-Manual_beta.pdf#page=21)

The Elk will use a simpler, deterministic 1–16 control:

- `N` is the selected chord's base tone count, from 3 through 7.
- `S` is the visible Spread value, from 1 through 16.
- Spread 1 is the normal chord: `N` tones.
- Spread 16 is three octave copies of the chord: `3N` tones before The Elk's
  C2–G6 range clamp and duplicate removal.
- The target count is:

  ```text
  target_notes(N, S) = N + floor(((S - 1) × 2N) / 15)
  ```

This gives a stable mapping while preserving the musical meaning of the
KordBot control. It is a The Elk design choice, not a claim that it exactly
reproduces KordBot's undisclosed internal step table.

| Base tones `N` | Spread 1 → 16 target counts |
|---:|---|
| 3 | 3, 3, 3, 4, 4, 5, 5, 5, 6, 6, 7, 7, 7, 8, 8, 9 |
| 4 | 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 12 |
| 5 | 5, 5, 6, 7, 7, 8, 9, 9, 10, 11, 11, 12, 13, 13, 14, 15 |
| 6 | 6, 6, 7, 8, 9, 10, 10, 11, 12, 13, 14, 14, 15, 16, 17, 18 |
| 7 | 7, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21 |

Therefore, at Spread 16 the nominal counts are:

- triads (`Maj`, `m`, `dim`, `sus2`, `sus4`, `aug`, `3tone`): 9 notes;
- four-tone chords: 12 notes;
- five-tone chords: 15 notes;
- six-tone chords: 18 notes; and
- seven-tone chords (`Maj13`, `m13`): 21 notes.

`NOTES` displays the target count for the selected chord and Spread.
The actual runtime count can be lower after octave expansion, range clamping,
and duplicate removal. The 21-note seven-tone endpoint is the Fingerbot
stress case. The Elk now caps the target at 20 notes to match its 20-voice
string engine; the separate Bass/Perc layer remains monophonic. The capped
Spread 16 endpoint is asserted by the host contract and has passed the native
and hardware validation path. The HOME keybed graphic follows the selected
octave and shows only active Fingerbot notes, including notes joined by
Fingerbot ARP, within its visible F-to-G range.

## Current Fingerbot MVP

- Short SEQ opens the Fingerbot page without changing Fingerbot mode.
- SELECT turns Fingerbot on or off from HOME or the Fingerbot page.
- K1 cycles the 32 chord definitions with wraparound.
- K2 controls Spread, 1–16.
- ARP toggles chord arpeggiation.
- HOME exits Fingerbot.
- One keybed press supplies the root and triggers the selected chord.
- Releasing the root releases the generated chord.
- When Fingerbot ARP is enabled, selected chord notes join one at a time in
  the selected ARP pattern, remain held after joining, and release together
  with the root; joined notes within the selected physical keybed octave
  remain illuminated.
- The existing Foundation ARP receives the generated chord notes, rather than
  Fingerbot creating a second unrelated arpeggiator. In Fingerbot ARP mode,
  each selected chord note is introduced once according to the active ARP
  pattern, remains held as later notes join, and all generated notes release
  together when the root is released. Ordinary non-Fingerbot ARP behavior is
  unchanged and continues repeating held notes.

The Elk now uses the Foundation ARP in two related ways:

1. In normal mode, ARP repeats the held keybed or MIDI notes through the
   product's ordinary Bass/Perc and string voice split.
2. When SEQ activates Fingerbot, one held root generates the selected chord;
   with ARP enabled, those generated chord notes become the ARP's held-note
   set and join one at a time through that same Foundation ARP. Once all
   selected notes have joined, they remain held until the root is released.

Fingerbot adds one product-specific note clamp on top of the ordinary voice
split. The pressed root still follows the normal F0–C3 Bass/Perc and C2–G6
string rules. Generated chord notes are folded upward by octaves until they
reach the string range, and notes that remain above G6 are discarded. This
keeps the Fingerbot chord inside The Elk's playable string range without
changing DEV mode or the normal non-Fingerbot MIDI range.

The current Fingerbot split behavior is:

- Bass/Perc receives the pressed root when it is within F0–C3.
- The generated chord tones feed the string section.
- Chord tones below C2 are folded upward by octaves into the string range.
- Chord tones above G6 are discarded.
- The 20-note string limit remains authoritative; Fingerbot target counts are
  capped at 20 before range folding and duplicate removal.

This preserves the pressed bass root while allowing Fingerbot chords to sound properly through the string section.

I could not find a public changelog specifically matching your BETA 4.05.06 build, so the official beta manual is the behavioral reference and your hardware remains the final authority. The current The Elk implementation uses the 32-entry vocabulary above with K1 selection and the documented 1–16 Spread mapping with K2 editing. The physical 6×6 matrix remains future work.
