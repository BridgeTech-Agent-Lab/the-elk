# The Elk product contract

This is the working product contract for The Elk. The original bootstrap
candidate contained safe silence only. The current product adds
the fixed-point string voice, Bass/Perc layer, MAIN trim, player-facing page,
and Elkorus-inspired Ensemble described below. The first player-facing
calibration pass is complete. Rad Bone is integrated as the first reusable
Foundation Library effect in The Elk, while Stagline remains a product-owned
feature family. The proven route, including Stereo Tremolo as the second
reusable Library slot, is hardware-tested. The v1.0.0 public release is
functionally complete. The current main branch contains subsequent interface
maintenance; preset storage and the physical Fingerbot button grid remain
future work.

## Product identity

The Elk is a focused cinematic string machine for the M-VAVE FM-1. It draws
from the shared character of the Roland VP-330, Solina String Ensemble, Logan
String Melody, Freeman String Symphonizer, and the Waldorf Streichfett's
immediate interface philosophy.

It is a clean-room behavioral instrument, not a circuit clone or an official
product from any of those manufacturers.

## Initial voice contract

- String section: divide-down-inspired polyphonic string voice.
- Initial simultaneous string-note target: 20 notes.
- The string engine remains capped at 20 simultaneous notes; the separate
  Bass/Perc layer remains one monophonic voice, for a maximum of 21 active
  product voices before effects.
- Three master oscillator banks per string note, with shared pitch generation
  where practical and per-note keying/gating.
- The first bank pass uses Core at 1/2 level, Warm at 1/4 level with a
  -1/256 detune, and Shimmer at 1/4 level with a +1/256 detune. These are
  internal voice roles until the player-facing registrations are designed.
- Monophonic Bass/Perc section spanning F0–C3 (MIDI 5–36 in the FM-1 C0=0
  note-label convention), with lowest-note priority, retrigger on priority
  changes, and EDIT K2 level control.
- Polyphonic string voice spanning C2–G6 (MIDI 24–79 in the FM-1 C0=0
  note-label convention). Notes C2–C3 intentionally layer Bass/Perc and
  strings.
- Normal player access accepts the union MIDI range 5–79 and exposes five
  physical F-to-G octave positions, from -4 through 0, booting at -2.
- DEV mode deliberately bypasses the product range and accepts MIDI 0–127;
  its screen follows Foundation's current-note diagnostic, showing the note
  number and name from the keybed or MIDI input.
- K3 TONE interpolates the string-bank balance from Core/Warm emphasis through
  the centered blend to Shimmer emphasis while preserving total bank level.
- The HOME page uses SELECT for Fingerbot on/off, PRESETS for the Fingerbot
  chord, ALGORITHM for Fingerbot Spread, K1 for Rad Bone phaser bypass/active,
  K2 for Stereo Tremolo bypass/active, K3 for the shared DECAY control, and K4
  for the Foundation ARP pattern. DECAY is a 0–127
  release control: strings range from approximately 250 ms to 6 seconds,
  while Bass/Perc remains bounded to approximately 25–350 ms. The one-page
  EDIT family retains K1 Strings, K2 Bass/Perc, K3 Tone, and K4 Decay as its
  active voice controls. The five-page
  Stagline HOME-family editor now exposes
  input GAIN and the 120/180-degree phase relationship, independent high/low
  LFO frequency and level, and level, pan, and EQ selection for all three
  delay lines. Stagline is full-wet in this model and uses three short
  modulated delay lines with two de-phased LFOs. The player pages label it
  `STAGLINE ENSEMBLE`.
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
to the same range. The root HOME keybed graphic follows the selected octave
and shows active Fingerbot notes, including notes joined by Fingerbot ARP, only
when they fall within that visible 27-key F-to-G window.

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

## FX ownership correction and Rad Bone integration

Stagline remains a product-owned synth feature. Its DSP, five-page control
surface, calibrated defaults, and distinctive three-line stereo behavior are
already hardware-tested. Its pages now belong to The Elk's HOME family; the
Foundation FX family is reserved for reusable Library effects.

The correction keeps the proven Stagline implementation and separates the
audio and UI ownership models:

```text
String voices + Bass/Perc
        ↓
Stagline — The Elk product feature family
        ↓
Rad Bone — Foundation Library FX slot 1
        ↓
Stereo Tremolo — Foundation Library FX slot 2
        ↓
MAIN
        ↓
FM-1 output
```

The current implementation:

1. Pins Foundation Library in the native workflow and adapts each reusable
   effect descriptor through the shared Library slot adapter without copying
   its DSP into The Elk. Adding another Library effect extends this adapter;
   it does not create a product-specific DSP path.
2. Processes the string voices and Bass/Perc, then Stagline, then the enabled
   Library slots in order (Rad Bone, then Stereo Tremolo), with MAIN
   attenuation applied last.
3. Opens the Foundation Library FX family with a short FX press. Rad Bone is
   slot 1 and Stereo Tremolo is slot 2. FX cycles the Library slots; each
   selected page exposes the four parameters supplied by its Library
   descriptor, and SELECT activates or bypasses that slot.
4. Makes the product-owned five-page Stagline editor pages 2–6 of the HOME
   family. HOME cycles through the six HOME-family pages; Stagline retains its
   existing controls and audio behavior.
5. Covers adapter defaults, parameter mapping, bypass behavior, calibration,
   ordered slot processing, and bounded processing in native tests. On either
   Library page, SEL enters that effect's calibration page, K1 adjusts its
   internal trimpot, FX returns to the normal page, and HOME exits the family.

The route has passed native and hardware/audio checks, including the Rad Bone
callback-load correction under the deliberate diagnostic stress test. The
v1.0.0 release has no unresolved audio, resource, or hardware blocker.

## Interface direction

The player-facing interface should be immediate and Streichfett-inspired:

- HOME page with direct Fingerbot, Library-effect, Decay, and ARP controls,
  plus a 27-key F-to-G display that follows the selected octave;
- short EDIT opens the one-page Foundation EDIT family with the active voice
  controls Strings, Bass/Perc, Tone, and Decay; HOME exits the page;
  EDIT, GLO, and FX remain directly reachable peers with illuminated entry
  buttons;
- short FX opens the Foundation Library FX family; FX cycles Rad Bone and
  Stereo Tremolo, with each page using the Foundation Library descriptor's
  controls;
- HOME cycles through the six-page HOME family: page 1 is the root Elk page,
  and pages 2–6 are the product-owned Stagline editor with independent
  high/low LFO frequency and level controls and Delay Line 1, 2, and 3 level,
  pan, and EQ selection;
- fixed C3 Bass/Perc behavior with EDIT K2 level control; deeper Bass/Perc
  controls remain future work;
- stereo balance and master output behavior that remain safe and obvious;
- DEV access for build identity and diagnostics; deeper voice and effect
  calibration remains product-development work;
- Credits access by holding EDIT on HOME, with HOME as the exit;
- OCT−/OCT+ remain available while the FX family is open;
- preset storage later, after the voice and Ensemble behavior are stable.

The final short-press navigation and LED contract is:

| Page | Illuminated navigation buttons |
|---|---|
| HOME page 1 | HOME, EDIT, GLO, FX, SEQ |
| HOME pages 2–6 / Stagline | HOME, EDIT, GLO, FX, SEQ |
| EDIT | EDIT, GLO, FX, HOME, SEQ |
| GLO | GLO, FX, EDIT, HOME, SEQ |
| FX | FX, GLO, EDIT, HOME, SEL, SEQ |
| SEQ/Fingerbot | SEQ, FX, EDIT, HOME, GLO |

### HOME-family classification

Stagline is a product-owned sound feature, not a reusable Foundation Library
effect. Its five editor pages are therefore HOME-family pages 2–6 rather than
a separate page family or a long-press route. The root HOME page is page 1.
Short HOME cycles through all six HOME-family pages; short EDIT, GLO, FX, and
SEQ leave the HOME family for their respective peer families. Returning with
HOME selects the root HOME page, after which HOME can cycle through Stagline
again.

This classification keeps the product-owned Stagline controls together with
the product's main sound controls while leaving the Foundation FX family for
reusable Library effects only.

## Release evidence

The v1.0.0 public release was backed by host and hardware evidence covering:

1. held-note count at the selected 20-note target;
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
remained balanced across its full duration. The current compiled defaults are
now level 64 for Delay Line 1, level 97 for Delay Line 2, and level 86 for
Delay Line 3; the accepted pans and EQ1 selections remain unchanged. These
settings are the current reference point for future changes.

The calibration result is an electrical balance reference, not a requirement
that every future sound be narrow or centered. A later preset may deliberately
use a wider or asymmetric image, but it should be labeled and measured as an
intentional voicing choice.

## Current development status

The 20-voice string engine, fixed C3 Bass/Perc split, three-bank TONE control,
Elkorus-inspired stereo Ensemble, safe `-24 dB` boot trim, GLO MAIN trim page,
and five-page Stagline interface have passed native and hardware/audio checks.
The full-wet recordings are clean after interpolation hardening and wet-path
headroom normalization. The calibrated defaults are in the runtime and native
expectations. The Foundation ARP now owns held-note repetition when the ARP
button is enabled, using the same product voice split as direct playing. Rad
Bone and Stereo Tremolo are integrated as the two
bypassable Foundation Library slots, and the adapter now processes Library
effects in full audio blocks rather than once per sample. Fingerbot is
available from SEQ as a monophonic 32-chord selector and can feed the
Foundation ARP with stacking note accumulation and held-note LEDs. This is
the v1.0.0 public release baseline; current main contains interface
maintenance after that release. Preset storage and the physical button grid
remain future work.

GLO is a two-page Foundation family: MIDI MANAGEMENT is page 1 and MAIN
OUTPUT is page 2. MIDI MANAGEMENT exposes the Foundation ARP controls for
tempo, MIDI channel, clock source, clock rate, and pattern type; GLO cycles
between the pages and HOME exits. From any GLO page, short FX opens the
Library FX family and short SEQ opens Fingerbot.

The short-press families form a direct navigation set: from any FX page,
short GLO opens MIDI MANAGEMENT and short SEQ opens Fingerbot; from the
Fingerbot SEQ page, short FX opens the Library FX family and short GLO opens
MIDI MANAGEMENT. HOME exits the active family.

## Kordbot companion direction

The Elk is a strong candidate for an Isla Instruments Kordbot controller. The
current Fingerbot step is implemented as a deliberately small, testable chord
selector:

- SEQ opens the Fingerbot page without changing its state; SELECT turns
  Fingerbot on or off from HOME or the Fingerbot page and illuminates SEQ while
  the feature is active;
- while active, SEQ displays a Foundation-rendered status page with the
  selected CHORD, current SPREAD, nominal NOTES target, and live Fingerbot
  ARP ON/OFF state;
- Fingerbot accepts one root at a time, replacing the previous root cleanly;
- K1 cycles the 32 documented chord definitions; rotating counter-clockwise
  from the first entry wraps to the final entry;
- the root remains subject to the normal Bass/Perc and string split, while
  generated chord tones are voiced in the string range; and
- when ARP is enabled, all notes in the selected chord feed the existing
  Foundation ARP. Fingerbot ARP introduces each selected note once according
  to the active ARP pattern, holds every note that has joined, and releases
  the complete generated chord when the root key is released; joined notes
  within the selected physical keybed octave remain illuminated; ordinary
  non-Fingerbot ARP remains repeating.

The current step implements the 1–16 spread domain with K2/SPREAD editing;
the root HOME PRESETS encoder provides the same chord selection silently, and
the physical button grid remains future work. The selected chord is changed
by the existing K1/CHORD control on SEQ.
The remaining Fingerbot direction is:

- The physical 6×6 button grid can be evaluated as a selector for the 32 chord
  types, including major, mMaj7, and three-tone-plus-ninth families; and
- the current stacking chord arpeggiator can be refined only if later testing
  identifies a musical need.

Before expanding the MVP, validate Kordbot MIDI behavior, chord vocabulary,
selection ergonomics, note ownership, and the final relationship between
Fingerbot mode and the existing Foundation ARP.
