# Reproduction — Correct P-521 group-order, embedding-degree and twist-leakage facts in comments

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/p521.cpp`

## Cited source locations

- `src/crypto/p521.cpp:109-112` (`CURVE_N (P-521 prime order n)`) — FND-092242
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-092687
- `src/crypto/p521.cpp:94-112` (`secp521r1 p = 2^521 - 1, CURVE_B, CURVE_N`) — FND-092346
- `doc/p2mr-pqc.md:167-178` (`P-521 Schnorr parameters`) — FND-092346
- `src/crypto/p521.cpp:420-431` (`LiftX`) — FND-093169
- `src/crypto/p521.cpp:94-112` (`CURVE_N`) — FND-093662
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-093719
- `doc/p2mr-pqc.md:167-178` (`P521Schnorr verify path`) — FND-093719

## Suggested fix for FND-092242

Retract the 51-bit unfactored-residual premise and the ECPP-exclusivity claim, and record the complete `n - 1` factorization with the 391-bit prime factor `P391` and passing Pocklington witness `a = 2`.

## Suggested fix for FND-092687

Keep the factorisation of the group order minus one and the tests for 7, 11, and 1283. Write that the power of two in the embedding degree is one, so 197582 divides it and 790328 does not, and lower the 7.9 times 10^12 bound to 1.98 times 10^12.

## Suggested fix for FND-092346

Replace `5 * 7 * C_516` and `5.13 / 4.16 bits` with the full small-factor
product `M = 5 * 7 * 69697531 * 635884237` (60.43 bits full-point, ~59.43 bits
x-only, with 461-bit cofactor `P_461`), while keeping the conclusion that
on-curve checks prevent twist queries.

## Suggested fix for FND-093169

Replace "LiftX rejects all quadratic-twist x-coordinates" with "LiftX only returns points on `E_+b`, so the twist group is unreachable even for shared `x`-coordinates such as `x = 4`", keeping the verified twist factorization intact.

## Suggested fix for FND-093662

Replace the four-query figure with 56.770933 bits, state the exact Shannon entropy formula for odd subgroup orders, and note that the approximate half-order logarithm for the single joint query matches only after rounding.

## Suggested fix for FND-093719

Label the thirty-six-divisor result as limited to the smooth part. Replace the best-bound wording, both gaps and the no-shortcut sentence with the full-divisor minimum of about 174.59 bits, below both order-minus-one bounds. Drop the claim that the minimum waits for the cofactor factorization.
