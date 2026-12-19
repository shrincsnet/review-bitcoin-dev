# Reproduction — Fix PARI ellsea early-abort claim and sign error in the a=-3 j-invariant test

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-107444
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N (secp521r1 y^2 = x^3 - 3x + b over p = 2^521 - 1)`) — FND-102550
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521 (p = 2^521 - 1)`) — FND-102550

## Suggested fix for FND-107444

Remove the "(or twist)", "non-split condition", and "never hidden" claims from the note, state that positive `tors = 1` checks only `#E(F_q)` (whereas negative `tors` checks the twist), and narrow the equivalence statement to direct same-curve verdicts.

## Suggested fix for FND-102550

Replace j(b) = 6912/(b^2 - 4) and 6912*j^-1 + 4 with j(b) = 6912/(4 - b^2) and 4 - 6912*j^-1 (requiring squareness; b = 0 yields j = 1728 for b in F_p and is excluded for b in F_p*).
