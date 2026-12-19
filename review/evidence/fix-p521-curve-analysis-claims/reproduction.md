# Reproduction — Correct theoretical claims in the P-521 curve analysis notes

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:97-112` (`CURVE_B, CURVE_N`) — FND-090219
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N (secp521r1 over p = 2^521 - 1)`) — FND-102057
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N (secp521r1 y^2 = x^3 - 3x + b over p = 2^521 - 1)`) — FND-102252
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521 (field size p = 2^521 - 1)`) — FND-102252
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-102335
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-102335
- `src/crypto/p521.cpp:109-112` (`CURVE_N (521-bit NIST P-521 prime group order)`) — FND-089507

## Suggested fix for FND-090219

Compute exact squarefree cores from full 584-seed orders, double the Sato-Tate CDF to (4/(3*pi)) u^(3/2), and remove the N = 1166 twist-doubling row.

## Suggested fix for FND-102057

Replace the naive conditional weights with exact `GL_2(Z/l^k Z)` weights `(3/4, 16/45, 1/2, 4/15, 3/8)` and `C_GM(1) = 0.589514`, updating the table to `1.430`, `0.679`, `0.955`, `0.510`, and `0.718` (total `4.292` with `ln(p/h)`, or `4.277` with `ln p`).

## Suggested fix for FND-102252

State that `a = -3` excludes only `j = 0`, while `b = 0` yields the smooth `j = 1728` curve `y^2 = x^3 - 3x` (order `2^521`), and attribute P-521's exclusion of `j = 1728` to `b != 0`.

## Suggested fix for FND-102335

Separate field Frobenius from geometric Frobenius, note that ordinary curves over F_p have unique non-trivial canonical lifts over Z_p, and attribute Satoh's impracticality on P-521 to Phi_p's degree p + 1.

## Suggested fix for FND-089507

Quote both curves under the same circuit family in line 81: e.g., Roetteler `4,719 (2.03x)` vs. `4,060 (1.74x)`, or Chevignard 2026 `1,895 (1.59x)` vs. `< 1,895 (~1.43x)` for Decaf448.
