# The Elk product contract

This is the working product contract for The Elk. The original bootstrap
candidate contained safe silence only. The current development candidate adds
the fixed-point string voice, Bass/Perc layer, MAIN trim, player-facing page,
and Elkorus-inspired Ensemble described below. The first player-facing
calibration pass is complete; resource measurement, presets, and release
validation remain open.

## Product identity

The Elk is a focused cinematic string machine for the M-VAVE FM-1. It draws
from the shared character of the Roland VP-330, Solina String Ensemble, Logan
String Melody, Freeman String Symphonizer, and the Waldorf Streichfett's
immediate interface philosophy.

It is a clean-room behavioral instrument, not a circuit clone or an official
product from any of those manufacturers.

## Initial voice contract

- String section: divide-down-inspired polyphonic string voice.
- Initial simultaneous string-note target: 49 notes.
- Expansion target: 61 notes only if target CPU, RAM, and audio-stability
  measurements pass.
- Three master oscillator banks per string note, with shared pitch generation
  where practical and per-note keying/gating.
- The first bank pass uses Core at 1/2 level, Warm at 1/4 level with a
  -1/256 detune, and Shimmer at 1/4 level with a +1/256 detune. These are
  internal voice roles until the player-facing registrations are designed.
- Monophonic Bass/Perc section, normally assigned below a configurable split
  point.
- The first Bass/Perc pass uses a fixed C2 split (MIDI 36), lowest-note
  priority, retrigger on priority changes, and K2 level control. Notes below
  the split add Bass/Perc without removing the corresponding string voice.
- K3 TONE interpolates the string-bank balance from Core/Warm emphasis through
  the centered blend to Shimmer emphasis while preserving total bank level.
- The HOME page reserves K1 for Strings level, K2 for Solo/Bass level, and K3
  for Tone. The first staged FX page uses K1 for Ensemble input GAIN and K2
  for the 120/180-degree phase relationship; K4 is reserved on HOME until
  the expanded Elkorus control set is introduced in stages. Ensemble is
  full-wet in this model. The first pass uses three short modulated delay
  lines and two fixed-rate, de-phased LFOs; deeper effect controls remain
  future work. The next Ensemble revision should promote the Elkorus control
  architecture into a complete, high-headroom ear-candy design rather than
  treating the effect as a small guitar-pedal emulation.
- GLO exposes MAIN output trim from -24 dB through 0 dB. The product boots at
  -24 dB and K1 adjusts the trim while the GLO page is active.
- Explicit Bass/Perc note-priority and retrigger behavior.
- Stereo output through the signature ensemble effect.
- Stereo input routing follows the Elkorus model: delay line 1 receives left,
  delay line 2 receives a 50/50 left/right blend, and delay line 3 receives
  right. Mono sources remain compatible because both input lanes are equal.
- Safe default output level and no uncontrolled gain at boot.

The supported MIDI note range and the number of simultaneously sounding notes
are separate contracts. The FM-1's 27 physical keys do not limit external MIDI
to the same range.

## Signature effect

The first product should use one signature stereo Ensemble effect rather than a
generic FX menu. The intended model is Synthoma's Elkorus family:

- three short modulated delay lines;
- two sine LFOs with separate slow and fast roles;
- summed and de-phased modulation;
- line phase relationships suitable for 120-degree and 180-degree behavior;
- controlled line levels, tone/EQ, and stereo placement;
  - full-wet operation with safe output gain;
- input GAIN with generous internal headroom;
- independent high-LFO frequency and level;
- independent low-LFO frequency and level;
- per-line level, pan, and two-position EQ selection;
- selectable 120-degree or 180-degree phase relationship for lines 2 and 3.

The reference panel suggests that the Elkorus character comes primarily from
its complete stereo delay/modulation architecture and available headroom, not
from a deliberately imitated “mojo” component recipe. The FM-1 model should
therefore pursue behavioral and musical equivalence: dramatic, thin, phasey,
uneven, and slightly uncanny movement is welcome, while uncontrolled clipping,
painful high-frequency harshness, and listener fatigue are not.

The full control set is the target sound-design model. The FM-1 player-facing
page may still present a curated subset, with the remaining controls on DEV
pages or mapped through a later multi-page interface. Compiled defaults must
remain musical and safe, so the expanded model can deliver immediate ear
candy without requiring the player to understand every delay line.

The reusable Library may also receive standalone Phaser, Flanger, and Chorus
effects. Those modules are fallback, test, and reuse assets; The Elk does not
need to expose all of them in its first product interface if the Elkorus-style
Ensemble succeeds.

## Interface direction

The player-facing interface should be immediate and Streichfett-inspired:

- HOME page with Strings level, Solo/Bass level, Tone, and a simple MIDI
  keybed display;
- FX page family, initially with Ensemble GAIN on K1 and phase selection on
  K2, followed by independent high/low LFO frequency and level controls and
  Delay Line 1, 2, and 3 level, pan, and EQ selection;
- Bass/Perc section with mode, level, envelope, and split;
- stereo balance and master output behavior that remain safe and obvious;
- DEV pages for deeper oscillator-bank and Ensemble calibration;
- presets later, after the voice and Ensemble behavior are stable.

## Validation gates

Before a public release, host and hardware evidence must cover:

1. held-note count at the selected 49- or 61-note target;
2. note-on/off, retrigger, split, and Bass/Perc priority behavior;
3. three-bank tuning, phase, and detune behavior;
4. stereo Ensemble movement and mono compatibility;
5. CPU deadline, RAM, output level, and clipping behavior;
6. USB/headphone recording at safe physical volume; and
7. mirror captures for every player-facing page.

## Calibration record

The first Stagline calibration pass used MAIN at -24 dB, Ensemble GAIN 64,
120-degree phase, and EQ1 on all three delay lines. The accepted balanced
candidate was `27-balanced-dl2-center.wav`:

- Delay Line 1: level 98, pan 7, EQ1;
- Delay Line 2: level 127, pan 64, EQ1; and
- Delay Line 3: level 112, pan 121, EQ1.

The preceding candidate was 7.19 dB louder on the right channel. Centering
Delay Line 2 reduced the measured imbalance to 0.80 dB while retaining a
clearly stereo output. Neither candidate clipped, and the 27-second capture
remained balanced across its full duration. These settings are now the
compiled Stagline defaults and are the reference point for future changes.

The calibration result is an electrical balance reference, not a requirement
that every future sound be narrow or centered. A later preset may deliberately
use a wider or asymmetric image, but it should be labeled and measured as an
intentional voicing choice.

## Current development status

The 49-voice string engine, C2 Bass/Perc split, three-bank TONE control,
Elkorus-inspired stereo Ensemble, safe `-24 dB` boot trim, and GLO MAIN trim
page have passed native and hardware/audio checks. The first five FX family
pages now expose Ensemble GAIN/phase, independent high/low LFO frequency/level
controls, and all three delay-line level/pan/EQ controls. The Ensemble's
full-wet recordings are clean after interpolation hardening and wet-path
headroom normalization. The calibrated defaults are now in the runtime and
native expectations. The next gates are formal resource measurement, presets,
release documentation, and a release decision.

## Engineering maintenance notes

The Howlin' Elk animation exposed a display-lifecycle requirement. Its first
renderer reused the shared canvas and called `cv_blit()` without first calling
`cv_begin()`. Foundation's `cv_begin()` performs the LCD synchronization
barrier before the canvas is reused; omitting it caused a repeatable visible
frame flash during the heavier, near-full-screen frames. The renderer now
calls `cv_begin(FM_DISPLAY_WIDTH, FM_DISPLAY_HEIGHT, C_BLACK)` before each
animation frame. The generated artwork is validated independently, and the
final elk placement is X=28, Y=10.

This is a product-local fix and does not expose the Easter egg in player-facing
documentation. Future custom animations must preserve the same canvas
synchronization and bounded-rendering rules.

## Kordbot companion direction

The Elk is a strong candidate for an Isla Instruments Kordbot controller, but
this is a future design direction rather than a current interface contract.
The proposed model is:

- PRESETS and K4 address a matrix/Etch-a-Sketch-style selector for 32 chord
  types, including major, mMaj7, and three-tone-plus-ninth families;
- a stacking polyphonic arpeggiator holds each chord note until the chord is
  formed, with SPREAD determining how many notes are emitted; and
- after chord selection, one keybed press triggers the selected chord at the
  chosen SPREAD and optionally starts the chord arpeggiator.

Before implementation, validate Kordbot MIDI behavior, chord vocabulary,
selection ergonomics, note ownership, and whether this should replace the
current Elk arpeggiator or coexist as a separate mode.
