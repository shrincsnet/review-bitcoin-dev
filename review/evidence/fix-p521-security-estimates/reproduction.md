# Reproduction — Correct P-521 security-margin and attack-cost estimates

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N`) — FND-092439
- `src/crypto/p521.cpp:94-112` (`CURVE_N (P-521 prime order n)`) — FND-091674
- `src/crypto/p521.cpp:109-112` (`CURVE_N (NIST P-521 prime order n)`) — FND-102774
- `src/crypto/p521.cpp:94-112` (`CURVE_N (NIST P-521 prime order n)`) — FND-102825
- `src/crypto/p521.cpp:70-96` (`BITS (521), LIMBS (9), and field prime p = 2^521 - 1`) — FND-102881

## Suggested fix for FND-092439

Replace P-521's (unbounded, 0, 0) tuple with finite capacities: seed <= 160 bits (24.91 bits for 1997 timestamps), offset k <= 2000 at 10.97 bits, and G at 521.00 bits (520.00 even-Y).

## Suggested fix for FND-091674

Replace "about two orders of magnitude" with "about six decimal orders of magnitude (roughly 1.0 to 2.2 million times fewer signatures)" and state explicitly that the 67-million-signature configuration is a memory-balanced heuristic point rather than an unconditional lower bound.

## Suggested fix for FND-102774

Replace the unpinned 68-bit floor with exact embedding degree (order - 1) / 4 (519 bits, index 4), state the complete factorization including 2^3 and the 81-bit and 391-bit primes, and close the factoring follow-up.

## Suggested fix for FND-102825

Report the full known factorizations of order minus one and plus one, replace the 235-bit floor with 2^195.26 for minus one and 2^243.89 (22,193,543) / 2^174.59 (global) for plus one, and restrict the 790,328-vs-450 dominance statement to factors at most 10^6 or small auxiliary-input budgets.

## Suggested fix for FND-102881

Replace "under 1%" and "0.01-0.9% of the minimal sweep at most" with 0.085% to 1.19% (1.192% gross, 1.190% net at 14 equivalents; crossing 1% at 11.75 equivalents), while keeping the verified storage counts and the sub-1% shares under the heavier Atkin-chain sweeps.
