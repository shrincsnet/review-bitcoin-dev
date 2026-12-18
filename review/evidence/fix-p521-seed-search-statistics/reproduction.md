# Reproduction — Correct seed-search, CM census and HNP statements in the P-521 report

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`
- `src/crypto/p521.cpp`

## Cited source locations

- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-103475
- `src/crypto/p521.cpp:94-100` (`CURVE_B`) — FND-103475
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521 (p = 2^521 - 1)`) — FND-103695
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N (secp521r1 over p = 2^521 - 1)`) — FND-103695
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-103871
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521 (p = 2^521 - 1, n > 2^512)`) — FND-104055
- `src/crypto/p521.cpp:109-112` (`CURVE_N (NIST P-521 521-bit prime group order n)`) — FND-104055

## Suggested fix for FND-103475

Name the power as the convention used in the tables. Compare both possible coefficients when checking square roots. When looking up a curve order, keep the coefficient that was used to compute it.

## Suggested fix for FND-103695

Enforce coprimality in the reduced-form count to report 143,715 (bound 2^-494.68) across all 5,000 discriminants, include even fundamental discriminants to report 93,501 across 3,043 fundamental discriminants (bound 2^-495.30), and update the summary and union bounds accordingly.

## Suggested fix for FND-103871

Label the count in the table as at most one. Use the chance of reaching trial 584 to discuss a wait at least that long. Multiply that chance by the success rate for a first success on that trial.

## Suggested fix for FND-104055

Replace "hundreds / infeasible" with GSA blocksize 57 to 59 at m = 60 (d = 62), note the 17 to 18 drop from m = 58 and the d = 62 cap, and drop the unrelated citation.
