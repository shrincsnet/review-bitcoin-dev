# Recorded evidence — Fix wrong values in P-521 curve data tables

Question: Should the wrong entries in the torsion sieve lists, the 60-69 twist trace table and the volcano baselines be replaced with the verified values?

## FND-101530 — P-521 11/13 torsion sieve swaps S_788 and S_862 between prime-divisor lists

- Severity: **informational** · Reviews: 3
- Full record: [FND-101530](https://shrincs.review/findings/FND-101530/)

GRV-066686 lists S_862 as divisible by 11 only and S_788 as divisible by 13 only among the 73 small-divisor survivors. Exact division-polynomial and scalar-multiplication checks prove the reverse: 11 | #E(+b_788) (13 does not) and 13 | #E(+b_862) (11 does not).

### What is happening

This discrepancy is in a P-521 candidate sieve note rather than in the SHRINCS signature scheme. Exact division-polynomial root extraction and direct elliptic-curve scalar multiplication over the prime field of 2^521 - 1 elements show that S_788 and S_862 are swapped. Curve S_788 has rational 11-torsion points and no rational 13-torsion, whereas curve S_862 has rational 13-torsion points and no rational 11-torsion.

### Why it matters

The deployed P-521 curve, SHRINCS, and node verification are unaffected, and the headline counts of 15 eliminated curves and 58 survivors stay unchanged. However, a reader or downstream cofactor check using the recorded table assigns the wrong prime factor to both S_788 and S_862.

## FND-101028 — All seven Frobenius traces in the candidate 60-69 twist summary table contradict their own group orders

- Severity: **informational** · Reviews: 2
- Full record: [FND-101028](https://shrincs.review/findings/FND-101028/)

An earlier summary table covering seeds 60 through 69 prints correct negative-root twist orders and composite factorizations for all seven valid curves, yet every row prints an incorrect Frobenius trace that disagrees with field prime plus one minus group order, even modulo ten thousand.

### What is happening

This finding concerns an arithmetic record in this repository rather than SHRINCS itself: every Frobenius trace in all seven rows of that summary table contradicts the corresponding group order printed in the same row. By definition, the Frobenius trace equals the field prime plus one minus the group order. Even checking the last four decimal digits reveals the mismatch on every line, and row 60 displays row 63's negative trace instead of its true positive trace.

### Why it matters

Anyone reusing the published trace column for quadratic discriminant checks or twist sanity tests will derive false discriminants. The underlying all-composite conclusion for seeds 60 through 69 remains true, and P-521 parameters and node signature verification are unaffected.

## FND-100793 — Hurwitz-Kronecker q-volcano baselines for q=3 and q=5 are wrong (q=3 h>=1 is 24.44% prime-order / 30.56% all)

- Severity: **informational** · Reviews: 2
- Full record: [FND-100793](https://shrincs.review/findings/FND-100793/)

A merged P-521 volcano note claims Hurwitz-Kronecker P(h_3=0)=83.33% (h>=1: 16.67%, E=0.1875) and P(h_5=0)=93.33% (6.67%, E=0.0694). Exact GL_2(Z/q^k Z) and Deuring class-number sums give h_3>=1 = 30.56% all / 24.44% prime-order (E=0.3462/0.2769) and h_5>=1 = 9.67% all / 6.11% prime-order.

### What is happening

This discrepancy is about that P-521 volcano-baseline note, not about SHRINCS itself. Hurwitz-Kronecker class-number weighting increases, rather than reduces, the weight of divisible conductors. Exact GL_2(Z/q^k Z) counts and Deuring class-number sums give P_HK(h_3>=1) = 11/36 (30.56%, E = 0.3462) over all curves and 11/45 (24.44%, E = 0.2769) for prime-order curves (3 not dividing n). For q = 5, exact values are 29/300 (9.67%, E = 0.1008) over all curves and 29/475 (6.11%, E = 0.0637) for prime-order curves.

### Why it matters

P-521 parameters in src/crypto/p521.cpp lines 94-112 and Schnorr verification in doc/p2mr-pqc.md lines 167-178 are unaffected. However, a reader testing empirical SEA volcano histograms against the note's 16.67% baseline for q = 3 would falsely flag normal ~24.4% prime-order or ~30.6% general rates as anomalous.
