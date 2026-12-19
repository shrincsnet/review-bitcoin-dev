# Reproduction — Fix P-521 torsion census counts and the 17-torsion claim

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-102841
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-102841
- `src/crypto/p521.cpp:94-112` (`CURVE_B and CURVE_N (P-521 parameters)`) — FND-102422
- `src/crypto/p521.cpp:94-100` (`CURVE_B (secp521r1 over p = 2^521 - 1)`) — FND-102724
- `src/crypto/p521.cpp:94-100` (`field prime and curve equation`) — FND-092195

## Suggested fix for FND-102841

Test 2-torsion via gcd(x^p - x, x^3 - 3x + b), use the exact Weierstrass psi_5(x) with quadratic-residue lift verification, and update the census to 397 / 68 / 31 eliminated (187 / 119 / 88 surviving).

## Suggested fix for FND-102422

Replace the prime 3 row with 68 eliminated and 118 remaining (20.24%), update prime 5 to 31 eliminated and 87 remaining (14.92%) and prime 7 to 14 eliminated and 73 remaining (12.52%), and recompute the prime 11..97 survivor rows from the true 73-curve set.

## Suggested fix for FND-102724

Filter out the 42 curves with rational 2-torsion (leaving 17 odd-order seeds, excluding seed 1059), apply the prime 3 through 29 torsion checks to those 17 twists, and recompute the discriminant square-free bit counts on the true torsion-free subset.

## Suggested fix for FND-092195

Call the degree-8 factor one rational cyclic subgroup, so 17 can divide the order if the roots are accepted. Drop the claim that the whole 17-torsion is rational, and drop 289 and 1156 as divisors. Keep the trace remainder only from divisibility by 17. Leave the other rows unchecked.
