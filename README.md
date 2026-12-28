# The Elk

![The Elk startup screen](docs/ui/the-elk/the-elk-splash.png)

The Elk is a 1970s-inspired stereo string machine for the M-VAVE FM-1. It is
designed for lush, layered string sounds with a dedicated bass voice and a
rich ensemble effect.

For player instructions, see the [The Elk User Manual](docs/the-elk-manual.html).

## Features

- Polyphonic string ensemble with three oscillator banks.
- F-to-G player range from F0 through G6 across five selectable octave
  positions (−4 through 0 in the FM-1 octave display).
- Bass/Perc voice from F0 through C3, layered with strings from C2 through G6.
- HOME controls for Fingerbot, Library-effect bypass, shared DECAY release,
  and ARP pattern selection; EDIT provides voice controls.
- Stereo Elkorus-inspired ensemble processing.
- Foundation ARP mode for repeating held MIDI or keybed notes.
- Fingerbot: 32 KordBot-style chord definitions from one held root key; K1
  cycles the CHORD control in both directions with wraparound.
- SEQ/Fingerbot status page: selected CHORD, current SPREAD, nominal NOTES
  target, and ARP state.
- Onboard keybed and MIDI input.
- Adjustable output level for headphones, USB audio, and external equipment.

DEV mode follows Foundation's note diagnostic: it displays the current note
number and name from the keybed or MIDI. It intentionally accepts the full
MIDI 0–127 range for diagnostics; normal playing accepts F0–G6.

## Controls

On the HOME page:

- The upper line says `SELECT: TOGGLE FINGERBOT`; turn SELECT to toggle
  Fingerbot.
- K1 activates or bypasses the Rad Bone phaser.
- K2 activates or bypasses Stereo Tremolo.
- K3 controls the shared Decay release.
- K4 selects the Foundation ARP pattern.
- OCT− and OCT+ shift the playing range.

Short EDIT opens the one-page Foundation EDIT family. It provides the same
four active voice controls formerly presented on HOME: K1 Strings, K2
Bass/Perc, K3 Tone, and K4 Decay. HOME exits EDIT. Hold EDIT on the root HOME
page to open Credits. Press HOME to leave Credits or any other utility page.
EDIT, GLO,
FX, and SEQ are peer entry pages. Their illuminated short-press navigation is:

- HOME: HOME, EDIT, GLO, FX, SEQ
- HOME/Stagline pages: HOME, EDIT, GLO, FX, SEQ
- EDIT: EDIT, GLO, FX, HOME, SEQ
- GLO: GLO, FX, EDIT, HOME, SEQ
- FX: FX, GLO, EDIT, HOME, SEL, SEQ
- SEQ/Fingerbot: SEQ, FX, EDIT, HOME, GLO

Press ARP to toggle the Foundation arpeggiator. While it is on, held notes
are routed through the existing bass/string voice split and repeated at the
current Foundation ARP defaults. Press SEQ to open the Fingerbot status page;
turn SELECT clockwise or counter-clockwise on HOME or the Fingerbot page to
turn Fingerbot on or off. Its state remains latched while navigating between
HOME, GLO, and FX. While it is on, the keybed and MIDI input are monophonic:
one held root produces the selected chord, with generated tones voiced in the
string range. K1 cycles all 32 chord definitions; counter-clockwise from the
first entry wraps to the final entry. K2 selects SPREAD from 1–16 and the
page reports the nominal note target. With ARP enabled, the selected chord
notes join one at a time according to the selected ARP pattern, remain held
after the chord is complete, and release together when the root key is
released. Joined chord tones that fall within the physical keybed remain
illuminated while the root is held. The ordinary non-Fingerbot ARP remains a repeating held-note
arpeggiator. The full Kordbot-style button grid remains future work.

The HOME family contains six pages. Page 1 is the main Elk control page;
pages 2–6 are the five Stagline pages. Press HOME repeatedly to cycle through
the family. Stagline keeps its calibrated ensemble controls, while EDIT, GLO,
FX, and SEQ remain directly reachable from every HOME-family page.

Use short GLO to open the Foundation MIDI family. Page 1 is MIDI MANAGEMENT:
SELECT adjusts tempo, K1 selects MIDI channel (OMNI or 1–16), K2 selects the
ARP clock source, K3 selects the clock rate, and K4 selects the ARP pattern.
Press GLO again for page 2, MAIN OUTPUT. Short FX and SEQ jump directly to the
Library FX and Fingerbot families; HOME exits the active family.

Use short FX to open the Foundation Library effects. FX cycles Rad Bone in
slot 1 and Stereo Tremolo in slot 2; each page presents the controls supplied
by its Foundation Library descriptor. Turn the SELECT encoder positive to
activate the selected slot or negative to bypass it. Use HOME to return to the
HOME family; from the root HOME page, press HOME repeatedly to reach the five
Stagline pages. Stagline provides gain, phase, high and low modulation, and
controls for the three stereo delay lines. Use the second GLO page to adjust
the MAIN output trim. From any FX page, short GLO and SEQ
jump to the corresponding short-press families.

For stereo ensemble effects, use headphones or USB audio. The built-in FM-1
speaker is mono. Start at a low listening volume.

The v1.0.0 release candidate includes the validated string-machine voices,
Stagline ensemble, Rad Bone and Stereo Tremolo Library effects, Foundation
ARP, and the completed Fingerbot MVP. Native and hardware checks passed,
including Rad Bone's callback-load correction and the final family-navigation
contract. The physical Fingerbot button grid and presets remain future work.

The Elk is an original instrument inspired by classic string machines. It is
not an exact circuit clone.

## Required Foundation inheritance

The Elk was created from the Foundation native-product starter. Its inherited
FM-1 services and the exact Foundation snapshot are recorded in
[`docs/foundation-conformance.md`](docs/foundation-conformance.md).
