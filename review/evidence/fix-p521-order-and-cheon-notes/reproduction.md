# Reproduction — Correct P-521 group-order factorization and Cheon-bound notes

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`
- `src/crypto/p521.cpp`

## Cited source locations

- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-092088
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-091520
- `doc/p2mr-pqc.md:167-178` (`P-521 Schnorr verification interface`) — FND-091520
- `src/crypto/p521.cpp:94-112` (`P-521 parameters and CURVE_N`) — FND-092090
- `doc/p2mr-pqc.md:167-178` (`P-521 Schnorr verification exposes no Cheon auxiliary input`) — FND-092090
- `src/crypto/p521.cpp:109-112` (`CURVE_N (P-521 prime order n)`) — FND-092206
- `doc/p2mr-pqc.md:167-178` (`P-521 Schnorr parameters`) — FND-092206

## Suggested fix for FND-092088

Replace the statements that only 51 bits of `n - 1` are factored and that ECPP is needed with the complete factorization and the Pocklington proof through the 391-bit prime factor. The discussion of Miller-Rabin and Baillie-PSW can stay.

## Suggested fix for FND-091520

Include the known prime factor 22,193,543 (d = 9,987,094,350), update the Cheon n + 1 work to 2^243.89 (16.61-bit saving), and note that the 488-bit cofactor remains composite rather than claiming 450 sets a floor.

## Suggested fix for FND-092090

Replace the open factorization question with the complete factors and exhaustive divisor result. Retain the 450 and 9,987,094,350 reference calculations and the no-auxiliary-input qualification, but identify 2^134.7524128588 as the exact minimum in the stated model.

## Suggested fix for FND-092206

Evaluate `min(sqrt(n/d), sqrt(d))` as requested (`2^60.5` at `d = 2^121` vs
`2^130.0` at `d = 2^260`, a `+69.5`-bit trade-off), and record the exact
121.21-bit divisor `d_0 | (n - 1)` from the merged `n - 1` factorization while
retaining the Schnorr non-applicability caveat.
