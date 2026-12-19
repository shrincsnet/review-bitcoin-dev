# Recorded evidence — Fix P-521 torsion census counts and the 17-torsion claim

Question: Should the P-521 torsion census be recomputed with a correct 2-torsion test, the exact 5-division polynomial, and the correct reading of the degree-8 gcd?

## FND-102841 — Torsion census misses 94 2-torsion curves and uses wrong psi_5

- Severity: **informational** · Reviews: 3
- Full record: [FND-102841](https://shrincs.review/findings/FND-102841/)

A merged P-521 torsion census over S_0..S_1135 misses 94 full 2-torsion curves (397 eliminated, 187 odd, not 303/281), gets 119 {2,3}-survivors (not 177), and uses a garbled psi_5(x) divisible by x that falsely rejects P-521; exact 5-torsion removes 31/119 (26.1%, 88 left), not 108/177 (61.0%).

### What is happening

This discrepancy concerns that record, not SHRINCS or Bitcoin consensus. Two algebraic errors invalidate every post-Euler count. First, checking only whether discriminant 108 - 27b^2 is a non-residue catches only the 303 single-root 2-torsion curves and misses all 94 three-root curves (divisible by 4). True 2-torsion removes 397 of 584 curves (68.0%), leaving 187 odd curves; 3-torsion removes 68 of 187 (36.4%), leaving 119 survivors, not 177. Second, the record's 5-division polynomial omits five terms including the constant term and corrupts four coefficients, making x = 0 a root on 100% of curves — falsely rejecting prime-order P-521 — while omitting the quadratic-residue check. Exact 5-torsion removes 31 of 119 survivors (26.1%, matching 5/24 = 20.8% theory), leaving 88 survivors, not 69.

### Why it matters

Pinned P-521 parameters in src/crypto/p521.cpp lines 94-112 and Schnorr verification in doc/p2mr-pqc.md lines 167-178 are unaffected. A reader relying on the record would adopt a broken 5-division polynomial that falsely eliminates prime-order curves and overstate the 5-torsion abort rate more than twofold (61.0% vs 26.1%).

## FND-102422 — P-521 3-torsion sieve eliminates 68 of 186 odd curves, not 62

- Severity: **informational** · Reviews: 3
- Full record: [FND-102422](https://shrincs.review/findings/FND-102422/)

GRV-067856 reports 62 curves eliminated at ell=3 (124 left) and 79 surviving {2,3,5,7} among the 583 P-521 QR curves in S_0..S_1134. Exact division-polynomial and EC checks prove 68 are eliminated at ell=3 (118 left), leaving 87 after ell=5 and 73 after ell=7.

### What is happening

This discrepancy is in a P-521 candidate sieve note rather than in SHRINCS or node consensus code. Exact division-polynomial root extraction and direct elliptic-curve scalar multiplication over the prime field of 2^521 - 1 elements show that 68 of the 186 odd curves have rational 3-torsion (leaving 118, not 124). The twist count is 66, so neither sign yields 62. Continuing the exact sequential sieve eliminates 31 at prime 5 (leaving 87, not 93) and 14 at prime 7 (leaving 73, not 79), invalidating every cumulative survivor count and the 33-survivor headline from prime 3 onward.

### Why it matters

The deployed P-521 curve, SHRINCS, and node verification are unaffected. However, a reader or downstream SEA workload estimate using the recorded table overstates post-3-torsion and post-7-torsion survivor counts by 6 curves (124 vs 118, 79 vs 73) and relies on an inconsistent 33-survivor table.

## FND-102724 — 42 of 59 P-521 twists in S_960..S_1079 have 2-torsion, so at most 17 (not 38) are torsion-free

- Severity: **informational** · Reviews: 3
- Full record: [FND-102724](https://shrincs.review/findings/FND-102724/)

Of 59 Euler-valid P-521 seeds in S_960..S_1079, exact root checks prove 42 have rational 2-torsion (including S_1059) and only 17 have odd order (8 survive {2, 3} on E(-b)). A note claiming 38 twists are torsion-free for primes l <= 29 therefore includes at least 21 even-order curves.

### What is happening

This discrepancy is in a P-521 twist-discriminant note and does not affect SHRINCS or the node verifier in `src/crypto/p521.cpp`. While the count of 59 valid seeds is exact, rational 2-torsion checks over the 521-bit field (which are invariant under negating the curve constant) prove that 42 of the 59 curves have at least one rational point of order 2. Only 17 curves have odd order, so at least 21 of the note's 38 "torsion-free" twists have even order—including its highlighted seed 1059. Exact 3-torsion checks further reduce the negative-root odd twists from 17 to 8 before testing primes 5 through 29.

### Why it matters

Deployed P-521 parameters and verification are unaffected. However, a reader reusing the note's 38-curve count or 16-of-38 fraction as statistics for torsion-free twists up to prime 29 relies on a sample dominated by even-order curves.

## FND-092195 — Eight x-coordinates are one subgroup, not the full 17-torsion

- Severity: **informational** · Reviews: 3
- Full record: [FND-092195](https://shrincs.review/findings/FND-092195/)

The null result prints a degree-8 gcd and then says the whole 17-torsion is rational, so 289 and 1156 divide the order. Degree 8 is the x-count of one cyclic subgroup. Those two divisors do not follow.

### What is happening

This is not about SHRINCS. One cyclic subgroup of order 17 has 8 x-coordinates. The full 17-torsion has 144, and the note already states that degree. A printed gcd degree of 8 matches one rational subgroup, not the full torsion. Divisibility by 289 does not follow, and divisibility by 1156 does not follow. Divisibility by 17 can still hold if the eight roots are accepted. That degree does not show that 289 fails to divide. The rows for 2 and for 3 were not rechecked.

### Why it matters

A reader can treat 289 and 1156 as known divisors of the order. The printed degree supports one cyclic subgroup only. The trace remainder of 2 modulo 17 can follow from divisibility by 17, because the field prime is 1 modulo 17. This check does not remove that remainder.
