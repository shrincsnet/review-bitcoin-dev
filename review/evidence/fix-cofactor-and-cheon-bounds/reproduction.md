# Reproduction — Correct cofactor factorization, Cheon cost and Curve448 comparison figures

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`
- `test/functional/test_framework/crypto/p521.py`

## Cited source locations

- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-096845
- `src/crypto/p521.cpp:109-112` (`CURVE_N, the group order n whose n + 1 is factored`) — FND-097387
- `test/functional/test_framework/crypto/p521.py:20` (`ORDER, a second encoding of the same integer`) — FND-097387
- `doc/p2mr-pqc.md:174-178` (`P-521 Schnorr verification rule: the inputs are r, s, the public key and the message`) — FND-097387
- `src/crypto/p521.h:37-45` (`p521::VerifySchnorr takes the message, the signature and the public key only`) — FND-097387
- `src/crypto/p521.cpp:94-112` (`secp521r1 is y^2=x^3-3x+b over p=2^521-1 with prime order n`) — FND-097514
- `src/crypto/p521.cpp:94-112` (`secp521r1 is y^2=x^3-3x+b over p=2^521-1 with prime order n`) — FND-098134
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-098134
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-096992
- `doc/p2mr-pqc.md:167-178` (`p = 2^521 - 1 and n the order of the curve`) — FND-096992
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-097218

## Suggested fix for FND-096845

Record that the 200000-smooth part is 790328 and that the 502-bit cofactor equals those two known factors times a 391-bit integer. Report the cost of that product divisor as 2 to the 195.26. Close the further-factoring follow-up.

## Suggested fix for FND-097387

Say that the 488-bit rest is already factored and cite the earlier records. Replace the margin by 2^134.752, or 2^174.589 under the variant that adds d, keeping 2^243.89 only for divisors below 2^40. Drop the follow-up that asks for the factorization.

## Suggested fix for FND-097514

Keep the six full-order n+1 lists. Add the 512-bit prime plus one: 2 times 11 times 1427 (14.9 bits). Compare that figure, not 48.2, to P-521's 2 times 9 times 25 (8.8 bits).

## Suggested fix for FND-098134

Classify the four integers from the published order: the 502-bit, 513-bit, 516-bit, and 521-bit cofactors are all composite. Keep the observation that the hash-based size constants do not compute them.

## Suggested fix for FND-096992

Replace the largest-cofactor figure with 85 and add the closed test that 6h is at most 512. Keep the small-h table.

## Suggested fix for FND-097218

Row: Curve448 |D| 450-bit (0.724*4p, +1.54 over p); P-521 523-bit (0.984*4p, +1.98 over p).
