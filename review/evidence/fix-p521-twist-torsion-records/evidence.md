# Recorded evidence — Correct twist torsion census and curve-order records for the a=-3 family

Question: Should the twist and torsion records be corrected so they stop mixing in j=0 results and miscounted censuses?

## FND-098339 — The twist 3-torsion census is 27 of 83, not 30

- Severity: **informational** · Reviews: 2
- Full record: [FND-098339](https://shrincs.review/findings/FND-098339/)

Merged write-up of the 1251..1500 twist-factor question counts 167/43/83 two-torsion MATCH, then 30 of 83 odd twists with 3-torsion and 53 coprime to 6. Independent 3-division plus residue test finds 27 of 83 and 56 coprime to 6. Twist order is 35 times a 516-bit cofactor MATCH. No point counting.

### What is happening

This is not about the hash-based signature scheme. Two-torsion of those twists is the field roots of the cubic, and that census matches 167, 43, and 83. Three-torsion of an odd-order twist is a field point of order 3: a field root of the 3-division polynomial whose curve cubic is a quadratic residue. That test finds 27 of the 83 odd twists, not 30, so the coprime-to-6 count is 56, not 53. The published twist order is odd, not 0 mod 3, and is 35 times a 516-bit cofactor.

### Why it matters

A reader who takes 30 of 83 and 53 coprime to 6 as the slice's small-factor table will under-count the coprime-to-6 twists by three and send the next 5-torsion check at the wrong 53. Named curve bytes are unchanged.

## FND-104106 — The P-521 twist estimate counts 11 residues excluded by prime order

- Severity: **informational** · Reviews: 2
- Full record: [FND-104106](https://shrincs.review/findings/FND-104106/)

A report gives 68.57% for a twist order divisible by neither 5 nor 7 after the curve order passes a prime test. Its calculation gives equal weight to all 35 residues. Removing the 11 impossible ones leaves 15 of 24, or 62.5%, under equal weights on those that remain.

### What is happening

This is a counting error in a P-521 research report outside SHRINCS itself. The calculation allows all 35 possible remainders of the curve order on division by 35. Eleven require a multiple of 5 or 7, which cannot be a prime of this size. Nine of those eleven were counted among the cases avoiding both divisors.

### Why it matters

The answer changes even if we keep equal weights. Of the 24 remaining cases, 15 avoid both divisors. That gives 62.5%. One case has both divisors, giving about 4.17%. The published curve still has both.

## FND-099180 — Non-normative 41-bit SHA-1 curve from seed 1087 has rational 2- and 3-torsion missed by prior census

- Severity: **informational** · Reviews: 2
- Full record: [FND-099180](https://shrincs.review/findings/FND-099180/)

A prior audit states that the non-normative 41-bit SHA-1 curve for seed 1087 has odd order with no prime divisor up to 23 and unproven compositeness. Direct calculation produces explicit field-rational points of order 2 and order 3 on that curve, proving 6 divides its order.

### What is happening

This finding concerns an earlier curve-sweep record rather than SHRINCS itself: direct arithmetic calculation produces explicit base-field coordinates of order two and order three on that exact negated-constant curve, proving six divides its order and settling its compositeness.

### Why it matters

Subsequent sweeps reading the earlier summary would treat that curve as free of small prime divisors and waste point-counting work on a known composite curve. Because seed 1087 fails the standard forty-bit validity check, no valid curve or node verification code is affected.

## FND-099001 — The 7-torsion write-up applies j=0 orders to the a=-3 seed family

- Severity: **informational** · Reviews: 1
- Full record: [FND-099001](https://shrincs.review/findings/FND-099001/)

Write-up of seeds 120-239 7-torsion uses the j=0 six-order table of y^2=x^3+b and lists 17 class-3 seeds. Named curve is y^2=x^3-3x+b. Independent: published t not in six Cornacchia traces; 7 divides n_twist not n; j=0 N mod 7 multiset {0,0,1,1,4,4}. Question unanswered. No srand48.

### What is happening

This is not about the hash-based signature scheme. The question asked which negative-root twists of the published 521-bit curve in that seed slice have seven dividing the group order, or a rational seven-torsion x-coordinate. The named source at p521.cpp lines 94 to 96 states the curve is y squared equals x cubed minus three x plus b. Independent integer arithmetic shows the published trace is none of the six j-zero traces from the published Cornacchia pair of four times the field, while seven divides the published quadratic-twist order and does not divide the published prime order.

### Why it matters

A reader who takes the seventeen-seed list as the seven-torsion screen of the published family will treat a j-zero class table as an answer for minus-three curves. Named curve bytes are unchanged. The seed list was not recomputed.

## FND-099226 — The 522-bit write-up applies j=0 classes to the a=-3 seed family

- Severity: **informational** · Reviews: 2
- Full record: [FND-099226](https://shrincs.review/findings/FND-099226/)

Question asked a point count of minus-three twists of seeds 792-799: how many n>2^521, and do any smaller orders test prime. Write-up answers with j=0 classes of y^2=x^3+b and computes no order. Independent: published t not in six Cornacchia traces. No srand48. No SEA.

### What is happening

This is not about the hash-based signature scheme. The question asked for a point count of the minus-three twists of those seeds, how many orders exceed two to the five hundred twenty-one, and whether any smaller order tests prime. The named source at p521.cpp lines 94 to 96 states the curve is y squared equals x cubed minus three x plus b. Independent integer arithmetic shows the published trace is none of the six j-zero traces from the published Cornacchia pair of four times the field. The sign identity holds for any curve over this field and does not make the j-zero class table apply to minus-three twists.

### Why it matters

A reader who takes the three-seed list as the crossing screen of the published family will treat a j-zero class table as an answer for minus-three curves. Named curve bytes are unchanged. The seed list was not recomputed. Whether any smaller order is prime remains unanswered.

## FND-098750 — The published-curve normalized trace is 0.1255455, not 0.1255365

- Severity: **informational** · Reviews: 3
- Full record: [FND-098750](https://shrincs.review/findings/FND-098750/)

Merged write-up of the sixty-timestamp KS question reports x=t/(2*sqrt(p))=0.1255365 for the published 521-bit curve. Independent Decimal from CURVE_N gives 0.12554550516. Title F_ST 0.5797 MATCH. KS 0.1753/0.2102 MATCH. Empirical D of sixty first-hit traces remains uncomputed. No srand48.

### What is happening

This is not about the hash-based signature scheme. The published field and group order give the Frobenius trace over twice the square root of the field equal to 0.1255455, not 0.1255365. The cumulative at the true ratio is 0.5797 at four decimals, matching the title. The five-percent and one-percent bounds match the closed square-root formulae. The question asked for the empirical distance and p-value of sixty first-hit traces; those remain uncomputed.

### Why it matters

A reader who takes 0.1255365 as the published curve's place on the semicircle sits it slightly left of 0.1255455. The cumulative at four decimals is unchanged. Named curve bytes are unchanged. The empirical distance is still open.
