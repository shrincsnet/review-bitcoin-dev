# Reproduction — Correct curve-seed search counts and sieve density estimates

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-104318
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-104661
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-105103
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-105327
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N (P-521 parameters over p = 2^521 - 1)`) — FND-105327
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-105980
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-106278

## Suggested fix for FND-104318

Compare totals with expected totals. To report alternatives for a known start, count only the other positions that fit on either side. Label a Poisson comparison separately and specify which count it models.

## Suggested fix for FND-104661

Describe the numbers as checks on the replay. Mark 94 as having no curve and 139 as having composite order. Cite the table of prime orders when referring to the earlier candidates that fit in 224 bits.

## Suggested fix for FND-105103

List blocks 7, 88, 317, 530 and 815 as first-byte matches. Keep the one-byte maximum shared prefix.

## Suggested fix for FND-105327

Replace the `1 / ln(p)` cancellation claim with the `GL_2` Euler-product density `C_p / ln(p) = 1 / 612.59` (`6.13e5`, `6.13e7`, `6.13e9` Euler-valid curves, or `1.23e6`, `1.23e8`, `1.23e10` raw seeds).

## Suggested fix for FND-105980

Replace the random-integer 1/q product with the elliptic-curve divisibility expectation (0.058964 survival, ~16.96x modeled reduction) and remove the unsupported "at most ~10x" bound while keeping the unmeasured-timing conclusion.

## Suggested fix for FND-106278

Use the elliptic-curve divisibility expectations (including the 1/3 factor at l = 2, and noting the odd-prime sum is 1,058 vs 1,060 with l = 2), distinguishing model expectations from an empirical census.
