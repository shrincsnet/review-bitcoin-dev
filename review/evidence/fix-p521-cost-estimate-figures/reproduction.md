# Reproduction — Correct numeric cost and lattice estimates in the P-521 analysis section

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-098242
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-098242
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521 (published p and order n)`) — FND-098664
- `src/crypto/p521.cpp:94-112` (`CURVE_N (521-bit secp521r1 prime order)`) — FND-098664
- `test/functional/test_framework/crypto/p521.py:15-25` (`ORDER (521-bit secp521r1 order)`) — FND-098664
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-099929
- `src/crypto/p521.cpp:94-112` (`the field prime and CURVE_N`) — FND-099929
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-100383
- `src/crypto/p521.cpp:94-112` (`CURVE_N`) — FND-100383
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-102460
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-102460
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-101121
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-101121

## Suggested fix for FND-098242

Report the five expected counts from the Gaussian-heuristic ball formula, state that none of 53 through 57 meets 2^-20, and keep the Schnorr paragraph as verification only.

## Suggested fix for FND-098664

Replace 521 plus twice the ceiling with 521 plus padding plus ceiling of 521 over s, update the s=1..64 rows (1,042, 782, 695, 652, 587, 554, 538, and 530 additions at zero padding), and note that < 1,042 begins at s equal to 2.

## Suggested fix for FND-099929

Record the 488-bit cofactor as the product of the 75-bit, 145-bit and 270-bit primes. Record two-to-the-138.6 at a hypothetical 244-bit half as the asked comparison. Record two-to-the-174.6 as the published-divisor square-root-plus-d minimum.

## Suggested fix for FND-100383

Keep the merge obstruction for the two small divisors. Label 2 to the 250.70 as the cost at the 19-bit divisor, and report 2 to the 195.26 as the formula value at the known 131-bit n-minus-one product.

## Suggested fix for FND-102460

Recompute `rho(2.61)` and `rho(5.22)` using a convergent power-series recurrence or high-order quadrature, and update the reusable constants to `rho(2.61) = 0.1062498691`, `rho(5.22) = 0.0001916843`, ratio **`553.2960`** (`~553.3`), and `log2(ratio) = 9.1119` bits.

## Suggested fix for FND-101121

Use `E[d^2] ~ n^2/3` for uncentered `d`, correct `E[(W d)^2]` to `K^2/12` (ratio `~1`), state that centering doubles `W_opt` and scales `det^(1/(m+2))` by `2^(1/(m+2))`, and report that `||v||/GH` improves by `2^(-1/(m+2))`.
