# Rad Bone / Bad Stone research

This note records the clean-room behavioral research for Rad Bone, The Elk's
Bad Stone-inspired phaser candidate. It does not reproduce a
proprietary schematic, firmware, artwork, or text. The goal is to identify the
musical and architectural behavior worth modeling.

## Evidence reviewed

The local bench evidence supplied for this research is in the project
workspace under `tmp/bad-stone/`:

- `556.jpg`;
- `circuit.jpg`;
- `ICs-1.jpg`;
- `IC-1.jpg`;
- `LM324A.jpg`;
- `CD4009.jpg`; and
- `HDMI-microscope.jpg`.

The close-up photographs identify an **LM324A** and a **CD4009**. The board
also shows four 8-pin dual-op-amp positions consistent with the four 4558
devices documented for an early Bad Stone PCB. Electro-Harmonix's own forum
identifies a PCB with LM324, 4009, and four 4558 ICs as an early Bad Stone.
The exact revision should remain a product-level hypothesis until the board
markings and control panel are fully cross-checked.

## Bad Stone architecture

The public schematic and service history support this behavioral model:

- six cascaded phase-shift/all-pass stages;
- early units using matched JFET control elements;
- later units using a CD4009 MOSFET-based control approach to avoid matching
  large sets of JFETs;
- LM324/4558-family op-amp support circuitry in the photographed family;
- a low-frequency oscillator for automatic sweep;
- variable feedback, which increases resonance and can become peaky at high
  settings;
- a Manual Shift control that freezes or sweeps the phase position; and
- Auto/Manual selection, which disconnects the LFO in Manual mode.

Electro-Harmonix describes the modern Bad Stone as a six-stage analog phaser
with RATE, FEEDBACK, MANUAL SHIFT, and AUTO/MANUAL controls. Its manual gives
the original LFO range as approximately 0.2–32 Hz; the modern reissue extends
the slow end to approximately 0.05 Hz.

The original circuit family is mono. For The Elk, the most faithful first
integration is therefore a mono Rad Bone stage after the stereo Stagline
ensemble and before MAIN. A later stereo Library implementation can be
evaluated separately.

## Small Stone comparison

Small Stone is not simply a Bad Stone with fewer controls.

| Characteristic | Bad Stone / Rad Bone | Small Stone |
| --- | --- | --- |
| Phase stages | Six | Four |
| Control architecture | Rate, feedback, manual shift, Auto/Manual | Rate and two-position Color |
| Control element family | JFET, then CD4009-based variants | OTA stages, commonly EH1048/CA3094 |
| Signature behavior | Deep sweep, feedback resonance, manual “cocked-wah” positions | Warm/full versus hollow/pronounced Color voicings |
| Historical role | More adjustable and aggressive | Simpler, distinctive OTA phaser voice |

The Small Stone's Color switch changes the dry/phase-shifted relationship and
the tonal emphasis of the result. It is not merely a missing feedback knob or
manual-shift control. The OTA stages and their associated nonlinear behavior
are part of why the Small Stone has a separate identity.

The Small Stone should therefore remain a future, separate Foundation Library
effect rather than being declared redundant. Rad Bone is still the correct
first phaser to build for The Elk because its six-stage feedback/manual-shift
architecture matches the current design direction more closely.

## Current Rad Bone contract

The reusable module provides the following current prototype contract:

- six bounded fixed-point all-pass stages;
- RATE control covering the original-style useful range, initially about
  0.2–32 Hz;
- FEEDBACK control with safe headroom and controlled resonance;
- MANUAL SHIFT control for a stationary phase position;
- AUTO/MANUAL mode, with the LFO disconnected in Manual mode;
- internal dry/phase-shifted recombination required to create phaser notches,
  but no external player-facing MIX control, following the Foundation full-wet
  effect contract; and
- independent left/right processing with no cross-lane mixing; this preserves
  stereo separation while remaining faithful to the mono source behavior when
  fed a mono signal.

The current prototype is implemented in Foundation Library and is available as
the fifth effect in Laboratory. Laboratory maps the four public parameters to
the effect controls and exposes the internal `phase_mix` calibration value on
its FX CAL page. The tests must cover sweep range, manual freeze, feedback
stability, output headroom, phase-notch motion, and behavior with
string-machine chords. The Elk integration uses this module as Library FX slot
1 after Stagline, followed by Stereo Tremolo as slot 2, with MAIN last. The
Library adapter now processes full audio blocks, avoiding repeated per-sample
work in Rad Bone's block-invariant calculations. The product owns slot state
and UI while Foundation Library owns the effect implementation and metadata.
Additional reusable effects follow the same adapter and slot contract; they are
not copied into product DSP.

## Sources

- [Electro-Harmonix Bad Stone product page](https://www.ehx.com/products/bad-stone/)
- [Electro-Harmonix Bad Stone manual](https://www.ehx.com/wp-content/uploads/2021/01/bad-stone-manual.pdf)
- [Bad Stone schematic](https://civade.com/AudioPro/Electro-Harmonix/Electro-Harmonix-Bad-Stone-Phase-Shifter-Schematics.pdf)
- [David Morrin's Bad Stone circuit history](https://sites.google.com/site/davidmorrinoldsite/home/trouble/troubleeffects/bad-stone)
- [Electro-Harmonix PCB identification discussion](https://www.ehx.com/topic/1975-pcb-identification/)
- [Electro-Harmonix Small Stone manual](https://www.ehx.com/wp-content/uploads/2021/01/small-stone-manual.pdf)
- [Small Stone EC4800 schematic](https://schematicsonline.com/wp-content/uploads/2022/11/EHX-Small-Stone-EC4800.pdf)
- [Aion FX Sunstone / Small Stone Issue J research](https://aionfx.com/project/sunstone-ota-phaser/)
