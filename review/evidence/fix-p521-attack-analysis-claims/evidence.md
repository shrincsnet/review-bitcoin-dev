# Recorded evidence — Correct P-521 attack-analysis statements in the PQC design doc

Question: Should the P-521 security analysis be corrected where its HNP crossover, Cheon bound, p-adic lift, CM-core, mask and twist-security claims are mathematically wrong?

## FND-089141 — HNP Gaussian-heuristic crossover uses wrong target norm; true crossing is m = 61

- Severity: **informational** · Reviews: 3
- Full record: [FND-089141](https://shrincs.review/findings/FND-089141/)

GRV-057426 answers TASK-081952 by substituting sqrt(m/3)*2^511 for the task's explicit expected target norm sqrt((m+4)/3)*2^511, reporting crossover m = 60 (ratio 1.030). Under the task's exact formula, GH/||v|| = 0.997700 < 1 at m = 60 and 1.098504 > 1 at m = 61, so the true crossover is m = 61.

### What is happening

The assigned question explicitly specified `||v|| = sqrt((m + 4) / 3) * 2^511` (accounting for `m` centered nonce coordinates of variance `B^2 / 3`, one uniform scaled secret coordinate of variance `B^2 / 3`, and one fixed embedding coordinate of squared norm `B^2`). Substituting `sqrt(m / 3) * 2^511` shifts the crossing down by one signature: under the exact formula, `GH / ||v|| = 0.997700 < 1` at `m = 60` and crosses above `1` only at `m = 61` (`1.098504`).

### Why it matters

Only for record and follow-up accuracy. The headline crossover is off by one signature, and the BKZ follow-up assumes a positive `1.03` gap at `m = 60` where the specified formula is still below `1`. Pinned node code is unaffected.

## FND-089414 — Known P-521 group-order neighbor divisors put Cheon cost below 250 bits

- Severity: **informational** · Reviews: 3
- Full record: [FND-089414](https://shrincs.review/findings/FND-089414/)

GRV-059428 reports Cheon bounds of 2^250.70 (n-1) and 2^256.09 (n+1) and marks the >250-bit question blocked-tool on ECM/GNFS. Known divisors d1=2^130.48|(n-1) and d2=2^33.22|(n+1) already yield 2^195.26 and 2^243.89 (both < 2^250), and n-1 is completely factored.

### What is happening

Already-certified divisors settle the 250-bit threshold without new factoring tools. The order minus one is completely factored into primes, yielding an exact 130.48-bit divisor whose complexity is 2^195.26 operations—the exact minimum over all 256 divisors. For the order plus one, including the known prime factor 22,193,543 yields a 33.22-bit divisor with complexity 2^243.89 operations. Both branches fall below 2^250.

### Why it matters

For the mathematical record, yes: the threshold question has a definite negative answer, and the minus-one bound is 55.44 bits lower than reported. For deployed Schnorr signatures, no: verification never exposes auxiliary secret-power group elements, so plain discrete-log security stands.

## FND-089781 — The n-multiple of a P-521 lift lies in the reduction kernel

- Severity: **informational** · Reviews: 2
- Full record: [FND-089781](https://shrincs.review/findings/FND-089781/)

A null-result says n times a p-adic lift of a P-521 point reduces to [1-t]P, not the identity, so it never enters the kernel. Independent integers give n as the group order, so n times every lift reduces to the identity. The residual Smart obstruction is that n is a unit modulo p.

### What is happening

This finding is not about consensus verification. The published curve has prime order n and cofactor one, so n times any rational point is the identity. Reduction is a homomorphism, so n times any p-adic lift reduces to the identity and lies in the kernel. The record assigns p times the lift to the kernel, which holds only when t is one. Over a five-element field with trace minus one, n times the canonical lift has denominators divisible by five.

### Why it matters

A reader who treats that kernel claim as the obstruction to Smart's construction is reading a false lemma. The obstruction is that n is coprime to p, so no nonzero map takes the n-torsion into the additive residue field. Node verification is unaffected.

## FND-089806 — P-521 [n] lifts lie in the reduction kernel E_1(Q_p), refuting GRV-059295's proof

- Severity: **informational** · Reviews: 4
- Full record: [FND-089806](https://shrincs.review/findings/FND-089806/)

GRV-059295 claims [p]P~ lies in E_1(Q_p) while [n]P~ = [p]P~ + [1-t]P~ misses E_1(Q_p), making the formal logarithm undefined. This is backwards: reduction is a homomorphism so red([n]P~) = [n]P = O -> [n]P~ lies in E_1(Q_p), whereas red([p]P~) = [t-1]P != O misses E_1(Q_p).

### What is happening

The proof has the reduction kernel backwards. Because modulo-p reduction is a group homomorphism and n is the order of the reduced curve, [n]P~ reduces to [n]P = O for every lift of every point on the curve. Thus [n]P~ always lies in the reduction kernel and its formal logarithm is always defined. Conversely, [p]P~ reduces to [t - 1]P, which is nonzero whenever P is nonzero and t is not 1, so [p]P~ misses the kernel; the two non-kernel terms cancel under reduction. Smart's construction actually fails when n differs from p because n is coprime to p, so changing the lift shifts the formal logarithm by an arbitrary multiple of n and destroys well-definedness modulo p^2.

### Why it matters

For the mathematical proof in the record, yes: its central obstruction ("lift misses the formal group, logarithm undefined") is false. For P-521's discrete-log security and pinned node code, no defect follows.

## FND-089488 — Fundamental-discriminant squarefreeness uniquely recovers CM core m from C = m f^2

- Severity: **informational** · Reviews: 3
- Full record: [FND-089488](https://shrincs.review/findings/FND-089488/)

The prior record uses (m, f) = (2, 2L) vs (8, L) to claim trial division cannot recover m = |D_0|/5 from C = m f^2. That pair violates the fundamental-discriminant hypothesis (D_0 = -10 is not fundamental; C = 8L^2 is even while C_521 is odd); valuation parity recovers m uniquely.

### What is happening

This is a P-521 CM-discriminant number-theory discrepancy, not SHRINCS itself. The question posits `D_0` is a fundamental discriminant. For `CURVE_N` in `src/crypto/p521.cpp` (lines 109-112), `t = p + 1 - n` is odd, `D = 4p - t^2 == 3 (mod 4)`, and `C_521 = D/5` is odd. Therefore any decomposition `C_521 = m f^2` has odd `m` and odd fundamental discriminant `D_0 = -5m == 1 (mod 4)`, which is squarefree. Because `v_q(C) = v_q(m) + 2 v_q(f)` preserves parity, multiplying primes `<= 10^10` with odd exponent in `C` uniquely recovers `m` and `f = isqrt(C / m)`. The `(2, 2L)` vs `(8, L)` pair fails the hypothesis: `D_0 = -10` is not fundamental, `m = 8` is not squarefree, and `8 L^2` is even.

### Why it matters

The invalid counterexample falsely claims unique recovery breaks under shared small primes and spawns unnecessary follow-ups.

## FND-089768 — The m-1 bit mask guarantees c < p, not non-zero c or retry-free generation

- Severity: **informational** · Reviews: 3
- Full record: [FND-089768](https://shrincs.review/findings/FND-089768/)

GRV-059394 claims masking c to m-1 bits guarantees 'c is a non-zero field element' by construction with 'no rejection step, no retry loop.' Actually 0 and the P-521 singular value c = 2^519 - 7 (4c + 27 = p == 0 mod p) both lie in [0, 2^520 - 1], and Euler/primality retries remain.

### What is happening

Masking to m - 1 bits yields an integer in [0, 2^(m-1) - 1], which guarantees only the upper bound c < p, not non-zero c or retry-free curve generation. First, c = 0 lies inside the masked range. Second, the singular-curve value satisfying 4c + 27 = 0 (mod p) also lies strictly inside the 520-bit masked range for P-521: c = 2^519 - 7 < 2^520 satisfies 4c + 27 = 2^521 - 1 = p, yielding b^2 = 4 and a zero discriminant. Accordingly, the normative prime-curve generation procedure explicitly retries whenever c = 0 or 4c + 27 = 0 (mod p), and quadratic-residuosity and prime-order retries also remain.

### Why it matters

For the record's explanation of the standard, yes: the m - 1 mask avoids only c >= p modular reduction and does not eliminate zero, singular-curve, or retry checks. For pinned node code and curve security, no defect follows.

## FND-089498 — Literature map overstates P-521 twist security as ~259 bits instead of 230.1 bits

- Severity: **informational** · Reviews: 3
- Full record: [FND-089498](https://shrincs.review/findings/FND-089498/)

Entry [P-193] of the Domain IX literature map (line 170) lists NIST P-521 as having '~259-bit twist security'. Exact factorization of n_twist = 2(p+1) - n gives 5 * 7 * 69697531 * 635884237 * Q_461, so true twist Pollard-rho security is 230.11 bits (sqrt(Q_461) = 2^230.29), 28.9 bits lower.

### What is happening

This finding is about the NIST P-521 twist security figure in the Domain IX Bitcoin post-quantum literature map, not the SHRINCS signature scheme. The `~259-bit` figure overstates P-521's true twist Pollard-rho security by nearly 29 bits. Exact factorization of the quadratic twist order `n_twist = 2*(p + 1) - n` yields `5 * 7 * 69697531 * 635884237 * Q_461`, where the largest prime factor `Q_461` has only 460.57 bits (`461` bits), giving `230.11`-bit Pollard-rho security (`230.29` bits as `sqrt(Q_461)`). Stopping after removing `5 * 7` leaves a 516-bit composite whose square root is `~258-259` bits, missing the two 27-bit and 30-bit prime factors.

### Why it matters

The error inflates P-521's apparent twist-security margin over Curve448/Decaf448 (whose twist order `4 * L_twist` has a 446-bit prime factor and `222.83`-bit Pollard-rho security) from `7.29` bits to roughly `36` bits, and obscures P-521's `60.43`-bit smooth twist subgroup (`59.43` bits under x-only sign symmetry) relevant whenever on-curve checks are omitted.
