# Recorded evidence — Fix PARI ellsea early-abort claim and sign error in the a=-3 j-invariant test

Question: Should the method notes be corrected so PARI's ellsea(E,1) is described accurately and the j-invariant reachability test uses the right sign?

## FND-107444 — PARI ellsea(E,1) early abort checks only #E, not its quadratic twist or a non-split condition

- Severity: **informational** · Reviews: 3
- Full record: [FND-107444](https://shrincs.review/findings/FND-107444/)

A prior null-result note claims PARI/GP ellsea(E,1) aborts on "#E (or twist)" or a non-split condition and never hides a prime-order twist. Official PARI/GP docs and GRV-064022 show positive tors=1 checks only #E (negative tors is needed for twists), and an E-side abort can hide a prime twist.

### What is happening

This discrepancy concerns a prior null-result note on PARI/GP curve screening, not SHRINCS or Bitcoin consensus. First, per official PARI/GP documentation for `ellsea(E, {tors = 0})`, positive `tors = 1` checks only `#E(F_q)` and never checks the quadratic twist (negative `tors` is required for twist checks). Second, SEA aborts on modular order divisibility, not on a "non-split" (Atkin) prime condition. Third, an E-side abort certifies only `#E` composite and can hide a prime-order quadratic twist: over `F_541`, `y^2 = x^3 - 3x + 29` has `#E = 507 = 3 * 13^2` while its quadratic twist has prime order `577`.

### Why it matters

Impact is informational. No P-521, SHRINCS, or consensus defect is claimed, and direct same-curve compositeness verdicts of `ellsea(E, 1)` still agree with `ellsea(E, 0)`. However, treating an E-side `ellsea(E, 1) == 0` abort as a twist-compositeness certificate would skip valid prime-order twists.

## FND-102550 — Sign-reversed a = -3 j-invariant test misclassifies P-521 and 7 of 12 small-CM curves

- Severity: **informational** · Reviews: 3
- Full record: [FND-102550](https://shrincs.review/findings/FND-102550/)

For y^2 = x^3 - 3x + b, j = 6912/(4 - b^2), so reachability tests whether 4 - 6912/j is a square mod p. The flagged record reverses the sign to 6912/(b^2 - 4) and tests 6912/j + 4, testing -J instead of J and misclassifying P-521 itself plus 7 of 12 nonzero class-number-1 CM curves.

### What is happening

This discrepancy is in a P-521 curve-family note rather than SHRINCS or node consensus code. Substituting a = -3 into j = 1728*4a^3/(4a^3 + 27b^2) gives 4a^3 = -108 and j(b) = -6912/(b^2 - 4) = 6912/(4 - b^2), so b^2 = 4 - 6912*j^-1, not 6912*j^-1 + 4. The sign reversal tests membership in -J instead of J. Although |-J| = |J| = (p - 1)/2 preserves the half-image count, the test disagrees with true reachability on roughly half of all j-invariants.

### Why it matters

Deployed P-521 parameters, SHRINCS, and node verification are unaffected, and the uniform half-image count stands. However, a reader or implementer screening small-CM curves with the recorded formula misclassifies 7 of the 12 nonzero class-number-1 CM curves over p = 2^521 - 1 and falsely rejects P-521 itself.
