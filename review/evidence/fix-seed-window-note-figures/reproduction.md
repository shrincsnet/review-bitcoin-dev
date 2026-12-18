# Reproduction — Correct figures and wording in the P-521 seed-window comment

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/p521.cpp`

## Cited source locations

- `src/crypto/p521.cpp:94-100` (`CURVE_B`) — FND-092431
- `src/crypto/p521.cpp:94-96` (`field prime and prime-order comment`) — FND-092530
- `src/crypto/p521.cpp:94-96` (`field prime and prime-order comment`) — FND-092713
- `src/crypto/p521.cpp:94-96` (`y^2 = x^3 - 3x + b, prime order`) — FND-093022
- `src/crypto/p521.cpp:94-96` (`y^2 = x^3 - 3x + b over p = 2^521 - 1`) — FND-093331
- `src/crypto/p521.cpp:94-112` (`CURVE_B and CURVE_N`) — FND-093150
- `src/crypto/p521.cpp:94-112` (`secp521r1 p = 2^521 - 1, a = -3, CURVE_B`) — FND-092432
- `doc/p2mr-pqc.md:167-178` (`P-521 Schnorr parameters`) — FND-092432

## Suggested fix for FND-092431

Keep the sentence that S_931 is the only index clean on both signs. Name the other three curves whose bound is 1, and ask for a point count on all five.

## Suggested fix for FND-092530

Set the center Euler index to 584, and call it the 584th Euler candidate in raw indices 0 through 1135. Keep 583 as the count that stops at index 1134.

## Suggested fix for FND-092713

Use the ratio of those printed trial counts, about 370.6, as the inflation, or label 273.5 as the uniform-integer pair figure and not as that ratio.

## Suggested fix for FND-093022

Say that the usual law has exceptional cases, and that a complete law for every prime-order short Weierstrass curve, including a = -3, is the one given by Renes, Costello, and Batina.

## Suggested fix for FND-093331

Say the sample is the seed stream and its twists, not the published coefficient shifted by the index. Keep the statement that the named fit comparison was not run.

## Suggested fix for FND-093150

Label the three percentages as model expectations, and state that the counted percentile was not computed. Keep the estimate of what a full sweep would cost.

## Suggested fix for FND-092432

Screen `h = 3` candidates with `gcd(psi_9 / psi_3, x^p - x)` (degree 36),
remove `S_406(+b)` and `S_433(+b)`, and update the counts to at least 29
eliminated and at most 13 eligible (only `S_413(-b)` and `S_438(+b)` for `h = 3`).
