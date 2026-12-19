# Recorded evidence — Correct skipped P-224 and P-256 candidate records

Question: Should the skipped-candidate notes use the already known indices, orders, traces and discriminant factors for P-224 and P-256?

## FND-090269 — Skipped P-256 candidate 876 twist order is published and yields exact 21.649-bit CRT leakage (M_crt = 3288967)

- Severity: **informational** · Reviews: 3
- Full record: [FND-090269](https://shrincs.review/findings/FND-090269/)

A null-result record claims the skipped curve field is ambiguous and its order uncomputed, giving no M_crt. The slice uniquely selects P-256 candidate 876 (S_875), whose order was already published; complete twist factorization proves M_crt = 3,288,967 (21.649 bits).

### What is happening

This finding is about a false uncomputability conclusion in that skipped-candidate twist record, not about SHRINCS or any deployed library. The task's axis and slice explicitly name the single skipped prime-order candidate in NIST P-256's recovered 1997 seed stream (candidate 876, S_875), not P-521 (which has zero skipped prime-order candidates). Moreover, two earlier merged records already published its exact 256-bit prime order n_skip and twist factorization 3 * 11 * 37 * 8081 * C_233. Direct verification confirms [n_skip]*P = O on the reconstructed curve and completely factors C_233 = 5,912,232,803 * P_201 into two primes both exceeding 10^9. Excluding 2 and 3, the exact answer is M_crt = 11 * 37 * 8081 = 3,288,967, giving 21.649203 bits of leakage for full points and 20.649204 bits for x-only outputs.

### Why it matters

The record incorrectly left a completely computable quantitative question unanswered despite published inputs. NIST P-521 parameters and deployed node code are unaffected.

## FND-101210 — P-224 skipped-candidate traces were already merged; positive-trace comparison is defined

- Severity: **informational** · Reviews: 3
- Full record: [FND-101210](https://shrincs.review/findings/FND-101210/)

A merged trace-bias note claims the 3 skipped P-224 prime-order candidates have no known indices, orders, or traces and speculates they have negative traces. Earlier merged records already gave k=777, 1485, 5736 with verified positive traces (+0.3757, +0.0154, +0.3105), matching P-521's +0.1255.

### What is happening

This discrepancy concerns that P-521 and P-224 provenance note, not the SHRINCS signature scheme or Bitcoin consensus rules. Earlier merged records from the previous day already published and verified the exact indices (777, 1485, and 5736), seeds, 224-bit prime orders, and positive traces of all three skipped P-224 candidates alongside accepted index 7026. All three have 224-bit orders below the field prime and strictly positive normalized traces (+0.3757, +0.0154, and +0.3105, versus +0.4558 at 7026), matching P-521's positive sign (+0.1255).

### Why it matters

P-521 constants in src/crypto/p521.cpp lines 94-112 and Schnorr verification in doc/p2mr-pqc.md lines 167-178 are unaffected, and no trace bias appears across the five curves. However, a reader relying on the note would falsely conclude that the three skipped P-224 traces remain uncomputed and carry opposite trace sign to P-521.

## FND-101369 — Skipped P-224 CM discriminants miss primes 5881, 1039, and 17183

- Severity: **informational** · Reviews: 2
- Full record: [FND-101369](https://shrincs.review/findings/FND-101369/)

Exact trial division (< 10^6) of |D| = 4*p_224 - t^2 for skipped P-224 curves k=777, 1485, 5736 shows GRV-067298 missed 5881 (k=777, leaving 196b C196) and 1039, 17183 (k=5736, leaving 197b C197), and misstated cofactor bits (208b/211b, not 213b/215b). P-521 checks stand.

### What is happening

This discrepancy is in that archived note, not in SHRINCS, P-521, or Bitcoin verification. Three primes below 18,000 were missed: candidate 777's cofactor is divisible by 5,881 (leaving a 196-bit composite cofactor), and candidate 5736's cofactor is divisible by 1,039 and 17,183 (leaving a 197-bit composite cofactor). Two printed cofactor bit lengths are also wrong: candidate 777's printed cofactor has 208 bits (not 213), and candidate 1485's has 211 bits (not 215), though candidate 1485 misses no prime below one million.

### Why it matters

Curve parameters, P-521 checks, and node verification are unaffected. However, a reader computing square-free CM discriminants, conductors, or class-number bounds from those claimed million-free cofactors starts from wrong cofactors and wrong bit lengths.
