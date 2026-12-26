# The Elk

The Elk is a focused cinematic string-machine project for the M-VAVE FM-1.
It is being designed around the lush divide-down string instruments of the
1970s, with a monophonic Bass/Perc section and a signature stereo ensemble
effect inspired by the Synthoma Elkorus.

The repository began with an intentionally safe-silence bootstrap candidate
that established the Foundation product contract, native build, mirror,
Credits, DEV screen, release diagnostics, and web-install scaffolding. The
current development milestone now includes a fixed-point 49-voice string
engine with three oscillator banks, a C2 Bass/Perc layer, a player-facing
string-machine page, MAIN output trim, and an Elkorus-inspired stereo
Ensemble. The current Ensemble controls are implemented across five FX pages;
the product-local model is called Stagline in the engineering notes and is
labelled `ELKORUS ENSEMBLE` on the player pages. The Elk has passed native
builds and initial hardware/audio validation, but is still a development
candidate rather than a public release.

## Current player interface

The current development build provides:

- HOME: K1 Strings level, K2 Solo/Bass level, K3 Tone, and a simple MIDI
  keybed display. K4 is reserved on HOME.
- GLO: MAIN output trim from −24 dB through 0 dB. The safe boot default is
  −24 dB.
- FX: five Stagline pages. They expose input GAIN and 120/180-degree phase;
  high and low LFO frequency/level; and level, pan, and EQ selection for each
  of the three delay lines. The effect is full-wet at the product boundary.
- OCT−/OCT+ remain active while the FX pages are open. SEL cycles the FX
  pages, FX returns to the first FX page, and HOME exits the FX family.
- DEV: hold EDIT during boot. HOME exits the diagnostic screen.
- Credits: hold EDIT on the HOME page. HOME exits the Credits screen.

The Bass/Perc section currently uses a fixed C2 split and lowest-note priority;
its future split and voice controls are not yet player-facing. Presets and
Rad Bone integration remain future work.

Product planning is recorded in:

- [`docs/the-elk-product-contract.md`](docs/the-elk-product-contract.md)
- [`docs/elkorus-ensemble-research.md`](docs/elkorus-ensemble-research.md)

This directory remains a compact, auditable Foundation-based instrument
project. It is deliberately not an exact circuit clone or a finished public
release.

## Required Foundation inheritance

Every new FM-1 synth must be created from this Foundation starter. Before
adding product-specific voice or UI code, record the exact Foundation commit
used and create a conformance note that lists the shared services adopted,
the services intentionally omitted, and any product-owned extensions.

The complete rule is defined in the Foundation repository's
[`foundation-inheritance.md`](https://github.com/BridgeTech-Agent-Lab/foundation/blob/main/docs/policies/foundation-inheritance.md).
The Foundation snapshot and conformance record are source-provenance files;
keep them with the product for every release. Existing products update their
snapshot deliberately when they need a Foundation correction or capability;
they do not silently follow Foundation `main`.

Do not bootstrap a new product by copying an older synth repository or by
selectively copying helpers from another product. Use
`tools/create_native_product.py` and keep the generated shared framework,
tests, license files, asset pipeline, and workflows together.

The generated repository includes an MPL-2.0 `LICENSE` and a
`THIRD_PARTY_NOTICES.md` file documenting the pinned `fm1-base` platform,
recursive board support, and optional component obligations.

It also includes `foundation.snapshot` and
`docs/foundation-conformance.md`. Keep both files with the product: they
record the exact Foundation commit and the boundary between inherited and
product-owned behavior.

Use `tools/create_native_product.py` from the Foundation repository to create
a new product repository with this starter, the shared framework headers and
tests, the touch-contract checker, and a configured native CI workflow.

The generated product owns:

- `the-elk/app.c` and `the-elk/app.h`;
- `the-elk/version.h`, with a CI-generated `DEV` or release version;
- `the-elk/tests/basic.txt`;
- product metadata and any generated raster assets;
- `tools/generate_assets.py` and the shared deterministic raster generator;
- `tools/check_target_arithmetic.py`, which rejects target-unsafe wide
  division before the SDK build;
- `resource-budget.json` and `tools/check_target_budget.py`, which check the
  generated flash/RAM report and enforce the audio-callback safety contract;
- the copied `framework/` services, runtime sources, and tests;
- the opt-in `framework/output.h` MAIN-output attenuation service, with a
  conservative −24 dB default when a product adopts it;
- `foundation.snapshot` and `docs/foundation-conformance.md`, recording the
  inherited Foundation commit and conformance boundary;
- `tools/check_foundation_inheritance.py`, which validates the bootstrap
  contract before the native build;
- the native workflow under `.github/workflows/`.
- `install.html`, a browser installer page with `${version}` release
  placeholders;
- `web/<slug>-installer.js` and the pinned Web MIDI modules under
  `web/vendor/fm1-base/`;
- a release-triggered web workflow under `.github/workflows/`, which verifies
  the tagged firmware package, renders the release version and identity,
  validates the deployable payload, attaches a website archive to the release,
  and uploads a deployable candidate artifact;
- `tools/deploy-web-assets.sh`, which verifies a candidate archive and copies
  only the release-owned website files to a remote site.

The starter app intentionally enables touch input and calls the Foundation
touch wrappers in the required lifecycle hooks. The product-owned voice and
Ensemble remain compact while their resource usage, stereo behavior, and
hardware character are refined.

The generated workflow builds without Bluetooth (`--no-ble`). Bluetooth is an
explicit later platform choice, not an accidental dependency of a new
instrument.

Development and candidate builds also enable the `fm1-base` screen mirror.
This permits exact 240×240 PNG captures for UI validation without changing the
audio path; the capability is inactive until a mirror client requests a
session.

The starter includes the optional timed block-render contract from
`framework/instrument.h`. Its implementation is overlaid and included in the
FM-1 unity build, so a product can use `FmInstrument` and `fm_render_block()`
without adding a second linker-specific source path.

The generated `version.h` is replaced during every CI build. Development
builds expose `PRODUCT_VERSION_LABEL` as `VERSION: DEV`; a tag such as
`the-elk-v1.0.0` exposes `VERSION: 1.0.0`. Use that label anywhere
the product displays its version.

To add raster assets, create `docs/ui/raster-assets.json` and place source
images under `docs/ui/<product>/`. Run `tools/generate_assets.py` locally and
commit the generated headers. CI reruns the generator and fails if the
checked-in headers are stale or exceed their declared byte budgets.

When a product release is published with a tag such as
`the-elk-v1.0.0`, the generated web workflow creates
`the-elk-web-v1.0.0.tar.gz` as a release asset and uploads a
`the-elk-web-<run>-candidate` artifact. Validate the artifact before
deploying it with `tools/deploy-web-assets.sh --check`; then pass the same
archive and an `scp` destination to deploy the installer page, package,
checksum, and JavaScript assets without touching a separately maintained
manual page.
