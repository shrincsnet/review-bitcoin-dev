# Reproduction — Correct bias, uniformity and rejection-probability statements for P-521 scalar derivation

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`
- `test/functional/test_framework/crypto/p521.py`

## Cited source locations

- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-104645
- `test/functional/test_framework/crypto/p521.py:124-128` (`nonce wide reduction via two tagged_hash calls`) — FND-104645
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-105083
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-105429
- `src/crypto/p521.cpp:94-112` (`CURVE_N`) — FND-105434

## Suggested fix for FND-104645

State the derivation model explicitly (fixed vs varying key and info), separate statistical support bounds from computational security, correct the 2^-503, 2^-9, and 9-bit-gap errors, and fix the T1-to-T2 collision claim.

## Suggested fix for FND-105083

Keep the remainder and multiply the printed expression by the fraction of residues outside the group that receives an extra input. Label the original ratio as an upper bound and quote the exact distance as approximately two to the power minus 506.504 for the P-521 order.

## Suggested fix for FND-105429

Replace `(n - r) / 2^1024` with `max(r, n - r) / 2^1024 = r / 2^1024`, updating the headline bias to two to the minus 503.148 and the margin to 0.148 bits.

## Suggested fix for FND-105434

Keep the 522-bit formulas, remove the false three-trial probability from the title, and correct the 521-bit rejection rate to `d / 2^521` (two to the minus 262.49) with exact uniformity under rejection.
