# Reproduction — Correct P-521 attack-analysis statements in the PQC design doc

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-089141
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-089141
- `src/crypto/p521.cpp:94-112` (`CURVE_N`) — FND-089414
- `src/crypto/p521.cpp:459-494` (`VerifySchnorr`) — FND-089414
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-089414
- `src/crypto/p521.cpp:94-112` (`CURVE_N, field prime comment, and cofactor 1`) — FND-089781
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-089806
- `src/crypto/p521.cpp:94-112` (`CURVE_N`) — FND-089488
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N`) — FND-089768
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-089768
- `src/crypto/p521.cpp:109-112` (`CURVE_N (NIST P-521 prime group order n)`) — FND-089498

## Suggested fix for FND-089141

Evaluate the assigned `sqrt((m + 4) / 3) * 2^511` norm, update the crossover from `m = 60` to `m = 61` (`GH / ||v|| = 0.9977` at `60`, `1.0985` at `61`), and adjust the BKZ follow-up accordingly.

## Suggested fix for FND-089414

Replace the trial-division bounds with the complete minus-one factorization (2^195.26) and the known plus-one divisor (2^243.89), answer the 250-bit question as false, and rest the unchanged Schnorr conclusion on the absence of auxiliary inputs.

## Suggested fix for FND-089781

State that n times a lift always reduces to the identity, and locate the Smart obstruction in the coprimeness of n and p.

## Suggested fix for FND-089806

Correct the reduction step to note that [n]P~ always lands in the kernel of reduction while [p]P~ does not, and rest the failure of the p-adic transfer on lift dependence caused by gcd(n, p) = 1.

## Suggested fix for FND-089488

Withdraw the `(2, 2L)` vs `(8, L)` counterexample, state that prime-exponent parity uniquely recovers `m` and `f` for fundamental discriminants, and retain the `C_521` squarefree `f = 1` check.

## Suggested fix for FND-089768

Narrow the claim to state that m - 1 bit truncation guarantees c < p without modular reduction, while acknowledging that explicit rejection and retry checks for c = 0, 4c + 27 = 0 (mod p), quadratic non-residuosity, and primality remain.

## Suggested fix for FND-089498

Replace `~259-bit twist security` on line 170 with `~230.1-bit twist Pollard-rho security (n_twist = 5 * 7 * 69697531 * 635884237 * Q_461, 60.4-bit smooth subgroup)`.
