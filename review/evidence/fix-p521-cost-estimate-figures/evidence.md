# Recorded evidence — Correct numeric cost and lattice estimates in the P-521 analysis section

Question: Should the P-521 analysis section in doc/p2mr-pqc.md replace its miscalculated lattice, Ekera, Cheon, cofactor and Dickman figures with the recomputed values?

## FND-098242 — None of m = 53..57 has a GH ball count below 2^-20

- Severity: **informational** · Reviews: 3
- Full record: [FND-098242](https://shrincs.review/findings/FND-098242/)

A merged write-up of the m=53..57 extra-point question reads node tests and script flags and leaves the probability unset. With published n, (||v||/GH)^{m+2} is about 2^61, 2^53, 2^44, 2^35, 2^26. None meets 2^-20. First drop is m=63. No lattice reduction.

### What is happening

This is not about the hash-based signature scheme. The assigned question names a closed formula: raise the ratio of that target length to the Gaussian heuristic of the embedding to the power of the embedding dimension, and ask which of 53, 54, 55, 56, and 57 first drops the expected extra-point count below one part in about a million. The cited paragraph is the even-Y Schnorr check over a 521-bit prime-order group. Substituting the published group order into that formula, with the usual centered (count plus two)-dimensional embedding, gives expected counts of about 2^61, 2^53, 2^44, 2^35, and 2^26. None is below 2^-20. The first count below 2^-20 is 63, and the heuristic length first exceeds the target only at 61.

### Why it matters

A reader who treats the write-up as an answer will think the five-count slice cannot be priced from the group order. It can, and every listed count is still far above the named threshold. Named group bytes are unchanged.

## FND-098664 — Known-order P-521 Ekera table uses unknown-order 521+2*ceil(521/s), misstating counts and s>=3 cutoff

- Severity: **informational** · Reviews: 3
- Full record: [FND-098664](https://shrincs.review/findings/FND-098664/)

A null-result record prices known-order P-521 Ekera (2019) at unknown-order 521+2*ceil(521/s) (783 at s=4; 1,043 at s=2, claiming <1,042 needs s>=3). Known-order P-521 uses 521+pad+ceil(521/s): 652+pad at s=4, 782+pad at s=2 (<1,042 at s>=2). +0 qubit invariance and <=2x floor survive.

### What is happening

This discrepancy does not affect SHRINCS or deployed node verification code. Because P-521 has a published 521-bit prime group order, the known-order Ekera (2019) construction applies, using two registers of sizes 521 plus padding and ceiling of 521 over s. Twice the ceiling applies only to unknown-order groups.

### Why it matters

Every row of the table overstates per-run additions and misses that s equal to 2 (782 plus small padding) already drops well below 1,042 additions, while +0 qubit overhead and the 2x asymptotic depth floor survive.

## FND-099929 — The 488-bit n-plus-one cofactor is already three published primes

- Severity: **informational** · Reviews: 3
- Full record: [FND-099929](https://shrincs.review/findings/FND-099929/)

Question asked GNFS of C_488 and Cheon if it splits into two ~244-bit primes, remaining >=2^138.5. Write-up MATCH GNFS 2^62.6, ECDLP 2^260.3, d=q1 2^138.55, then min 2^134.2 at d=450*q1. Independent: C_488 = q75*q145*q270. No Cheon run. No GNFS.

### What is happening

This is not about the hash-based signature scheme. Independent integer arithmetic shows the 488-bit cofactor equals the product of already-published 75-bit, 145-bit and 270-bit primes. The two-to-the-138.6 row matches the asked floor at one hypothetical 244-bit half. The two-to-the-134.2 row uses square-root-plus-square-root at four-hundred-fifty times that half, below the asked two-to-the-138.5 floor. A prior divisor census on the published factors using square-root-plus-d already recorded two-to-the-174.6.

### Why it matters

A reader who treats the 488-bit piece as still waiting for a 244-bit split, or who takes two-to-the-134.2 as the asked auxiliary-input floor, is reading an obsolete cofactor shape and a different divisor. Named curve bytes are unchanged. No sieve was run. No auxiliary-input attack was run.

## FND-100383 — The 2^250.70 single-group Cheon floor omits a known n-1 divisor

- Severity: **informational** · Reviews: 3
- Full record: [FND-100383](https://shrincs.review/findings/FND-100383/)

Question asked whether d1=790328|(n-1) and d2=450|(n+1) merge below C(d1). Write-up rejects the product and calls 2^250.70 the best single-group cost. Independent: same formula at 790328*q1*q2 is 2^195.259830. No Cheon run. No ECM.

### What is happening

This is not about the hash-based signature scheme. The write-up's own cost formula at the 19-bit divisor is 2 to the 250.70, matching its table. The same formula at the published 131-bit product of that 19-bit divisor with two further factors of n minus one is 2 to the 195.26. That product divides n minus one. Calling 2 to the 250.70 the best single-group cost is therefore a floor that ignores a known divisor. The product-merge obstruction for the two small sides is a separate identity and remains intact.

### Why it matters

A reader who treats 2 to the 250.70 as the best single-group Cheon cost on this order is reading the 19-bit row, not the published 131-bit row. Named curve bytes are unchanged.

## FND-102460 — Exact Dickman density ratio at u=2.61 and u=5.22 is 553.30 (9.11 bits), not 560.48

- Severity: **informational** · Reviews: 2
- Full record: [FND-102460](https://shrincs.review/findings/FND-102460/)

GRV-068229 evaluates Dickman rho at u=522/200=2.61 and u=522/100=5.22 as 0.106242531 and 0.000189220, reporting ratio 560.4765 (9.1305 bits). Exact 50-digit series and RK4 ODE prove rho(2.61)=0.1062498691 and rho(5.22)=0.0001916843, giving exact ratio 553.2960 (9.1119 bits), off by 1.30%.

### What is happening

This discrepancy is a numerical integration error in the note, not a defect in SHRINCS or P-521. High-precision evaluation of Dickman's delay differential equation `u * rho'(u) = -rho(u - 1)` shows that the note's `rho(5.22)` is understated by `1.286%` (`0.000189220` versus the true value `0.0001916843`), and `rho(2.61)` is understated by `0.0069%` (`0.106242531` versus `0.1062498691`). That `1.286%` denominator error inflates the reported density ratio from the exact value **`553.2960`** (`~553.3`, or `9.1119` bits) to `560.4765` (`+7.1805`, or `+1.298%` too high).

### Why it matters

Pinned P-521 parameters (`src/crypto/p521.cpp` lines 94-112) and Schnorr verification (`doc/p2mr-pqc.md` lines 167-178) are unaffected, and the qualitative ~550x order of magnitude stands. However, the note advertises its numbers as reusable Dickman reference values to 9 decimal places while containing a `1.3%` numerical error in `rho(5.22)` and the headline ratio.

## FND-101121 — Uncentered E[d^2] confused with Var(d): centering doubles W_opt and improves ||v||/GH

- Severity: **informational** · Reviews: 3
- Full record: [FND-101121](https://shrincs.review/findings/FND-101121/)

GRV-066784 uses Var(d) instead of E[d^2] for uncentered d in {0..n-1}, claiming W'=K/n gives 4x E[x^2], unchanged W_opt, and worse ||v||/GH. In fact E[d^2]~n^2/3 = 4*E[d'^2], so E[(W' d')^2]~E[(W d)^2]~K^2/12, W_opt doubles, and ||v||/GH improves by 2^(-1/(m+2)).

### What is happening

This discrepancy is in the analysis, not in SHRINCS or P-521. The Euclidean norm uses the uncentered second moment `E[d^2] = (n-1)(2n-1)/6 ~ n^2/3`, not `Var(d) ~ n^2/12`. Therefore uncentered `E[(W d)^2] ~ K^2/12` equals centered `E[(W' d')^2]` (ratio `~1`, not `4x`), fixed-`W` centering cuts key energy `4x`, `W_opt` doubles (`~2x`), and `GH` grows by `2^(1/(m+2))`, which reduces (improves) `||v||/GH` by `2^(-1/(m+2))`.

### Why it matters

Pinned P-521 parameters (`src/crypto/p521.cpp` lines 94-112) and Schnorr verification (`doc/p2mr-pqc.md` lines 167-178) are unaffected. However, readers relying on the record would wrongly reject key centering at `W' = K/n` or under-weight the key column by 2x.
