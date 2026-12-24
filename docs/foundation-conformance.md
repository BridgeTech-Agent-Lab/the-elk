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

For audio-producing products, explicitly record whether `framework/output.h`
is adopted. If adopted, apply MAIN attenuation after voice/FX processing and
before writing the stereo `lr` buffer; preserve the −24 dB safe boot default.

Development and candidate builds inherit Foundation's screen-mirror contract:
the generated `fm1.toml` must contain `mirror = true`, and the product must
remain compatible with exact PNG capture through `tools/fm1_mirror.py`.

## Intentionally omitted Foundation services

The Elk currently omits LFOs, FX, persistence, USB-audio routing, and product
raster assets. The first product-owned string voice is active, but its
monophonic Bass/Perc section, player-facing interface, and Ensemble effect are
not yet implemented. Omission is a product decision, not permission to delete
the shared framework snapshot.

## Product-owned extensions

The active product-owned string voice and planned extensions are documented in
[`the-elk-product-contract.md`](the-elk-product-contract.md). None are active
in the original safe-silence bootstrap candidate; the current development
candidate activates the first 49-voice string milestone.
