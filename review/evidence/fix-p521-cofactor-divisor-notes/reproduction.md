# Reproduction — Correct the P-521 n-1 and n+1 divisor and Cheon-cost notes

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/p521.cpp`

## Cited source locations

- `src/crypto/p521.cpp:109-112` (`CURVE_N used to form n+1`) — FND-093907
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-094392
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-094988
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-095024
- `src/crypto/p521.cpp:94-112` (`secp521r1 p=2^521-1 and CURVE_N`) — FND-095899

## Suggested fix for FND-093907

Report the extra 25-bit prime, the 34-bit combined divisor, Cheon two to the 243.89, and a 488-bit cofactor. Keep the two-to-the-220 barrier and the no-oracle point.

## Suggested fix for FND-094392

Replace the d = 450 realizability claim with the known factorization including 22,193,543 (and the complete 488-bit cofactor factorization showing no larger divisor below 2^64), updating the realized P-521 n + 1 costs to 2^244.68 for budget 2^32 and 2^243.89 for budget 2^64.

## Suggested fix for FND-094988

State the integer windows as one above each quoted lower power of two through a bound strictly below two-to-the-four-hundred, and say the inequality fails at the quoted closed endpoints. Keep the four-decimal logarithm labels and the two optimal floors.

## Suggested fix for FND-095024

Replace `2.94e-79`, `2.14131e-67`, and `1.070655e-67` with `1.382585e-79`, `1.097094e-67`, and `5.485469e-68` respectively, keeping the practical `37.5`-bit Pollard-rho conclusion unchanged.

## Suggested fix for FND-095899

Keep the 790328 column. Add the product with the two known cofactor factors, report 65.24 bits and 195.26 bits for that named divisor, and note the leftover cofactor is 391 bits. Keep the no-oracle Schnorr conclusion.
