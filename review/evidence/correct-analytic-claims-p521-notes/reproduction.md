# Reproduction — Correct analytic and probabilistic claims in P-521 notes

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:94-112` (`CURVE_B and CURVE_N (P-521 parameters)`) — FND-101228
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-101238
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-101238
- `src/crypto/p521.cpp:94-112` (`secp521r1 CURVE_N defining 502-bit cofactor C_502 = (CURVE_N - 1)/790328`) — FND-101606
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521 specification`) — FND-101606
- `src/crypto/p521.cpp:94-112` (`P-521 field prime and curve order`) — FND-101577
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-101531
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-101531

## Suggested fix for FND-101228

Replace -2.441291e-158 (2^-523.58, 2.4e-158) with relative shift -6.760151e-161 (-2^-532.07, 6.8e-161) and absolute shift -1.871946e-163 (-2^-540.57), and correct the 40-digit endpoint density digits past the 16th significant digit where 64-bit float rounding entered.

## Suggested fix for FND-101238

Include `+14*ln(ln|D|)/ln|D| = 0.227593` in the LLS lower bound, update `L_lower` to `0.075737`, `log2(h)` to `[256.1142, 264.2230]`, and width to `8.1089` bits, and note it is wider than Littlewood's leading term at P-521.

## Suggested fix for FND-101606

Distinguish the 1.85 percent least-prime-factor rate from the roughly 16.64 percent any-occurrence band probability derived via inclusion-exclusion over harmonic prime sums.

## Suggested fix for FND-101577

Replace the universal coprimality claim with the correct sum and divisibility relation, include the additional fixed residue channel, correct the parity statement, and cite the two counterexample orders. Keep the separate empirical correlation question open.

## Suggested fix for FND-101531

Restrict the "bits 0..261 only" claim to non-negative traces t >= 0, and state that negative traces t < 0 flip all 260 upper bits 262..521 via borrow from 2^521 while changing the magnitude by at most B / 2^521 < 2^-259.5.
