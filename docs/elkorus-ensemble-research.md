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

For a typical ensemble setting, the guide recommends the high LFO running
roughly five to ten times faster than the low LFO, with the high LFO at a
shallower depth.

## FM-1 translation hypothesis

The first digital model should use fixed-point stereo delay lines and bounded
modulated read positions. It should preserve the relationships that matter to
the ear:

- slow and fast modulation are independent controls internally;
- each line receives a known phase offset;
- line levels remain normalized as depth changes;
- the dry path is available for stable mix control;
- low-frequency material is protected from excessive pitch wobble;
- the output is bounded before MAIN attenuation.

The player-facing version may expose only a small number of controls such as
ENSEMBLE, WIDTH, and MOTION. DEV pages may expose the two LFO rates, depths,
phase mode, delay-line levels, and line pans for calibration.

## Sources

- [Synthoma Elkorus V3 user guide](https://www.analoguehaven.com/synthoma/elkorusv3/userguide.pdf)
- [Synthoma Elkorus technical overview](https://till-kopper.de/elkorus.html)
- [Synthoma Elkorus V3 overview](https://www.analoguehaven.com/synthoma/elkorusv3/)
- [Elkorus and classic string-machine ensemble context](https://www.matrixsynth.com/2013/07/synthoma-elkorus-string-ensemble.html)
