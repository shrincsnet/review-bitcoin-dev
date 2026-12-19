# Reproduction — Correct field-arithmetic and circuit-cost statements in the P-521 notes

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`
- `src/crypto/p521.cpp`

## Cited source locations

- `src/crypto/p521.cpp:138-163` (`Carry; Normalize`) — FND-097685
- `src/crypto/p521.cpp:93-112` (`CURVE_N`) — FND-104629
- `doc/p2mr-pqc.md:167-178` (`p = 2^521 - 1 P-521 domain context`) — FND-097985
- `doc/p2mr-pqc.md:167-178` (`P-521 Schnorr section states p = 2^521-1 and does not state an RNS modulus count`) — FND-087422

## Suggested fix for FND-097685

Keep the circular Kogge-Stone 10,420 / T-depth 11 row. Replace the Brent-Kung figures with the paper's dedicated modulo 2^n-1 sizes: 5n-6 out-of-place and 10n-11 in-place. Label 5,136 / 40 as two generic integer adders.

## Suggested fix for FND-104629

Write weight 445 (one zero bit at 222), 444 multiplies.

## Suggested fix for FND-097985

Revise the analysis and body lines to state that beta and beta^2 are consumed in base-field arithmetic via one field multiplication on x, while scalar splitting uses the scalar eigenvalue modulo the subgroup order.

## Suggested fix for FND-087422

Name Fouque and Schrottenloher. Call the table a bound for a chosen width and headroom. Drop Goubin and Martinelli unless a different paper is cited. Leave 1895 out until a section that states it is cited.
