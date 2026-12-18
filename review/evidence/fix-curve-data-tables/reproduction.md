# Reproduction — Fix wrong values in P-521 curve data tables

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:94-112` (`CURVE_B and CURVE_N (P-521 parameters)`) — FND-101530
- `src/crypto/p521.cpp:94-112` (`secp521r1 CURVE_B, CURVE_GX, CURVE_GY, CURVE_N and p = 2^521 - 1`) — FND-101028
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521 specification`) — FND-101028
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-100793
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-100793

## Suggested fix for FND-101530

Move S_788 to the 11-only list (S_452, S_496, S_711, S_788, S_871) and move S_862 to the 13-only list (S_153, S_171, S_191, S_231, S_396, S_797, S_821, S_862, S_963), keeping S_819 in the both-divisors entry.

## Suggested fix for FND-101028

Replace all seven trace values in the summary table with exact field prime plus one minus each verified negative-root group order, correcting the sign and digits on row 60 and the remaining six rows.

## Suggested fix for FND-100793

Replace the erroneous 5/6, 0.1875, 14/15, and 0.0694 figures with the exact Hurwitz-Kronecker values for both all curves (69.44%/0.3462 for q = 3; 90.33%/0.1008 for q = 5) and prime-order curves (75.56%/0.2769 for q = 3; 93.89%/0.0637 for q = 5).
