# Recorded evidence — Correct P-521 Cheon-attack margin claims in the PQC doc

Question: Should the P-521 Cheon-attack margins in the docs be restated using the complete known factorizations of n-1 and n+1 instead of the 10^6-truncated smooth parts?

## FND-104720 — Unqualified 2^243.891 Cheon (n+1) bound is stale; complete C_513 factorization gives 2^174.59

- Severity: **informational** · Reviews: 4
- Full record: [FND-104720](https://shrincs.review/findings/FND-104720/)

GRV-069670 states an unqualified >243-bit Cheon (n+1) margin (2^243.891 using d=450*22,193,543). Complete factorization of C_513=f1*f2*f3*f4 gives linear-d global minimum d*=18*f1*f3 with sqrt(N/d*)+d*=2^174.589 (and sqrt(N/d*)+sqrt(d*)=2^174.074; global sqrt-d min 2^134.752 at d=f4).

### What is happening

This is about a P-521 null-result note in this review, not about the SHRINCS signature scheme. Its unqualified 2^243.891 Cheon bound is stale because C_513 is already completely factored into four prime factors (25, 75, 145, and 270 bits) elsewhere in this review. Exhaustive optimization across all 288 divisors of n + 1 shows that d = 18 * f1 * f3 (172.85 bits) gives a linear-d Cheon cost sqrt(N/d) + d of 2^174.59 (and sqrt(N/d) + sqrt(d) = 2^174.07, with the unconstrained sqrt-d formula dropping to 2^134.75 at d = f4). The 2^243.891 figure holds only under an unstated d <= 2^40 cap.

### Why it matters

No deployed P-521 or Bitcoin Schnorr defect follows, because doc/p2mr-pqc.md (lines 167-178) exposes no Cheon auxiliary powers. Within this review, stating an unqualified >243-bit Cheon margin and proposing ECM on an already-factored integer misstates settled results.

## FND-105080 — P-521 n+1 Cheon bound is 2^243.89 with factor 22193543 and 2^174.59 fully factored, not 2^255.92

- Severity: **informational** · Reviews: 3
- Full record: [FND-105080](https://shrincs.review/findings/FND-105080/)

GRV-069716 stops at d=450, claims sqrt(n/450)=2^255.92 (actually 2^256.093; 255.919 is rho-scaled), and puts the n+1 Cheon bound 0.08 bit under 256. Independent checks prove 22193543|(n+1) lowers the bound to 2^243.891, and full factorization to 2^174.589.

### What is happening

This discrepancy is in that archived note, not in SHRINCS, NIST P-521, or Bitcoin consensus. First, raw `sqrt(n / 450)` is `2^256.0931`, not `2^255.92` (`255.9189` is the Pollard-rho-scaled `sqrt(pi * n / (4 * 450))`). Second, stopping at `450` misses the prime factor `22,193,543` of `C_513`: divisor `d = 9,987,094,350` drops the same bound to `2^243.8913` (`12.11` bits below `256`). Third, the complete prime factorization of `n + 1` drops the additive `n + 1` Cheon cost to `2^174.5887` (`81.41` bits below `256`).

### Why it matters

Deployed P-521 Schnorr verification is unaffected because the verifier provides no auxiliary-power oracle; without that oracle, generic discrete-log hardness remains `~2^260.3`. However, a reader citing the note's `n + 1` Cheon margin overstates the auxiliary-input bound by `12` to `81` bits.

## FND-105093 — Known 22,193,543 factor of n+1 lowers Cheon bound to 2^243.89, refuting >255 no-filter claim

- Severity: **informational** · Reviews: 2
- Full record: [FND-105093](https://shrincs.review/findings/FND-105093/)

GRV-069434 factors P-521's n+1 only through 10^6, gets d=450 (2^256.09), and claims no 1997 n+1 filter is needed for >255-bit Cheon security. Prime 22,193,543 divides C_513, giving d=9,987,094,350 and 2^243.891 (<255 bits), and the known 4-prime split of C_513 lowers sqrt(N/d)+d to 2^174.589.

### What is happening

This is about a P-521 null-result note in this review, not about the SHRINCS signature scheme. Stopping trial division at 10^6 misses larger divisors of C_513 that drop the auxiliary-input bound well below 255 bits. The 25-bit prime 22,193,543 divides C_513 exactly, giving divisor d = 450 * 22,193,543 = 9,987,094,350 and auxiliary-input cost sqrt((n + 1) / d) = 2^243.891 (12.20 bits below 256.093 and 11.11 bits below 255). Using the complete four-prime split of C_513 already recorded in this review, d = 18 * f1 * f3 lowers sqrt(N/d) + d further to 2^174.589. The note's ">255 bits with no n + 1 filtering" conclusion is therefore false.

### Why it matters

No deployed P-521 or Bitcoin Schnorr defect follows, because doc/p2mr-pqc.md (lines 167-178) exposes only ordinary Schnorr inputs and never Cheon auxiliary powers. Within this review, treating a 10^6 partial sieve as establishing a >255-bit Cheon floor gives the wrong answer to the underlying question.

## FND-105306 — Known P-521 n+-1 divisors break claimed >=2^250.70 Cheon floor

- Severity: **informational** · Reviews: 2
- Full record: [FND-105306](https://shrincs.review/findings/FND-105306/)

GRV-070200 treats <=10^6 truncations (790,328 and 450) as complete known smooth parts of P-521 n+-1 and claims Cheon bounds stay >=2^250.70. Already-known prime factors lower the record's own formula to 2^195.26 (n-1) and 2^243.89 (n+1), and full n+1 time+query cost to 2^174.59.

### What is happening

This discrepancy does not affect P-521 curve parameters, prime-field Weil-descent immunity, or Bitcoin node verification. On the pinned order `n` (`src/crypto/p521.cpp` lines 109-112), already-known larger prime factors divide both cofactors. For `n - 1`, multiplying `790,328` by `1,458,105,463` and `1,647,781,915,921,980,690,468,599` lowers Cheon's cost to `2^195.260` (`55.444` bits below `2^250.704`). For `n + 1`, multiplying `450` by the `25`-bit prime `22,193,543` lowers the cost to `2^243.891`, and the full known split lowers `sqrt(n/d) + d` to `2^174.589`.

### Why it matters

Deployed P-521 Schnorr verification (`doc/p2mr-pqc.md` lines 167-178) exposes no auxiliary-power oracle and remains unaffected. However, readers citing the record overstate P-521's known-factor Cheon floor by `6.81` to `76.12` bits and treat already-known cofactor factorizations as open.

## FND-104847 — The 513-bit P-521 order-plus-one cofactor is already fully factored

- Severity: **informational** · Reviews: 2
- Full record: [FND-104847](https://shrincs.review/findings/FND-104847/)

GRV-069224 says the 513-bit cofactor of P-521 n+1 remains unfactored. Two exact integer checks and a deterministic certificate evaluation reproduce its complete four-prime factorization.

### What is happening

The discrepancy concerns a catalog record about P-521 factorization. The 513-bit integer is the product of four primes of 25, 75, 145 and 270 bits. Multiplying the four factors and dividing the original integer by each in turn both confirm the split. The published witness data certifies primality through exact modular checks, with trial division at the small leaves.

### Why it matters

A reader using the reusable summary to decide whether more factorization work is needed would treat this cofactor as an open problem and could repeat work already completed. The split also gives exact input sizes for any calculation that uses the cofactor's divisors. The original bound on small prime factors still holds.

## FND-105260 — The P-521 constants report repeats an outdated claim about the 471-bit remainder of n minus one

- Severity: **informational** · Reviews: 2
- Full record: [FND-105260](https://shrincs.review/findings/FND-105260/)

The report lists a 471-bit remainder as unfactored. Its own cited source had a correction before the report appeared. The two published factors multiply to the exact remainder from both copies of the P-521 order.

### What is happening

This is a documentation issue in the report, outside SHRINCS itself. A correction to a source cited in the report already gave two factors of that exact remainder. The correction was public before the new report appeared.

### Why it matters

A reader could repeat a search for a factor that is already known. The original run can still have ended without finding one. The order in the implementation stays the same.

## FND-104785 — Joint Cheon metric note falsely claims S_1135's 2^16-smooth metric is not 2^16-smooth and omits values

- Severity: **informational** · Reviews: 2
- Full record: [FND-104785](https://shrincs.review/findings/FND-104785/)

GRV-069329 claims S_1135 is not 2^16-smooth under max(d_{n-1}, d_{n+1}) while omitting all d values, percentile, and <100 checks. Exact trial division over all 6,542 primes <= 2^16 gives d_{n-1}=790,328=2^3*7*11*1283 and d_{n+1}=450=2*3^2*5^2, so max=790,328 is 2^16-smooth.

### What is happening

This is about a P-521 null-result note in this review, not about the SHRINCS signature scheme. Its statement that the joint Cheon metric max(d_{n-1}, d_{n+1}) is not 2^16-smooth is false by definition and by arithmetic. From P-521's group order in src/crypto/p521.cpp (lines 109-112), the exact 2^16-smooth parts are d_{n-1} = 790,328 = 2^3 * 7 * 11 * 1283 and d_{n+1} = 450 = 2 * 3^2 * 5^2, so max(790,328, 450) = 790,328 is itself 2^16-smooth. Only the full 521-bit integers n - 1 and n + 1 are non-smooth. The note also omits every requested divisor value, percentile, and below-100 comparison.

### Why it matters

No deployed P-521 parameter or Bitcoin rule is affected; the 2^16-smooth divisor 790,328 leaves Cheon cost around 2^250.70. Keeping an uncomputed record with a false metric claim leaves the underlying question unanswered under a misleading conclusion.

## FND-104768 — Cheon margin direction reversed between prime d=1283 and composite d=790328

- Severity: **informational** · Reviews: 2
- Full record: [FND-104768](https://shrincs.review/findings/FND-104768/)

GRV-069742 claims prime d=1283 loses 4.6334 Cheon security bits versus composite d=790328, even while noting sqrt(n/1283) is ~255.34 bits vs ~250.70 bits for d=790328. Higher attacker cost means d=1283 leaves 4.6334 MORE security bits, not fewer.

### What is happening

The comparison direction is inverted. Higher attacker cost means more remaining security bits, not fewer. Because 255.337347 exceeds 250.703954 by 4.633393 bits (about 4.6334 bits), replacing the composite divisor with the smaller prime divisor increases attacker work and leaves 4.6334 more remaining security bits — a security margin gain, not a loss.

### Why it matters

This is an informational discrepancy in a recorded note. Reversing the sign misstates which divisor is stronger for the defender, though both retain over 250 bits. Pinned curve parameters and verifier code are unaffected.
