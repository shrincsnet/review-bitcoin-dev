# Recorded evidence — Correct analytic and probabilistic claims in P-521 notes

Question: Should the incorrect numeric and logical statements in the P-521 analysis notes be fixed?

## FND-101228 — Semicircle vs uniform P-521 prime-density shift is 6.76e-161, 361x smaller than recorded

- Severity: **informational** · Reviews: 3
- Full record: [FND-101228](https://shrincs.review/findings/FND-101228/)

For N = (p+1)(1 - eps*u) over P-521 (p = 2^521 - 1, L = ln(p+1) = 361.13), expanding 1/ln(N) gives relative u^2 coefficient 1/(2L) + 1/L^2. The semicircle-minus-uniform shift is -6.760e-161 (-2^-532.07), not -2.441e-158 (-2^-523.58), which omits a factor 1/L (361.13x).

### What is happening

This discrepancy is in a P-521 prime-density note rather than in the SHRINCS signature scheme. Setting L = ln(p+1) = 521*ln(2) = 361.129681, the relative density is L / (L + ln(1 - eps*u)) = 1 + (eps/L)*u + (1/(2L) + 1/L^2)*eps^2*u^2 + O(eps^3). Multiplying by the second-moment difference (1/4 - 1/3 = -1/12) gives relative shift -6.760151e-161 (-2^-532.07), not -2.441291e-158. The recorded figure equals -(1/12)*(1/2 + 1/L)*eps^2, dropping one factor of 1/L and overstating the shift by 361.13x (8.50 bits).

### Why it matters

The qualitative conclusion that trace weighting is negligible compared to small-prime divisibility still holds, and P-521 curve verification is unaffected. However, a reader reusing the recorded formula or magnitude drops a factor of 1/ln(p+1) and overstates the second-order prime-density shift by 361.13x.

## FND-101238 — Explicit GRH class-number lower bound omits 14 ln(ln|D|)/ln|D| from LLS Theorem 1.5

- Severity: **informational** · Reviews: 3
- Full record: [FND-101238](https://shrincs.review/findings/FND-101238/)

GRV-066553 gives LLS (2015, Thm 1.5) P-521 bounds as L in [0.078619, 20.908257], log2(h) in [256.1681, 264.2230] (8.0550b), claiming it tightens Littlewood's 8.0655b. Thm 1.5 includes +14*ln(ln|D|)/ln|D|, giving L_lower=0.075737 and log2(h) in [256.1142, 264.2230] (8.1089b, wider).

### What is happening

This discrepancy is in the note's formula, not in SHRINCS or P-521. Theorem 1.5's reciprocal bound includes `+14*ln(ln|D|)/ln|D| = 0.227593` (verified by the paper's `h(-10^11) >= 9053` benchmark). Omitting it inflates `L_lower` from `0.075737` (`log2(h) >= 256.1142`) to `0.078619` (`256.1681`) and reverses the comparison: the true LLS window is `8.1089` bits, `0.0434` bits wider than Littlewood's leading term, not tighter.

### Why it matters

Pinned P-521 parameters (`src/crypto/p521.cpp` lines 94-112) and Schnorr verification (`doc/p2mr-pqc.md` lines 167-178) are unaffected. However, readers citing the note overstate the proved explicit GRH lower bound on `L(1, chi_D)` and `h(D)` by `3.805%` (`+0.0539` bits) and wrongly assume LLS narrows Littlewood's window at 523 bits.

## FND-101606 — The 1.85% cofactor band rate counts only least prime factors, missing roughly 89% of factor hits

- Severity: **informational** · Reviews: 2
- Full record: [FND-101606](https://shrincs.review/findings/FND-101606/)

A record estimating how often a 502-bit cofactor with all factors above two hundred thousand has a prime factor between two to the 150 and two to the 180 computes 1.85%. That formula captures only cases whose smallest prime factor falls in the band; any-occurrence density is ~16.64%.

### What is happening

This finding concerns a probability record in this repository rather than SHRINCS itself: the note applies the Buchstab function by equating having a prime factor inside that interval with having a factor at most two to the 180 and no factor at most two to the 150. That difference only counts integers whose least prime factor lies inside the band, omitting every cofactor that has both a mid-size prime factor above two hundred thousand and a prime inside the interval. Including all occurrences yields roughly 16.64 percent, consistent with the ten to fifteen percent expectation.

### Why it matters

Using 1.85 percent instead of 16.64 percent understates natural band-factor frequency ninefold and can trigger false backdoor alarms during cofactor audits. Published curve parameters and signature verification are unaffected.

## FND-101577 — The shifted-trace coprimality claim is false

- Severity: **informational** · Reviews: 3
- Full record: [FND-101577](https://shrincs.review/findings/FND-101577/)

The record says the shifted trace and group order minus one are always coprime. Their sum is actually the field size plus two, which is divisible by three, and two published first-hit orders give gcd 3. The parity argument is also reversed.

### What is happening

This is a mathematical error in a research record, not a defect in SHRINCS or the node implementation. The sum of those two values is the field size plus two, not the field size plus one, and the group order minus one is even for an odd prime order. The field size plus two is divisible by three, and two published first-hit orders give a greatest common divisor of three.

### Why it matters

A reader could wrongly rule out an additional shared-factor channel when assessing shifted-trace smoothness. The claimed severity is informational: the record's algebra is wrong, but the pinned curve parameters and verification rules are unchanged.

## FND-101531 — Negative Hasse traces flip all 260 upper bits 262..521 of 2^521 via borrow cascade

- Severity: **informational** · Reviews: 3
- Full record: [FND-101531](https://shrincs.review/findings/FND-101531/)

A merged twist-order note claims |t| <= floor(2*sqrt(2^521-1)) perturbs only bits 0..261 of p+1 = 2^521 and leaves all bits above 261 untouched. Because p+1 = 2^521 has 521 trailing zeros, every negative trace t in [-B, -1] ripples a borrow through bit 521, flipping all 260 upper bits 262..521.

### What is happening

This discrepancy concerns that P-521 twist-order arithmetic note, not SHRINCS or Bitcoin consensus. While adding a non-negative trace t >= 0 to 2^521 leaves bits 262..521 unchanged, subtracting any positive integer u = -t <= B from 2^521 triggers a borrow cascade across all 521 trailing zeros of 2^521. Because 2^521 - u = (2^521 - 2^262) + (2^262 - u), bit 521 flips from 1 to 0 and every bit in positions 262..520 flips from 0 to 1: all 260 bits strictly above position 261 change for every negative trace t in [-B, -1], which is also why the bit length drops from 522 to 521.

### Why it matters

P-521 constants in src/crypto/p521.cpp lines 94-112 and Schnorr verification in doc/p2mr-pqc.md lines 167-178 are unaffected, and the 1-bit length shift and 2^-259.5 relative bound stand. However, a reader or implementer assuming bits 262..521 of 2^521 + t are invariant across sign(t) would misrepresent every negative-trace twist order and P-521's own curve order 2^521 - t.
