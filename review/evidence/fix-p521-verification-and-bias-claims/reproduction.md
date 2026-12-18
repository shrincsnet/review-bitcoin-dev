# Reproduction — Correct verification-edge-case and distribution-bias statements for P-521

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-100848
- `src/crypto/p521.cpp:459-494` (`VerifySchnorr`) — FND-100848
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521 (p = 2^521 - 1)`) — FND-102299
- `src/crypto/p521.cpp:433-449` (`TaggedChallenge`) — FND-102299
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-102333
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-102333
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-100150
- `src/crypto/p521.cpp:420-431` (`LiftX`) — FND-100150

## Suggested fix for FND-100848

Record that a zero second integer is below the group order, that the rebuild is minus the challenge times the public point, and that the infinity check fails only if that product is infinite. Record that no extra nonzero check exists.

## Suggested fix for FND-102299

Label 2^-521 * (1 - 2^503/p) as the distance from uniform on [0, p - 1], and report 2^-520 * (p - 2^503)/(p - 1) (unconditional) and (r - 1)(p - r)/((N - q - 1)(p - 1)) (nonzero-conditioned) for [1, p - 1].

## Suggested fix for FND-102333

Correct the formula to `j(c) = 6912*c/(4c+27)`, report exact total variation distance `> 1/2` (`~1/2` on Euler-valid curves) and `50%` `j`-invariant exclusion rather than `2^-520`, and distinguish distribution-level `TVD` (`~1/2`) from uncorrelated-subset sampling.

## Suggested fix for FND-100150

Qualify unreachability to the classes whose inverse densities exceed 37.56 bits. Record that the asked twist-weakening comparison, at the write-up's own two-to-the-7.9 density, is inside the budget, and that even-Y lift of the named constant is a verifier check, not a generation-time bound.
