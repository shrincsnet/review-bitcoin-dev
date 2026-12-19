# Reproduction — Correct twist-cofactor hit-rate and first-hit census arithmetic

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/p521.cpp`

## Cited source locations

- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521 (field size p = 2^521 - 1, order n)`) — FND-113463
- `src/crypto/p521.cpp:94-96` (`field of p = 2^521 - 1 elements`) — FND-093216

## Suggested fix for FND-113463

Replace the inclusion-exclusion factor `54/35` (`1.543`), probability `0.00854`, expected count `738 +/- 27`, and `0.00854` follow-up benchmark with the disjoint sum `176/105` (`1.676`), probability `0.009283` (refined `0.009298`), and expected count `802 +/- 28.3` (`803.3 +/- 28.3` with `ln(2^521 / h)`).

## Suggested fix for FND-093216

Use 1,296,000 first-hit curves. Multiply the printed per-curve rates by that count. Drop cofactors 2, 4, 6, 8, and 10, and keep 1, 3, 5, 7, and 9.
