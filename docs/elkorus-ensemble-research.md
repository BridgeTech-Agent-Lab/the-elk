# Elkorus-inspired Ensemble research

This note records the public behavioral evidence guiding The Elk's signature
effect. It does not authorize copying proprietary circuit designs, firmware,
artwork, or text.

## Publicly described behavior

The Synthoma Elkorus documentation describes a stereo triple-delay-line
ensemble effect based on the chorus sections of 1970s string machines. Its
modulation uses two sine LFOs: a slower movement associated with ensemble
breath and a faster movement associated with vibrato. Their summed waveform
modulates the delay lines, which use de-phased relationships to create width.

The published V3 guide describes approximately these control ranges:

- high LFO: about 1.13–23 Hz;
- low LFO: about 0.3–6.4 Hz;
- separate LFO amplitudes;
- selectable phase relationships between delay lines;
- individual delay-line level, EQ, and pan controls.

The photographed V3 rack panel also exposes input gain and an explicit
high-headroom, mains-powered signal path. This is an important modeling clue:
the target is a powerful studio/rack ensemble processor, not a 9V guitar pedal
whose character must be explained by deliberately starved “mojo” components.
The digital model should spend its complexity on the stereo architecture,
modulation relationships, line voicing, and controlled headroom.

For a typical ensemble setting, the guide recommends the high LFO running
roughly five to ten times faster than the low LFO, with the high LFO at a
shallower depth.

## FM-1 translation hypothesis

The first digital model should use fixed-point stereo delay lines and bounded
modulated read positions. It should preserve the relationships that matter to
the ear:

- slow and fast modulation are independent controls internally;
- each line receives a known phase offset;
- line 1 receives the left input, line 2 receives a 50/50 left/right blend,
  and line 3 receives the right input, preserving the reference's stereo
  routing when the source is genuinely stereo;
- line levels remain normalized as depth changes;
- the first staged FM-1 page is full-wet, with input GAIN providing the
  controllable headroom and drive range;
- low-frequency material is protected from excessive pitch wobble;
- the output is bounded before MAIN attenuation;
- internal gain staging preserves headroom through the summed delay lines;
- the expanded model can become thin, phasey, and unsettling without becoming
  painfully harsh.

## Expanded FM-1 model target

The next model-design pass should account for the complete reference control
surface:

- GAIN;
- high-LFO frequency and level;
- low-LFO frequency and level;
- delay-line 1, 2, and 3 level and pan;
- per-line EQ1/EQ2 voicing;
- 120/180-degree 2/3 phase selection.

These controls are not all required on the first player page. They define the
behavioral space that should be available to the model and its DEV calibration
pages. The acceptance target is “Italian horror soundtrack ear candy”: broad,
animated, imperfect, and emotionally unstable, with safe output limits and a
curated default that sounds beautiful before it sounds frightening.

The first staged player-facing page exposes GAIN on K1 and the 120/180-degree
phase mode on K2. The second page exposes high-LFO frequency and level on K1
and K2, and low-LFO frequency and level on K3 and K4. The third page exposes
Delay Line 1 level and pan on K1/K2 and its EQ1/EQ2 voicing on K3; K4 remains
reserved because the reference line has three controls. The fourth page
exposes the same controls for Delay Line 2, whose calibrated default pan is
centered. The fifth page exposes the same controls for Delay Line 3, whose
calibrated default pan is right-biased. The pages are
full-wet; there is no player-facing dry/mix control. The Elkorus remains a
product-specific effect and is not required to use the generic Foundation
Library FX CAL page.

The current FM-1 implementation is called Stagline in the product engineering
notes and is labelled `STAGLINE ENSEMBLE` in the player interface. Its five
player-facing pages and calibrated defaults are implemented and hardware
tested. The name describes our clean-room behavioral model; it does not claim
to be an official Synthoma product or implementation.

## Calibration result

The accepted first-pass calibration candidate was
`27-balanced-dl2-center.wav`, recorded at MAIN -24 dB, Ensemble GAIN 64,
120-degree phase, and EQ1 on all three lines. The current compiled defaults,
after the later level calibration, are:

| Line | Level | Pan | EQ |
| --- | ---: | ---: | --- |
| DL1 | 64 | 7 | EQ1 |
| DL2 | 97 | 64 | EQ1 |
| DL3 | 86 | 121 | EQ1 |

The preceding candidate measured 7.19 dB right-heavy. Centering DL2 reduced
the imbalance to 0.80 dB, with no clipping and useful stereo separation. The
result is now the product's compiled default; future calibration should treat
it as the baseline rather than retuning all three lines at once.

## Rad Bone and Stereo Tremolo integration

`Rad Bone` is a clean-room, Bad Stone-inspired phaser. Its reusable Foundation
Library implementation is now integrated into The Elk as Library FX slot 1,
after the product-owned Stagline feature family. Stereo Tremolo is Library FX
slot 2. Both slots have passed native and hardware/audio checks, including the
Rad Bone callback-load correction that changed the adapter from per-sample
processing to full audio blocks.

The remaining development order is:

1. complete formal post-fix target measurement and resource validation;
2. complete the remaining Laboratory calibration, including stereo behavior,
   output headroom, and full-wet operation; and
3. freeze the public controls and internal calibration/trimpot behavior before
   release preparation.

The model should pursue behavioral character—regeneration, sweep shape,
phase movement, and musical harshness limits—without copying a proprietary
schematic or firmware implementation. The current insertion order is
Stagline, Library FX slots in order, then MAIN; future effects must preserve
that product/library boundary and slot contract.

## Sources

- [Synthoma Elkorus V3 user guide](https://www.analoguehaven.com/synthoma/elkorusv3/userguide.pdf)
- [Synthoma Elkorus technical overview](https://till-kopper.de/elkorus.html)
- [Synthoma Elkorus V3 overview](https://www.analoguehaven.com/synthoma/elkorusv3/)
- [Elkorus and classic string-machine ensemble context](https://www.matrixsynth.com/2013/07/synthoma-elkorus-string-ensemble.html)
