# Firmware Hub project note

The first Firmware Hub submission has an ordered manual gate sequence:

1. Verify the product's `FM-1_` identity prefix with the Hub's live identity
   form and record the accepted prefix.
2. Prepare the square, optimized Hub card image. This is separate from the
   firmware splash and must meet the Hub's 240--1024 pixel and 300 KB limits.
3. Submit the product to the Hub and open the confirmation link from its
   email.
4. Wait for the Hub check/status to complete and receive the short ownership
   token. Never guess or prefill `verify`.
5. Put that exact token in `fmhub.json`, run the metadata checker, and push the
   metadata and card image.

The identity-prefix verification and the Hub-issued `verify` token are
separate requirements. The full project release contract is documented at
`docs/firmware-hub-product-release-contract.md` and enforced by
`tools/check_fmhub_metadata.py`.

Do not add a `license` property to `fmhub.json`. The root `LICENSE` file is the
license source used by the Hub.
