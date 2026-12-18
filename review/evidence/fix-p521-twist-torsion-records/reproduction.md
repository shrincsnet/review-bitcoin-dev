# Reproduction — Correct twist torsion census and curve-order records for the a=-3 family

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:420-431` (`LiftX`) — FND-098339
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N, p = 2^521 - 1`) — FND-098339
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-104106
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-104106
- `src/crypto/p521.cpp:94-112` (`p = 2^521 - 1, CURVE_B, CURVE_GX, CURVE_GY, CURVE_N`) — FND-099180
- `src/crypto/p521.cpp:94-112` (`the curve y^2 = x^3 - 3x + b and CURVE_N`) — FND-099001
- `src/crypto/p521.cpp:369-385` (`Double dbl-2001-b a = -3`) — FND-099001
- `src/crypto/p521.cpp:94-112` (`the curve y^2 = x^3 - 3x + b and CURVE_N`) — FND-099226
- `src/crypto/p521.cpp:369-385` (`Double dbl-2001-b a = -3`) — FND-099226
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-099226
- `src/crypto/p521.cpp:94-112` (`CURVE_N`) — FND-098750
- `test/functional/test_framework/crypto/p521.py:15-24` (`P, B, GX, GY, ORDER`) — FND-098750

## Suggested fix for FND-098339

Keep the 167, 43, and 83 two-torsion counts and the 35-times-cofactor identity. Report 27 of 83 with field 3-torsion and 56 of 250 with gcd of order and 6 equal to 1. Point the 5-torsion follow-up at those 56.

## Suggested fix for FND-104106

State the population beside each rate. Keep the original percentages for unrestricted, equally likely remainders. When comparing curves that passed the prime test, state how the remaining remainders are weighted and recompute all four counts together.

## Suggested fix for FND-099180

Update the torsion record for seed 1087 under the forty-one-bit reading to reflect rational two-torsion, rational three-torsion, and proven compositeness without full point counting.

## Suggested fix for FND-099001

Record that the seven-torsion question on the minus-three family in that seed slice is unanswered. Record that the published minus-three curve is not j-zero, and that seven divides its quadratic-twist order.

## Suggested fix for FND-099226

Record that the crossing and primality question on the minus-three family in that seed slice is unanswered. Record that the published minus-three curve is not j-zero.

## Suggested fix for FND-098750

Record 0.1255455 from the published order and twice the square root of the field. Record that the sixty-trace distance was not computed.
