# Recorded evidence — Correct P-521 group-order, embedding-degree and twist-leakage facts in comments

Question: Should the P-521 comments be updated so the n-1 factorization, embedding degree, twist leakage and LiftX behavior match the verified arithmetic?

## FND-092242 — P-521 n-1 has a 391-bit prime factor certifying n via Pocklington

- Severity: **informational** · Reviews: 3
- Full record: [FND-092242](https://shrincs.review/findings/FND-092242/)

Confirms MIS-001839 on GRV-061138: GRV-061138 claims only 51 bits of P-521 n-1 are factored and ECPP is the only deterministic primality route. In fact n-1 = 2^3*7*11*1283*1458105463*1647781915921980690468599*P391 where P391 is a 391-bit prime (P391^2 > n) passing Pocklington witness a=2.

### What is happening

The 51-bit figure counts only small trial-division factors and misses the complete factorization of `n - 1`. Exact arithmetic on the pinned P-521 group order `n` shows `n - 1 = 2^3 * 7 * 11 * 1283 * 1458105463 * 1647781915921980690468599 * P391`, where `P391` is a 391-bit prime whose square already exceeds `n` (`P391^2 > n`). With witness `a = 2`, both Pocklington conditions hold exactly: `2^(n - 1) == 1 (mod n)` and `gcd(2^((n - 1) / P391) - 1, n) == 1`.

### Why it matters

The primality of P-521's order `n` is unaffected, but claiming that `n - 1` has only 51 factored bits and that ECPP is the sole deterministic certification route is factually wrong.

## FND-092687 — P-521 embedding degree is divisible by 2, not by 8

- Severity: **informational** · Reviews: 3
- Full record: [FND-092687](https://shrincs.review/findings/FND-092687/)

Independent python3 -I on CURVE_N: p^{(n-1)/2}≡1, p^{(n-1)/4}≡1, p^{(n-1)/8}≡-1 so v2(ord_n(p))=1. 7, 11, 1283 still divide k. Smooth divisor inside k is 197582; 790328 does not divide k. k>1.98e12 still ≫2^10. Catalog 8|k claim is false.

### What is happening

This finding is about a merged NIST P-521 catalog record, not the SHRINCS signature scheme. Independent residues of the field prime raised to the group order minus one, divided by successive powers of two, show that eight does not divide the embedding degree: the order is even, and it is not divisible by four. The odd primes 7, 11, and 1283 still divide it. The smooth divisor inside the embedding degree is 197582. The product 790328 does not divide it.

### Why it matters

The pairing reduction still does not arise: the embedding degree remains larger than 10^12, far above two to the tenth. Named node constants and the verify-only 521-bit surface are unchanged. A reader of the full-multiplicity-of-eight sentence can treat that factorisation as settled when the residues show only a single factor of two.

## FND-092346 — P-521 twist leakage is 60.43 bits (5*7*69697531*635884237), not 5.13 bits

- Severity: **informational** · Reviews: 2
- Full record: [FND-092346](https://shrincs.review/findings/FND-092346/)

GRV-061360 claims P-521 twist order is 5*7*C_516 and omitted on-curve checks leak only 5.13 bits full-point / 4.16 x-only on E_{-b}[35]. In fact 2^522-n = 5*7*69697531*635884237*P_461, giving 60.43 bits full-point (~59.43 x-only) leakage; p521::LiftX still blocks twist points.

### What is happening

The twist order `2^522 - n` has two additional easily solved prime factors:
`69,697,531` and `635,884,237`, leaving a 461-bit cofactor `P_461`. Their
product with `5 * 7` is `M = 1,551,184,646,225,159,645`, giving **60.43 bits**
of full-point small-subgroup leakage (and ~59.43 bits x-only) if on-curve
validation is omitted — 55.3 bits more than the record's 5.13-bit figure.

### Why it matters

No defect in pinned `src/crypto/p521.cpp` is claimed, because its decompression
path checks the curve equation and rejects twist coordinates. However,
understating conditional invalid-curve leakage by 55 bits misrepresents the
cost of omitting on-curve validation in a P-521 implementation.

## FND-093169 — LiftX accepts shared main/twist x-coordinates such as x = 4

- Severity: **informational** · Reviews: 3
- Full record: [FND-093169](https://shrincs.review/findings/FND-093169/)

GRV-061729 claims p521::LiftX rejects all quadratic-twist x-coordinates. Over F_(2^521-1), at x = 4 (and 13 other x in 1..59), both 52+B and 52-B are quadratic residues, so LiftX(4) succeeds and returns an E_+b point rather than rejecting x = 4, while the twist group remains unreachable.

### What is happening

This discrepancy affects only the archived record's input-domain wording, not the node's cryptographic safety. On `y^2 = x^3 - 3x + B` and its quadratic twist `y^2 = x^3 - 3x - B` over `p = 2^521 - 1`, the twist maps `x` to `-x`, so `x` and `-x` are not disjoint across the two curves. Whenever both `x^3 - 3x + B` and `x^3 - 3x - B` are quadratic residues modulo `p`, `x` is a valid `x`-coordinate on both curves. At `x = 4` (and 13 other integers in `1..59`), both `52 + B` and `52 - B` are squares, so `LiftX` (`src/crypto/p521.cpp`, lines 420-431) accepts the 66-byte encoding of `4` and returns a main-curve point rather than rejecting it.

### Why it matters

The node's twist safety still holds because `LiftX` always lifts onto `E_+b`, making twist group membership unreachable. However, claiming `LiftX` rejects every twist `x`-coordinate misstates the function's domain and contradicts the earlier shared-coordinate counterexample that the record itself cites.

## FND-093662 — Separate x-only twist queries leak 56.770933 bits, not 56.428076

- Severity: **informational** · Reviews: 3
- Full record: [FND-093662](https://shrincs.review/findings/FND-093662/)

GRV-062193 claims four separate prime-order x-only twist queries on P-521 leak log2(M/16) = 56.428076 bits by subtracting 4 full sign bits. Exact Shannon entropy H_x(q) = log2(q) - (q-1)/q sums to 56.770933 bits because the zero residue has no sign ambiguity (gap sum 1/q = 0.342857 bits).

### What is happening

Subtracting one full bit per prime query treats every residue as part of a two-element sign pair, ignoring the zero residue which is its own negation and has no sign ambiguity. For any odd subgroup order, the zero residue occurs with probability one divided by the order and loses zero bits of sign information, so exact Shannon entropy is the base-2 logarithm of the order minus one less than the order divided by the order. Summing across the four primes gives 56.770933 bits, not 56.428076 bits.

### Why it matters

The deployed P-521 parameters and implementation are unaffected. However, the error understates four-query leakage by 0.342857 bits—primarily because the small primes 5 and 7 lose only 0.800000 and 0.857143 bits rather than 1 bit each—and propagates an inaccurate closed-form formula into the research record.

## FND-093719 — Null result calls the 36-divisor n+1 minimum the best n+1 bound although the cofactor is already factored

- Severity: **informational** · Reviews: 2
- Full record: [FND-093719](https://shrincs.review/findings/FND-093719/)

The null result minimizes Cheon's n+1 time-query cost over the 36 divisors of the smooth part and reports 2^243.8913, 8.41 bits above the n-1 known-divisor bound. The cofactor was already split into three primes. Over all 288 divisors the minimum is 2^174.5887, below both n-1 bounds.

### What is happening

The restricted minimum is correct. The wider statements are not. A merged record from the day before gives the complete factorization. The order plus one then has 288 divisors, and the lowest cost is about 174.59 bits, about 69 bits below the reported value. That is about 61 bits below the known-divisor bound for the order minus one and about 21 bits below its best value. The comparison runs the other way.

### Why it matters

Curve parameters and node code do not change, and the deployed scheme still publishes no auxiliary inputs. The stored comparison changes: a reader learns the plus-one side is weaker and the question open, while the published factorization shows a lower plus-one cost than either minus-one bound.
