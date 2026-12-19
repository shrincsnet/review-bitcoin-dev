# Reproduction — Correct P-521 Cheon-attack margin claims in the PQC doc

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:109-112` (`CURVE_N (NIST P-521 prime group order)`) — FND-104720
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-104720
- `src/crypto/p521.cpp:109-112` (`CURVE_N (NIST P-521 prime order fixing n + 1)`) — FND-105080
- `src/crypto/p521.cpp:459-494` (`VerifySchnorr (single-signature verification surface, no auxiliary oracle)`) — FND-105080
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-105080
- `src/crypto/p521.cpp:94-112` (`CURVE_B; CURVE_N (NIST P-521 prime group order)`) — FND-105093
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-105093
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-105306
- `test/functional/test_framework/crypto/p521.py:16-20` (`P, B, ORDER`) — FND-105306
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-105306
- `src/crypto/p521.cpp:459-494` (`VerifySchnorr`) — FND-105306
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-104847
- `test/functional/test_framework/crypto/p521.py:20-20` (`ORDER`) — FND-104847
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-105260
- `test/functional/test_framework/crypto/p521.py:20-20` (`ORDER`) — FND-105260
- `src/crypto/p521.cpp:109-112` (`CURVE_N (NIST P-521 prime group order)`) — FND-104785
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-104785
- `src/crypto/p521.cpp:94-112` (`CURVE_N`) — FND-104768

## Suggested fix for FND-104720

Cite the complete four-prime factorization of C_513, qualify 2^243.891 explicitly as the d <= 2^40 auxiliary-input bound, report the unconstrained 2^174.59 linear-d minimum at d = 18 * f1 * f3 (and 2^134.75 sqrt-d minimum at d = f4), and remove the stale C_488 ECM follow-up.

## Suggested fix for FND-105080

Distinguish raw `sqrt(n / 450) = 2^256.0931` from rho-scaled `2^255.9189`, and report `2^243.8913` (`d = 9,987,094,350`) and `2^174.5887` (full factorization) as the actual `n + 1` Cheon bounds alongside the no-oracle caveat.

## Suggested fix for FND-105093

Replace the 450-only bound with the d = 9,987,094,350 (2^243.891) and full-factorization (2^174.589) bounds, withdraw the ">255 no-filter" conclusion, and note that ordinary Schnorr verification exposes no auxiliary powers.

## Suggested fix for FND-105306

Restrict `2^250.704` and `2^256.093` to the `<= 10^6` truncations, report the known-divisor Cheon bounds `2^195.260` (`n - 1`) and `2^243.891` / `2^174.589` (`n + 1`), withdraw the stale cofactor-search follow-up, and retain the Weil-descent and no-oracle caveats.

## Suggested fix for FND-104847

Replace the unfactored status for the order-plus-one cofactor with the four prime factors and cite the published primality certificates. Keep the trial-division limit as a description of the original experiment. Record the status of the other adjacent integer separately because its factorization is outside this check.

## Suggested fix for FND-105260

Keep the description of the run. Update the summary, the reusable results and the list of open questions. Cite the earlier correction next to the source it corrected. Describe a further run as a comparison of methods if that is its purpose.

## Suggested fix for FND-104785

Replace the false "not 2^16-smooth" metric claim with the exact smooth parts d_{n-1} = 790,328 and d_{n+1} = 450 (Cheon cost 2^250.704), distinguish smooth divisors from the full integers n - 1 and n + 1, and either compute or explicitly mark uncomputed the S_0..S_1135 percentile and below-100 check.

## Suggested fix for FND-104768

Replace every "loses", "fewer remaining security bits", and "margin loss" phrase with "gains" and "more remaining security bits" when moving from 790328 to 1283.
