# Reproduction — Correct P-521 probability, percentile and ceiling figures in docs

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N`) — FND-104611
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N`) — FND-104044
- `src/crypto/p521.cpp:94-112` (`CURVE_N (NIST P-521 prime order, giving n_twist = 2^522 - n)`) — FND-104380
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N`) — FND-103423
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-103423
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-103015
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-103015
- `src/crypto/p521.cpp:94-100` (`CURVE_B`) — FND-103625
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-103625

## Suggested fix for FND-104611

Replace "eighty-fourth percentile" and "cumulative probability zero point eight four zero six" with "fifteen point nine fourth percentile" (cumulative probability zero point one five nine four, upper tail zero point eight four zero six).

## Suggested fix for FND-104044

Replace the seventy-seven point seventh percentile with the exact prime-conditioned rank (eighty point one to eighty point four percent, mid-rank eighty point two four percent) or explicitly note that seventy-seven point seven percent is unconditioned.

## Suggested fix for FND-104380

Replace the 0.69 / ~360-bit / 2^180.1 median row and prose with alpha = e^(-1/2) = 0.606531, median largest prime ~316.0 bits, and median twist rho cost ~2^158.0 (consistent with the conditional twist distribution already recorded elsewhere in this review).

## Suggested fix for FND-103423

Replace the first-digit divisibility probability with the exact valuation-one probability from modulo-ell-squared matrix lifts for all eight primes seven through thirty-one, updating the eleven affected rows and the cumulative total from zero-point-one-eight-four-four-one-eight to zero-point-one-seven-nine-one-three-four.

## Suggested fix for FND-103015

Replace the squarefree product over `k <= 10^6` with the prime-power local-factor product including `rho(9) = 22/15` and `rho(3^e) = 8/5` (`e >= 3`), update the `k <= 10^6` maximum from `1.65647` at `266,133` to `2.12975` (`6,336/2,975`) at `82,593`, and correct the `chi_3(p(p - 4)) = +1` remark to `0`.

## Suggested fix for FND-103625

Keep the estimate and state its assumption. Say that a repeated result is exceedingly unlikely in the model and leave uniqueness for the actual function unproved. Apply the same qualification in the title, summary and conclusion.
