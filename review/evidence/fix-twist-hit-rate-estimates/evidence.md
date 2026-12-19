# Recorded evidence — Correct twist-cofactor hit-rate and first-hit census arithmetic

Question: Should the expected-hit and first-hit census figures be recomputed using disjoint cofactor events, odd cofactors only, and no second division of the timestamp window?

## FND-113463 — Inclusion-exclusion over disjoint twist-cofactor events undercounts expected hits

- Severity: **informational** · Reviews: 2
- Full record: [FND-113463](https://shrincs.review/findings/FND-113463/)

GRV-061893 applies inclusion-exclusion to n_twist = h*q (q prime, h in {1,3,5,7}), which are strictly disjoint on the 521-bit Hasse interval. The disjoint sum raises the factor from 54/35 to 176/105, probability from 0.00854 to 0.009283, and expected count over 86,400 curves from 738 to 802.

### What is happening

This discrepancy is in the analysis record, not in NIST P-521 or `doc/p2mr-pqc.md` (lines 167–178). By unique prime factorization, two events `n_twist = h * q` and `n_twist = h' * q'` with prime `q, q'` and distinct `h, h' in {1, 3, 5, 7}` can coincide only at `n_twist in {15, 21, 35}` (and never at `105 = 3 * 5 * 7`). On `F_{2^521 - 1}`, Hasse's bound gives `n_twist > 2^520`, so the four events are strictly disjoint. Summing them without fictitious overlaps gives factor `176/105` (`1.676`), probability `0.009283`, and expected count `802.05 +/- 28.32` (refined `803.34`), undercounted by `63.80` curves (`7.95%`).

### Why it matters

NIST P-521 parameters and Bitcoin verification are unaffected. However, a reader or follow-up researcher testing sampled point counts against the record's `0.00854` rate and `680–800` band sees the true model expectation (`802.05`) fall outside the stated unremarkable range (`2.35` Poisson standard deviations above `738`).

## FND-093216 — Census divides the timestamp window twice and keeps even cofactors

- Severity: **informational** · Reviews: 3
- Full record: [FND-093216](https://shrincs.review/findings/FND-093216/)

The note divides 1,296,000 timestamps by 361.13 and calls 3,588.7 the number of first-hit curves. That window already has one prime-order curve per timestamp. Its cofactor sum also keeps even values an odd twist order cannot have.

### What is happening

This is about a census note, not about SHRINCS. A first-hit curve here is the prime-order curve for one timestamp, so the window holds 1,296,000 of them. Dividing by 361.13 says how often one random trial has prime order. It does not shrink that set. The sum also keeps cofactors 2, 4, 6, 8, and 10. A prime greater than 2 is odd. The field size 2^521 minus 1 is odd, so the next integer is even. The two orders add to twice that integer. An odd curve order leaves an odd twist order, which has no even cofactor.

### Why it matters

Treating 3,588.7 as the population divides the twist counts by 361.13 a second time. The five even terms are 137/120, about 1.142, of a harmonic total near 2.929. They cannot occur, so 0.00811 stays high once the population is 1,296,000. The note uses both figures to say that nothing is wrong.
