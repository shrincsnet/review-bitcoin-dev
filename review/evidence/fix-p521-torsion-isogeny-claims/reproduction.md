# Reproduction — Correct torsion, isogeny and point-counting claims for P-521 candidate curves

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-099700
- `src/crypto/p521.cpp:94-112` (`the field prime and CURVE_N`) — FND-099700
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-099980
- `src/crypto/p521.cpp:94-112` (`the field prime and CURVE_N`) — FND-099980
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-100438
- `src/crypto/p521.cpp:94-112` (`the field prime and CURVE_N`) — FND-100438
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-100677
- `src/crypto/p521.cpp:94-112` (`the field prime, CURVE_B, and CURVE_N`) — FND-100677
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521 (p = 2^521 - 1)`) — FND-102924
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N (secp521r1 over p = 2^521 - 1)`) — FND-102924
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521 (p = 2^521 - 1)`) — FND-103175
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N (secp521r1 over p = 2^521 - 1)`) — FND-103175
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521 (p = 2^521 - 1)`) — FND-103451
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N (secp521r1 over p = 2^521 - 1)`) — FND-103451

## Suggested fix for FND-099700

Record that a positive-degree x-only eleven-division gcd shows field x-coordinates of eleven-torsion, and that the quadratic character of the curve cubic at those roots decides which order eleven divides. Remove the listed seed from the eleven-divides-order list, or replace that inference with the character test.

## Suggested fix for FND-099980

Remove the six indices that have no field coefficient. Remove the two indices whose published or independently screened orders are not divisible by seven. Recompute the seventh division polynomial with an ordinate-residue test on the remaining Euler-valid negative-root twists.

## Suggested fix for FND-100438

Record the prime-conditioned uniform rates one over q times q minus one at three and five, and zero at seven. Record that the asked thousand-curve comparison remains unmeasured.

## Suggested fix for FND-100677

Record t squared minus four p congruent to five modulo eight from the named order. Record that the cubic discriminant is a different integer congruent to four modulo eight. Record that the asked two-volcano test is the Frobenius residue.

## Suggested fix for FND-102924

Evaluate the task's a = 0 curve y^2 = x^3 + 1764, confirm that (0, +-42) generate a 3-torsion subgroup with exact order divisible by 39 via Cornacchia's algorithm, and correct psi_3(0) from 12B - A^2 to -A^2.

## Suggested fix for FND-103175

Replace the small-field order test with divisibility over the 521-bit prime field, report 187, 119, and 88 survivors at primes 2, 3, and 5, and identify prime 5 as the 20 percent cutoff.

## Suggested fix for FND-103451

Use the task's embedding-degree definition, drop the false field-automorphism claim, analyze quadratic-twist pairing explicitly, and distinguish invariant marginal curve density from the nearly doubled per-seed hit probability of testing both signs.
