# The Elk Foundation conformance

This product was generated from the Foundation native-product starter.

## Foundation snapshot

- Source: `https://github.com/BridgeTech-Agent-Lab/foundation`
- Commit: `cdb49b9ee5871ac93984c47fc506a3674b81d294`

## Adopted Foundation services

The Elk currently adopts the generated Foundation starter services:

- standard touch lifecycle and key handling;
- Foundation display, redraw, gesture, Credits, DEV, and splash scaffolding;
- generated FM-1 identity and build ID display;
- screen-mirror support for development and candidate builds;
- target-safe arithmetic and resource-budget checks;
- native host smoke tests and reusable native evidence collection;
- shared `framework/input.h` and `framework/note.h` note ownership and routing;
- shared `framework/output.h` MAIN attenuation, applied after voice rendering
  with the −24 dB safe boot default.
- pinned Foundation Library integration through the product-owned reusable FX
  slot adapter; the Library owns effect DSP and metadata while The Elk owns
  slot state, routing, and presentation. Rad Bone is slot 1 and Stereo
  Tremolo is slot 2. New reusable effects must use this same lift-and-shift
  boundary rather than duplicating DSP in the product.

For audio-producing products, explicitly record whether `framework/output.h`
is adopted. If adopted, apply MAIN attenuation after voice/FX processing and
before writing the stereo `lr` buffer; preserve the −24 dB safe boot default.

Development and candidate builds inherit Foundation's screen-mirror contract:
the generated `fm1.toml` must contain `mirror = true`, and the product must
remain compatible with exact PNG capture through `tools/fm1_mirror.py`.

## Intentionally omitted Foundation services

The Elk currently omits Foundation's generic LFO bank, generic FX shell,
persistence, and USB-audio routing. These omissions are product decisions, not
permission to delete the shared framework snapshot. The product does use
generated raster assets for its splash screen and other product-owned artwork.
The Elk owns its compact string voice, Bass/Perc layer, and Stagline Ensemble
locally. Rad Bone and Stereo Tremolo are reusable Library effects integrated
into the product, routed after Stagline and before MAIN in slot order.

## Product-owned extensions

The active product-owned string voice, fixed C3 split, MAIN trim, and Stagline
Ensemble are documented in
[`the-elk-product-contract.md`](the-elk-product-contract.md). The current
development candidate activates the 49-voice milestone, the complete first
five-page Stagline interface, the generated product artwork, and two
Foundation Library FX slots. Rad Bone's route has passed native and
hardware/audio validation; Stereo Tremolo remains subject to focused native
and hardware validation. Remaining work is presets, final resource/release
validation, and release preparation.
