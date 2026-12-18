# Recorded evidence — Correct cofactor factorization, Cheon cost and Curve448 comparison figures

Question: Should the notes use the fully factored cofactors and the recomputed Cheon, n+1 smoothness, small-cofactor and Curve448 discriminant figures?

## FND-096845 — A 502-bit cofactor still has known factors so Cheon cost is 195.26 bits not 250.704

- Severity: **informational** · Reviews: 2
- Full record: [FND-096845](https://shrincs.review/findings/FND-096845/)

Independent integer check: 790328 divides n-1 and C is 502 bits with no prime <=200000 MATCH. C=1458105463*1647781915921980690468599*P391. d=790328*q1*q2 gives log2(sqrt(n/d)+sqrt(d))=195.25983 not 250.704. No Cheon run.

### What is happening

This is not about the hash-based signature scheme. The small-factor split and the 200000 trial are independently true on the documented group order. The 502-bit cofactor is not an unfactored remainder: 1458105463 and 1647781915921980690468599 divide it, and with a 391-bit integer they multiply back to n minus one. The nameable divisor 790328 times those two integers gives cost 2 to the 195.26, not 250.704. A follow-up that asks for further factoring of the 502-bit piece is already settled by that product.

### Why it matters

Readers who take 2 to the 250.704 as the auxiliary-input bound of this order inherit an obsolete table. The group-order bytes are unchanged. Deployed signatures still publish no auxiliary powers of the secret. No search algorithm was run here.

## FND-097387 — Null result puts the P-521 n+1 Cheon margin at 2^243.89 although larger divisors were already known

- Severity: **informational** · Reviews: 3
- Full record: [FND-097387](https://shrincs.review/findings/FND-097387/)

An archived null result gives the P-521 n+1 Cheon cost as 2^243.89 and treats the 488-bit cofactor as unfactored. That cofactor was already split into primes of 75, 145 and 270 bits. Over all 288 divisors the cost is 2^134.752 under the record's own formula and 2^174.589 under sqrt+d.

### What is happening

This is about an archived answer, not about SHRINCS or the NIST P-521 specification. Larger divisors of n + 1 were already recorded: the 488-bit rest is the product of a 75-bit, a 145-bit and a 270-bit prime. So n + 1 has 288 divisors, and the smallest cost under the answer's own formula is 2^134.752, at the 270-bit prime and its complementary divisor. The stated margin is 109.14 bits too high, and its open follow-up asks to factor a number already factored.

### Why it matters

A reader is told that the n + 1 margin sits near 2^244 and that the factorization is open. The known reduction from the generic 2^260.5 is 125.75 bits, not 16.61. The answer is right where it is explicit: its two figures, and its remark that 22193543 is the only prime below 2^40. Its conclusion stands too: the algorithm needs auxiliary inputs that P-521 Schnorr verification never exposes.

## FND-097514 — The 48-bit n+1 figure is the full 867-cofactor order, not the prime subgroup

- Severity: **informational** · Reviews: 2
- Full record: [FND-097514](https://shrincs.review/findings/FND-097514/)

Merged a=0 n+1 smoothness of 48.2 bits is #E+1 of the 867-cofactor class, not q+1. Independent Cornacchia+trial: 48.2-bit product divides N+1, not q+1; q+1 is 2*11*1427 (14.9 bits) vs P-521 8.8. No SEA. No Cheon.

### What is happening

This is not about the hash-based signature scheme. The 48.2-bit product divides the full group order plus one of that 867-cofactor class. It does not divide the 512-bit prime-subgroup order plus one. Trial division of that prime plus one below 200000 yields only 2 times 11 times 1427, about 14.9 bits. The question asked for n+1 of the prime-order curve or of the largest prime subgroup. The 39-bit gap versus P-521's 8.8 bits is a comparison of the full composite order, not of the subgroup the same write-up says Cheon's method needs.

### Why it matters

A reader who uses 48.2 bits as the Cheon auxiliary-group margin for the best a=0 candidate will overstate both the smooth part (14.9 versus 48.2) and the gap versus P-521 (about 6 bits versus 39). Named NIST curve bytes are unchanged.

## FND-098134 — The 502-, 513- and 521-bit cofactors are composite, not unclassified

- Severity: **informational** · Reviews: 3
- Full record: [FND-098134](https://shrincs.review/findings/FND-098134/)

Merged write-up leaves the 502-, 513- and 521-bit cofactors unclassified after reading size constants. Independent python3 -I: all four asked cofactors are composite; products of published factors match. No ECM. No SEA.

### What is happening

This is not about the hash-based signature scheme. Those four integers are formed from the published field prime and group order. Exact division and Miller-Rabin on the published integers split the 502-bit, 513-bit, and 521-bit leftovers into more than one odd prime each, so each is composite. The 516-bit twist leftover was already composite in the write-up. The size-constant header and the script-flag routine contain no such arithmetic, so they cannot answer a primality question about those integers. The assigned documentation span is the signature check, not a cofactor table.

### Why it matters

A reader who treats the three leftovers as unclassified will miss that all four asked cofactors are composite, with named factors already recorded. Named curve bytes are unchanged.

## FND-096992 — The record's own formula keeps 256 bits through h=85 not 64

- Severity: **informational** · Reviews: 2
- Full record: [FND-096992](https://shrincs.review/findings/FND-096992/)

Independent Decimal: GRV-064259's own 260.5-0.5*log2(6h) stays >=256 through h=85 (256.0028), not 64. h=86 is 255.9944. 6h<=512. Small-h table MATCH. p≡1 mod 3 MATCH. CURVE_N SHA bb13073c MATCH. No rho.

### What is happening

This is not about the hash-based signature scheme. The same closed form, half log2 of 3h, with the same 260.5-bit half-log of a 521-bit order, stays at or above 256 bits for every integer h through 85, not only through 64. That inequality holds exactly when 6h is at most 512, so h is at most 85.333. Decimal arithmetic gives 256.0028 bits at h = 85 and 255.9944 bits at h = 86. The small-h table, the residue 1 modulo 3, and the 0.792481250360578 constant match.

### Why it matters

A reader who copies 64 as the largest cofactor that still meets 256 bits under this convention inherits a cutoff 21 below the formula the record itself writes. Named curve bytes are unchanged. No discrete-log search was run.

## FND-097218 — Curve448 |D| = 4p-t^2 is 450-bit (log2 449.53), not ~446; 446 is the prime order L

- Severity: **informational** · Reviews: 2
- Full record: [FND-097218](https://shrincs.review/findings/FND-097218/)

TASK-083050 says Curve448/Decaf448 |D| is ~446-bit. p448 448 bits, #E=4L (L 446 bits), t=p+1-4L 225 bits -> D=4p-t^2 is 450 bits (449.535), |D|/4p 0.724 vs P-521 0.984. Fix the row to 450-bit; normalize by |D|/4p or log2D-log2p (1.535 vs 1.977).

### What is happening

P-521's number is right (|D| = 4p - t^2 = 523 bits, log2 522.98). Curve448's is not: with p = 2^448 -
2^224 - 1 and group order 4L (L the 446-bit prime), t = p + 1 - 4L is 225 bits and |D| = 4p - t^2 is
450 bits (log2 449.53). 446 is L's bit length, the prime subgroup order.

### Why it matters

Both |D| are about 4p: normalize by |D|/(4p) or log2|D| - log2 p: P-521 0.984 / +1.977 bits,
Curve448 0.724 / +1.535 bits. Quoting 446 would understate the curve's rigidity margin by ~3.5 bits
and mix the subgroup order with the discriminant.
