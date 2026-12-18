# Reproduction — Correct limb-span and leading-zero-bit comments for P-521 constants

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/p521.cpp`

## Cited source locations

- `src/crypto/p521.cpp:70-76` — FND-097643
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-097643
- `src/crypto/p521.cpp:101-104` (`CURVE_GX`) — FND-096801
- `src/crypto/p521.cpp:97-100` (`CURVE_B`) — FND-096801

## Suggested fix for FND-097643

Say "limbs 5..8 (limb 8 bits 0..55 = 464..519)".

## Suggested fix for FND-096801

Say "8 leading zero bits in the 66-byte form (1 in the 521-bit field)" and attribute the 9-bit count
to `b` / the 521-512 digest budget.
