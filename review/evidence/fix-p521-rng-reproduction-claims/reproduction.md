# Reproduction — Correct x87 rounding and POSIX rand() claims in the P-521 provenance notes

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-101389
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-101389
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-101973
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-101973

## Suggested fix for FND-101389

Keep the exact-input proof for X / 2^40, restrict exact byte equivalence to RC=01 and RC=11 (or floor()), and report the exact RC=00 and RC=10 divergence and overflow counts.

## Suggested fix for FND-101973

Report identically 0 hits for fixed S_1135 across all POSIX rand() seeds and positions, and bound random-target odds by single-cycle state count (<= 2^-129, <= 2^-136, or 2^-152) instead of 2^-118.03.
