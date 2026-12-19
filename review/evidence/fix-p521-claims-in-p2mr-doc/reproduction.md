# Reproduction — Correct P-521 parameter-selection and nonce-bias claims in doc/p2mr-pqc.md

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:94-100` (`CURVE_B (p = 2^521 - 1, a = -3)`) — FND-105479
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-105479
- `src/crypto/p521.cpp:94-112` (`secp521r1 parameters CURVE_B and CURVE_N`) — FND-105796
- `doc/p2mr-pqc.md:167-182` (`Schnorr signatures over P-521 and the 1024-bit nonce-reduction note`) — FND-105796
- `test/functional/test_framework/crypto/p521.py:16-20` (`P, B, GX, GY and ORDER constants`) — FND-105796
- `test/functional/test_framework/crypto/p521.py:124-129` (`1024-bit nonce reduction modulo ORDER`) — FND-105796
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N (p = 2^521 - 1)`) — FND-105921
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-105921
- `src/crypto/p521.cpp:94-112` (`CURVE_B and CURVE_N (NIST P-521 parameters)`) — FND-115960
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-115960
- `test/functional/test_framework/crypto/p521.py:15-20` (`P, B, GX, GY, ORDER (NIST P-521 curve parameters)`) — FND-115960

## Suggested fix for FND-105479

Distinguish degree-1 automorphisms (j = 0, 1728) from higher-degree CM endomorphisms such as j = 54000 (b = +/- 22*sqrt(5)/25), and restrict any impossibility claim to degree-1 automorphisms or SHA-1 seed preimage resistance.

## Suggested fix for FND-105796

Replace the 521-bit and 446-bit claims with E-521's 519-bit prime subgroup order 2^519 - 337554...5765, remove the Decaf448 order from the follow-up, report the exact distance r(l-r)/(l*2^1024) (about 2^-507.593) and upper bound r/2^1024 (about 2^-505.339), and keep the below-2^-500 conclusion.

## Suggested fix for FND-105921

Replace the a = -3 orders and factor tables with the exact a = 0 (y^2 = x^3 + b) orders and <200,000 factorizations for b = 2063 and b = 2111.

## Suggested fix for FND-115960

Replace the wrong-assumption rationale with the analytic geometric variance 374,652.30 (standard deviation 612.09), retract the empty-search and zero-variance constant claims, and record the unmeasured 1,800-stream sample as a point-counting compute boundary.
