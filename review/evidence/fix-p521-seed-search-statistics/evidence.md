# Recorded evidence — Correct seed-search, CM census and HNP statements in the P-521 report

Question: Do the seed-search probabilities, CM census totals, square-root convention and HNP blocksize in the report match a direct recomputation?

## FND-103475 — The P-521 seed report attributes its choice of square root to NIST

- Severity: **informational** · Reviews: 3
- Full record: [FND-103475](https://shrincs.review/findings/FND-103475/)

Two reports say NIST requires a particular square root. In a replay of the first 120 seeds, that reading would flag 38 valid PARI/GP results. Both methods agree on all 60 pairs. Name the convention when comparing individual coefficients.

### What is happening

This is a documentation error in two reports about P-521, outside SHRINCS itself. NIST gives an equation for the square of the coefficient. Changing the sign leaves that equation true. The reports use a particular power to choose one sign, then describe that choice as required.

### Why it matters

Yes for reproducing the reports. A reader comparing one number per seed would flag 38 of the 60 valid results from PARI/GP. In each case the two observed roots belong to the same pair. The published P-521 coefficient stays fixed.

## FND-103695 — Small-CM class-number census counts imprimitive forms and omits even fundamental discriminants

- Severity: **informational** · Reviews: 2
- Full record: [FND-103695](https://shrincs.review/findings/FND-103695/)

GRV-068984 omits gcd(a,b,c)=1 when counting reduced forms for |D|<=10000, inflating sum h(D) from 143,715 to 172,169 (+28,454 imprimitive forms), and drops all 1,013 even fundamental discriminants (D=4m, m==2,3 mod 4), undercounting fundamental sum h(D) as 67,941 (2,030) instead of 93,501 (3,043).

### What is happening

This discrepancy is in a P-521 small-CM census note, not SHRINCS or node code. First, its reduced-form enumeration omits the primitivity requirement that the three coefficients be coprime, double-counting 28,454 imprimitive forms belonging to smaller-conductor orders; the true primitive class-number sum is 143,715 (584-seed bound 2^-494.68). Second, its fundamental-discriminant filter counts only odd squarefree discriminants congruent to 1 modulo 4 and drops all 1,013 even fundamental discriminants of the form 4m with squarefree m congruent to 2 or 3 modulo 4 (adding 25,560); the true fundamental total is 93,501 over 3,043 discriminants (584-seed bound 2^-495.30).

### Why it matters

Deployed P-521 parameters, SHRINCS, node verification, and the negligible CM hit conclusion are unaffected. However, a reader or implementer reusing these counts adopts wrong class-number totals and an incomplete definition of fundamental discriminants.

## FND-103871 — P-521 reports confuse a first hit on trial 584 with broader events

- Severity: **informational** · Reviews: 3
- Full record: [FND-103871](https://shrincs.review/findings/FND-103871/)

A P-521 report assigns 43.19% to a first success on trial 584. Its table gives that value for at most one success anywhere in 584 trials. A second report gives 14.88% for the last trial. Under the published model the chance of a first success at that position is about 0.049%.

### What is happening

This is a reporting error in the P-521 seed study, outside SHRINCS itself. The table includes searches with no success. A single success could occur in any of 584 positions. To get a first success on the last trial, the first 583 must fail and the last must succeed.

### Why it matters

Yes. With the study's assumptions, about 28.37% of fixed windows contain exactly one success. Only about 0.049% have it in the last position. A second report gives 14.88% for that position by counting every search that reaches it. Most searches that get there continue past it if allowed.

## FND-104055 — P-521 m=60 HNP BKZ blocksize is 57-59 under GSA (capped by d=62), not hundreds

- Severity: **informational** · Reviews: 3
- Full record: [FND-104055](https://shrincs.review/findings/FND-104055/)

GRV-069151 claims without calculation that P-521 m=60 (d=62) 9-bit-leakage HNP needs BKZ beta 'hundreds' and cites unrelated FND-079577. By definition beta <= d = 62, and dual-method GSA gives beta = 57-59 (delta_0 ~ 1.0115-1.0116, ||v||/GH < 1), down 17-18 from m=58.

### What is happening

This discrepancy is in a P-521 lattice note, not SHRINCS or node code. First, BKZ blocksize on a 62-dimensional lattice cannot exceed 62, so "hundreds" is impossible. Second, the GSA projection inequality over the exact 521-bit P-521 order gives blocksize 57 to 59 (root Hermite factor 1.0115 to 1.0116, norm below Gaussian Heuristic) at 60 signatures, down 17 to 18 from 75 to 77 at 58 signatures (Core-SVP ~2^17, trivially feasible). Third, the cited finding addresses seed provenance, not BKZ.

### Why it matters

Deployed P-521 verification does not generate 512-bit nonces and is unaffected. However, a reader trusting this record wrongly believes 60 biased signatures resist lattice recovery when BKZ-57 to 59 recovers the key in seconds.
