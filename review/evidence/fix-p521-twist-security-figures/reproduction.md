# Reproduction — Correct P-521 twist factorization and security figures in the P2MR PQC notes

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`
- `src/crypto/p521.cpp`

## Cited source locations

- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-088377
- `doc/p2mr-pqc.md:167-182` (`P-521 Schnorr verify; signing out of consensus`) — FND-088377
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N (p = 2^521 - 1)`) — FND-088939
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N`) — FND-088842
- `src/crypto/p521.cpp:420-470` (`LiftX, IsValidPubKey, VerifySchnorr`) — FND-088842
- `src/crypto/p521.cpp:94-112` (`CURVE_N and secp521r1 generator G`) — FND-088479
- `doc/p2mr-pqc.md:167-182` (`Schnorr signatures over P-521 (no KeyAgg in consensus)`) — FND-088479
- `src/crypto/p521.cpp:97-112` (`CURVE_B, CURVE_N`) — FND-089035
- `doc/p2mr-pqc.md:167-178` (`P-521 Schnorr curve specification`) — FND-089035

## Suggested fix for FND-088377

Record the twist order as 5 times 7 times 69697531 times 635884237 times a 461-bit prime, and drop the claim that the 490-bit cofactor needs elliptic-curve method or number-field sieve.

## Suggested fix for FND-088939

Replace the `~514`-bit / `~257`-bit figures throughout the record and its second follow-up with the exact `461`-bit largest prime factor `P_461` and `230.29`-bit twist Pollard-rho security.

## Suggested fix for FND-088842

Replace the mistyped modulus with `1,551,184,646,225,159,645`, update x-only leakage to `59.43` bits (single composite query) and `56.77` bits (four separate prime queries), and state that `LiftX` accepts only points on `E(+B)`.

## Suggested fix for FND-088479

Replace the `~2^260.5` adversary-adversary KeyAgg collision minimum with `~2^256` when `a_2 = 1` and `a_1` is 512-bit unreduced, while keeping the separate `~2^512` fixed-target estimate and Wagner non-applicability intact.

## Suggested fix for FND-089035

Split the two-root formula by p mod 4: keep L*ln(2) for p = 3 (mod 4) and set E_2[k_224] = 2*224*ln(2) = 310.5 for P-224.
