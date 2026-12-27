# The Elk

![The Elk startup screen](docs/ui/the-elk/the-elk-splash.png)

The Elk is a 1970s-inspired stereo string machine for the M-VAVE FM-1. It is
designed for lush, layered string sounds with a dedicated bass voice and a
rich ensemble effect.

## Features

- Polyphonic string ensemble with three oscillator banks.
- Bass/Perc voice from F0 through C3, layered with strings from C2 through
  G6.
- Normal player octave access from −3 through +1, covering the physical
  F0–G6 span and booting at octave −2.
- Stereo Elkorus-inspired ensemble processing.
- Onboard keybed and MIDI input.
- Adjustable output level for headphones, USB audio, and external equipment.

DEV mode follows Foundation's note diagnostic: it displays the current note
number and name from the keybed or MIDI. It intentionally accepts the full
MIDI 0–127 range for diagnostics; normal playing remains limited to the
documented F0–G6 union.

## Controls

On the HOME page:

- K1 controls Strings level.
- K2 controls Solo/Bass level.
- K3 controls Tone.
- OCT− and OCT+ shift the playing range.

Use short FX to open the Foundation Library Rad Bone effect. Its first page
provides RATE, FEEDBACK, SHIFT, and MODE. Turn the SELECT encoder positive
to activate it or negative to bypass it. Hold FX to open the five-page
Stagline ensemble editor, which provides gain, phase, high and low modulation,
and controls for the three stereo delay lines. Use GLO to adjust the MAIN
output trim. Press SEL from GLO to open the live note-status page, which shows
the current MIDI note, octave, and the Bass/Perc and string ranges.

Hold EDIT on the HOME page to open Credits. Press HOME to leave Credits or
any other utility page.

For stereo ensemble effects, use headphones or USB audio. The built-in FM-1
speaker is mono. Start at a low listening volume.

Version 0.1.0 is an early development snapshot that preserves the current
validated instrument. The Elk remains in active development; Rad Bone
hardware/audio validation, presets, and final resource/release validation
remain open.

The Elk is an original instrument inspired by classic string machines. It is
not an exact circuit clone.

## Required Foundation inheritance

The Elk was created from the Foundation native-product starter. Its inherited
FM-1 services and the exact Foundation snapshot are recorded in
[`docs/foundation-conformance.md`](docs/foundation-conformance.md).
