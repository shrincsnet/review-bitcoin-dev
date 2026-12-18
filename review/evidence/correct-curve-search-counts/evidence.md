# Recorded evidence — Correct curve-search elimination counts and claims in the P-521 parameter notes

Question: Should the curve-search notes use the independently recomputed torsion eliminations, survivor counts, curve-count budgets and density estimates?

## FND-096321 — Plus 153 has three-torsion, so sixteen curves survive, not seventeen

- Severity: **informational** · Reviews: 2
- Full record: [FND-096321](https://shrincs.review/findings/FND-096321/)

Independent stdlib: 2-torsion list MATCH. psi_3 at +153 splits (deg 4) with 4 QR rhs roots, so E(+153) has F_p-rational 3-torsion. Survivors 10 +b and 6 -b = 16, not 17. No SEA. p521.cpp blob bb13073c MATCH.

### What is happening

This is not about the hash-based signature scheme. The degree-four three-division polynomial at plus 153 splits over the field, and all four roots have square right-hand sides. That curve is composite by three-torsion. Two-torsion matches the record. Sixteen curves remain, not seventeen.

### Why it matters

Later work that runs a point count on plus 153, or that treats seventeen as the sieve remainder, is counting a curve already eliminated. Named curve bytes are unchanged. No point counting was run here.

## FND-096726 — A 3-torsion sieve misses five fully split cases so 110 remain not 115

- Severity: **informational** · Reviews: 2
- Full record: [FND-096726](https://shrincs.review/findings/FND-096726/)

Independent python3 -I: 2-torsion gcd(x^p-x, cubic) is 320 of 500 MATCH. Extra 3-torsion with Legendre at every F_p root of psi_3=x^4-6x^2+4B x-3 is 70 (35+35), including five degree-4 splits: -1145, -1149, +1184, +1211, +1212. Eliminated 390, remaining 110, not 385/115. No SEA.

### What is happening

This is not about the hash-based signature scheme. Independent remainder arithmetic on the same degree-four division polynomial, with a quadratic-residue check at every field root, finds 70 extra three-torsion curves, not 65. Five of those are complete splits among curves that already passed two-torsion: minus 1145, minus 1149, plus 1184, plus 1211, plus 1212. That leaves 110, not 115. The 320 two-torsion count matches. The first ten listed survivors match because those five sit later.

### Why it matters

Later work that runs point counting on the published 115-list, or that treats seventy-seven percent as the two- and three-torsion cut, is reading a short three-torsion sieve. Named curve bytes are unchanged. No group orders were counted here.

## FND-096657 — Negating c revives the 552 twists; 362 have rational 2-torsion

- Severity: **informational** · Reviews: 2
- Full record: [FND-096657](https://shrincs.review/findings/FND-096657/)

A null-result record answers the unnegated equation and says no twist exists, count zero. The question explicitly negates c, which makes b exist over F_p for all 552 rejected candidates. Of those, 362 have rational 2-torsion.

### What is happening

That reason uses the original sign. The question explicitly flips the sign of c first. With the sign flipped, the equation for b does have base-field solutions for all 552 rejected candidates, because the field prime is 3 mod 4 and flipping the sign flips whether the right-hand side is a square. Counting rational points of order 2 on the resulting twists gives 362, not zero.

### Why it matters

It matters for the record and for anyone planning the follow-up encoding analysis. The rejected half is not settled by non-existence once the sign flip in the question is applied. A rational point of order 2 is only one requirement for the encoding, so 362 is the count for the criterion asked, not a claim that all 362 pass every later check.

## FND-097343 — Rational 5-torsion on y^2=x^3-3x+888 over F_{2^521-1}

- Severity: **informational** · Reviews: 3
- Full record: [FND-097343](https://shrincs.review/findings/FND-097343/)

A null-result record says torsion for repdigit b values was not computed and needs point counting. On the tasked a=-3 curve with b=888 there is an explicit rational point of exact order 5, so the group order is composite and b=888 is not a prime-order candidate.

### What is happening

For coefficient 888 on the tasked curve, no point count is needed. There is an explicit rational point, given in the technical details, that lies on the curve and has exact order 5: its first four multiples are not the identity and its fifth multiple is. That gives four rational points of order 5. A group containing such a point has order divisible by 5, and the group is far larger than 5, so its order is composite.

### Why it matters

It matters because coefficient 888 was being screened as a possible prime-order candidate. The explicit torsion point rules it out directly. The other coefficient and the twist cofactors stay open, so the correction is narrow: one value is settled, the rest is not.

## FND-097666 — Null result calls the discriminant bracket vacuous, but one curve of the tasked family has prime order

- Severity: **informational** · Reviews: 2
- Full record: [FND-097666](https://shrincs.review/findings/FND-097666/)

Misalignment cross-check of a null result on the discriminant bracket for b in [1751, 2000]: confirmed. The record says no prime-order curve exists in the range, relying on six orders of a = 0 curves. The task asks about a = -3, where y^2 = x^3 - 3x - 1984 has prime order and 523-bit discriminant.

### What is happening

This is about NIST P-521 research curves, not SHRINCS itself. The earlier count covers curves with no linear term. The question asks about the P-521 shape, with linear coefficient minus three. These are different families. With constant term minus 1984, the P-521 shape has prime order: the stated prime order sends a point on the curve to infinity and lies within the Hasse interval, so it is the group order. This curve's discriminant has 523 bits, inside the requested interval.

### Why it matters

Yes, for the recorded answer. Calling the range empty hides its one prime-order curve of the P-521 shape, which does meet the requested interval. The remarks that the upper bound is automatic and the lower bound is not implied by Hasse still stand. The mistake is which family was counted, not a defect in the deployed curve.

## FND-096952 — Null result lets the always-supersingular premise stand, but the P-521 field prime is 1 mod 3

- Severity: **informational** · Reviews: 2
- Full record: [FND-096952](https://shrincs.review/findings/FND-096952/)

Misalignment cross-check of a sextic-partition null result: confirmed. The record says the claim that curves y^2 = x^3 + b over 2^521 - 1 are always supersingular survives, and lists the prime as 2 mod 3. The prime is 1 mod 3, and b = 2002 gives a point of order 3, so the order is not p + 1.

### What is happening

The prime is one modulo three, not two, because two to the 521st is two modulo three and subtracting one leaves one. Such curves are supersingular only when the prime is two modulo three, so here they are ordinary. Also, 2002 is a square, and the point with x zero on that curve has order three, since doubling gives its negative. Three divides the group order but not the prime plus one.

### Why it matters

Yes, for the conclusion. The always-supersingular statement is false for every coefficient, not merely unmeasured. The partition is cheap: the six classes hold 45, 47, 38, 42, 38 and 40 coefficients. Earlier records on nearby intervals already give the correct residue. The deployed curve has linear coefficient minus three, so this is a mistake in the record, not a defect in the curve.

## FND-098013 — Further 2^521-k primes may have k = 1 (mod 3); 2^521-115 is one

- Severity: **informational** · Reviews: 2
- Full record: [FND-098013](https://shrincs.review/findings/FND-098013/)

Merged write-up splits 2^521-k mod 3 correctly, then says any further prime must have k=0 (mod 3). Odd k=1 (mod 3) still gives residue 1. 2^521-115 has k=115=1 (mod 3), 521 bits, no factor <=10^6, and 40-base Miller-Rabin true. 2^521-3 is composite (base-2 witness).

### What is happening

This is not about the hash-based signature scheme. The three-way split is right, and it already lets offset 1 keep residue 1. Later odd offsets that are 1 modulo 3 keep that same residue. 2^521 minus 115 has offset 115, which is 1 modulo 3, has 521 bits, has residue 1, has no factor up to a million, and passes a forty-base witness test. That is a further 521-bit candidate in the residue-1 class. The first residue-2 offset, 3, fails a base-2 witness test.

### Why it matters

A reader who takes "any further prime must have offset 0" will put every nearby alternative field into the residue-2 class. The question asked which nearby primes fall in each class. Named curve bytes are unchanged.

## FND-097788 — The empty-range 1/80 density is 4.5/ln(p), not the odd-integer 2/ln(p)

- Severity: **informational** · Reviews: 2
- Full record: [FND-097788](https://shrincs.review/findings/FND-097788/)

Merged write-up prices emptiness at 1/80 after a two-torsion filter, expecting 1.06 hits and P(none)=0.35. 1/241 is 1.5/ln(2^521). Times three is 4.5/ln(2^521)≈1/80. Odd 521-bit integers have density 2/ln(2^521)≈1/181. (79/80)^85 matches 0.35. No SEA.

### What is happening

This is not about the hash-based signature scheme. A random integer near 2^521 has prime density about one in 361. Among odd integers of that size it is about one in 181. The printed one in 241 is 1.5 over ln of 2^521. Times three for the even-order filter is 4.5 over that logarithm, one in 80. The binomial (79/80)^85 is 0.343, matching 0.35, so the arithmetic follows one in 80, and one in 80 is not the odd-integer density. With one in 181, eighty-five trials expect 0.47 hits and empty with probability 0.62.

### Why it matters

A reader who takes one in eighty as the filtered density will overstate expected hits about 2.3 times versus the odd-integer heuristic, and will understate how ordinary emptiness is. Named curve bytes are unchanged. The eighty-five counts were not rerun.

## FND-096077 — A 10,600-curve 45-digit budget uses 2,000 expected curves, not 4,480

- Severity: **informational** · Reviews: 3
- Full record: [FND-096077](https://shrincs.review/findings/FND-096077/)

Independent stdlib: C_516 identity MATCH. Record 2,000/4,600/10,600 is Poisson N=2000 (99.5%). Published 45-digit table is 4,480 default / 4,949 power-1; 10,600 curves then 90.6%. No ECM.

### What is happening

This is not about the hash-based signature scheme. Those three percentages are the Poisson law with expected count 2,000. The published 45-digit table at that bound lists 4,480 expected curves for the default polynomial, or 4,949 for power 1. After 10,600 curves that table gives about 90.6 percent detection, not 99.5. Reaching 99.5 percent would take about 23,700 curves. The cofactor identity itself matches: 516 bits, composite, no odd prime factor below 100,000.

### Why it matters

Later work that treats 10,600 curves as a 99.5 percent 45-digit screen is reading an expected-count of 2,000 rather than the published 4,480. The curve's public-key checks and the no-oracle Schnorr verifier are unchanged. No factor search was run here.
