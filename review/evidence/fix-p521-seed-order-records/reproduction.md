# Reproduction — Use recorded exact orders and fix seed validity notes for P-521 seeds

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-091279
- `src/crypto/p521.cpp:94-112` (`field prime, curve equation, and published coefficient`) — FND-091796
- `src/crypto/p521.cpp:94-112` (`field prime, curve equation, and published coefficient`) — FND-091882
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-102893
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-102893

## Suggested fix for FND-091279

Replace the bounded 2..13 undetermined verdict with the full trial-division result on the merged exact orders: 10651 and 32029 divide #E(+b_1013) (ruling out prime order), and 3^2, 13, and 131591 divide #E(-b_1013), with no other primes below 200,000.

## Suggested fix for FND-091796

Cite the order table and drop the sentence that a point count is out of reach. If that table does not factor the discriminants, say smoothness is the open part, not a missing count.

## Suggested fix for FND-091882

Cite that row and drop the sentence that no exact order was deposited. If the row does not factor the discriminant, say that factoring is the open part, not a missing order.

## Suggested fix for FND-102893

Retract the torsion table and validity claim for seed 509, record that `-27/c` has Legendre symbol `-1` modulo `2^521 - 1` at both 40-bit and 41-bit head widths, and state that no curves exist for seed 509.
