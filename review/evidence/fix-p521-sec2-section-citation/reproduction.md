# Reproduction — Cite SEC 2 section 2.6.1 (secp521r1) instead of 2.5.1 for P-521

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/p521.cpp`
- `test/functional/test_framework/crypto/p521.py`

## Cited source locations

- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-090459
- `test/functional/test_framework/crypto/p521.py:15-21` (`P, B, GX, GY, ORDER`) — FND-090459

## Suggested fix for FND-090459

Update the SEC 2 v2.0 citation from section 2.5.1 to section 2.6.1 in all three P-521 reference documents, and note that FIPS 186-5 delegates P-521 domain parameters to NIST SP 800-186 section 3.2.1.5.
