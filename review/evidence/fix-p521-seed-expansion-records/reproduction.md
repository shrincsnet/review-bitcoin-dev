# Reproduction — Correct SHA-1 seed expansion in P-521 derivation notes

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/p521.cpp`

## Cited source locations

- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-101550
- `src/crypto/p521.cpp:94-100` (`CURVE_B (NIST P-521 parameter b)`) — FND-101672
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-102251
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-102251

## Suggested fix for FND-101550

Hash 20-byte `(S + i) mod 2^160`, verify the `S_1135` anchor against `CURVE_B`, and update `H_0..H_3`, 519-bit `c_499`, Euler validity (`True` for `w=40` and `41`), `gcd = 82`, and the `584/569/279` counts.

## Suggested fix for FND-101672

Replace byte concatenation with 20-byte big-endian `(S + i) mod 2^160`, update seed 499's digests, 519-bit Euler-valid constant, and 584/569/279 census, and verify the expansion against the published `b` on seed 1135.

## Suggested fix for FND-102251

Replace SHA-1(S||j) with SHA-1(((int(S) + j) mod 2^160).to_bytes(20, 'big')), verify S_1135 against CURVE_B, recompute the order on true b_120, and withdraw the wrong-curve factorization follow-up.
