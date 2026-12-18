# Reproduction — Correct quantum resource estimate figures for P-521 in the PQC doc

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-097983
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-098106
- `test/functional/test_framework/crypto/p521.py:15-24` (`P, B, GX, GY, ORDER`) — FND-098106
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521 (curve p and prime order n)`) — FND-098302
- `src/crypto/p521.cpp:94-113` (`CURVE_N (published 521-bit P-521 prime order)`) — FND-098302
- `test/functional/test_framework/crypto/p521.py:15-21` (`ORDER (521-bit secp521r1 order)`) — FND-098302
- `doc/p2mr-pqc.md:167-179` (`Schnorr signatures over P-521`) — FND-098435
- `src/crypto/p521.cpp:97-112` (`CURVE_B,CURVE_GX,CURVE_GY,CURVE_N`) — FND-098435
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521; n the order of the curve`) — FND-098461
- `test/functional/test_framework/crypto/p521.py:19-21` (`ORDER (P-521 group order)`) — FND-098461
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-098461

## Suggested fix for FND-097983

Quote the formula as published and recompute the percentages, rounded counts and physical conversions from it.

## Suggested fix for FND-098106

Keep the one-qubit recycled transform. Price the known-order tradeoff at m plus the ceiling of m over s plus a small pad (652 plus pad at s equals 4). Reserve m plus twice that ceiling for the unknown-order specialization.

## Suggested fix for FND-098302

Replace 521 plus twice the ceiling with 521 plus padding plus the ceiling of 521 over s, recompute the table (652, 587, 554, 530, and 522 additions at zero padding; cutoffs 959, 1,065, 1,129, 1,180, and 1,198 seconds), and track padding explicitly.

## Suggested fix for FND-098435

Use the published per-run P-521 count and label it per run (16.45x), or multiply both curves by their average run counts for the full-work ratio (23.93x). Replace the extrapolation in the 600 s table and repeat the corrected figure in the title, summary and conclusion.

## Suggested fix for FND-098461

Replace 192,311 with 192,327 and 4,012 with 4,010 in the title, summary and table for the finite second-register search bounds; keep the other values and the padding conclusion.
