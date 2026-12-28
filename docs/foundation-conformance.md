# The Elk Foundation conformance

This product was generated from the Foundation native-product starter.

## Foundation snapshot

- Source: `https://github.com/BridgeTech-Agent-Lab/foundation`
- Commit: `5c0703c00f9deb83144caaf5a18081c7418d1d58`

## Adopted Foundation services

The Elk currently adopts the generated Foundation starter services:

- standard touch lifecycle and key handling;
- Foundation display, redraw, gesture, Credits, standard DEV, and splash
  scaffolding;
- generated FM-1 identity and build ID display;
- screen-mirror support for development and candidate builds;
- target-safe arithmetic and resource-budget checks;
- native host smoke tests and reusable native evidence collection;
- shared `framework/input.h` and `framework/note.h` note ownership and routing;
- shared `framework/arp.h` held-note arpeggiation, internal timing, and MIDI
  realtime handling;
- Foundation GLO family ordering with MIDI MANAGEMENT before MAIN OUTPUT;
- shared `framework/calibration.h` descriptor, bounds, and page-state helpers;
- shared `framework/dev.h` DEV state, capability flags, current-note tracking,
  full diagnostic octave policy, and cross-source release behavior;
- shared `fm_standard_render_dev()` identity/current-input renderer. The Elk
  declares MIDI, keybed, and octave capabilities; its DEV page is not a
  product-local renderer;
- shared Foundation calibration renderer for the Rad Bone internal trimpot;
- shared Foundation MAIN OUTPUT renderer for the second GLO page;
- shared Foundation SEQ family renderer for the one-page Fingerbot status
  screen;
- shared Foundation EDIT family renderer for the one-page player control
  editor; The Elk supplies its Strings, Bass/Perc, Tone, and Decay values;
- shared Foundation normal-FX renderer for Rad Bone and Stereo Tremolo. The
  product adapts the Foundation Library metadata at this boundary so the
  shared renderer owns the normal Library-FX layout;
- shared `framework/output.h` MAIN attenuation, applied after voice rendering
  with the −24 dB safe boot default.
- pinned Foundation Library integration through the product-owned reusable FX
  slot adapter; the Library owns effect DSP and metadata while The Elk owns
  slot state, routing, and presentation. Rad Bone is slot 1 and Stereo
  Tremolo is slot 2. New reusable effects must use this same lift-and-shift
  boundary rather than duplicating DSP in the product. The adapter preserves
  the Library's block-processing contract: it deinterleaves each 256-frame
  callback block, invokes an enabled effect once for the block, and
  reinterleaves the result. It must not call a Library effect once per sample.

For audio-producing products, explicitly record whether `framework/output.h`
is adopted. If adopted, apply MAIN attenuation after voice/FX processing and
before writing the stereo `lr` buffer; preserve the −24 dB safe boot default.

Development and candidate builds inherit Foundation's screen-mirror contract:
the generated `fm1.toml` must contain `mirror = true`, and the product must
remain compatible with exact PNG capture through `tools/fm1_mirror.py`.

## Target-performance diagnostics

The native workflow also carries Foundation's opt-in measurement path. Run
`.github/workflows/the-elk-native-build.yml` manually with
`target_measurement` enabled when a target-performance investigation requires
the pinned `fm1-base` debug counters. The normal push and release paths do not
enable them. The resulting candidate README identifies the diagnostic package;
it is not a release candidate.

After flashing that diagnostic package, collect the counters from the matching
pinned `fm1-base` checkout with:

```sh
python3 tools/fm1_remote.py stats
```

The product enables the counters in `app_init()` with Foundation's
`#ifdef FM1B_DBGSTATS` / `plat_stats_enable(1)` contract. Without that runtime
enable, the diagnostic code can be present in the image but no periodic
records will be saved.

Save the raw output with the workflow URL, package SHA-256, DEV ID, hardware
identity, test duration, and any observed audio or UI fault. This is the
measurement gate for The Elk's current audio path; it does not change the
runtime DSP or replace the separate host and hardware tests.

## Intentionally omitted Foundation services

The Elk currently omits Foundation's generic LFO bank, generic FX shell state,
persistence, and USB-audio routing. These omissions are product decisions, not
permission to delete the shared framework snapshot. The product does use
generated raster assets for its splash screen and other product-owned artwork.
The Elk owns its compact string voice, Bass/Perc layer, and Stagline Ensemble
locally. Rad Bone and Stereo Tremolo are reusable Library effects integrated
into the product, routed after Stagline and before MAIN in slot order. Their
normal player-facing pages use the shared Foundation FX renderer through the
product's Library metadata adapter.

Stagline remains a product-owned synth feature. Its five-page editor is now
pages 2–6 of The Elk's HOME family; it is not presented as a Foundation Library
effect. Its custom pages use the Foundation page indicator, typography, and
spacing conventions while retaining Stagline-specific controls. HOME cycles
the six-page HOME family: page 1 is the root Elk control page and pages 2–6
are Stagline. There is no separate Stagline family or long-press entry route.

## Product-owned extensions

The active product-owned string voice, fixed C3 split, MAIN trim, and Stagline
Ensemble are documented in
[`the-elk-product-contract.md`](the-elk-product-contract.md). The v1.0.0
public release activates the 20-voice milestone, the complete five-page
Stagline interface, the generated product artwork, two Foundation Library FX
slots, and the completed Fingerbot MVP. Rad Bone's route
and the Stereo Tremolo slot have passed native and hardware/audio validation,
including the block-processing correction for Rad Bone's deliberate
callback-load stress case. No unresolved Foundation-conformance blocker
remains for this release. The root HOME keybed graphic follows the selected
octave and shows active Fingerbot notes, including notes joined by Fingerbot
ARP, only within the visible 27-key F-to-G range. Preset storage and the
physical Fingerbot button grid remain future product work.
