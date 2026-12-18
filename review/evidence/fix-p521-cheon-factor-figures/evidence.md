# Recorded evidence — Correct P-521 group-order factorizations and Cheon cost figures

Question: Should the P-521 analysis use the fully known factorizations of n-1 and n+1 and the bounds that follow from them?

## FND-098301 — Cheon bound on P-521 n - 1 is 2^195.26 from known cofactor factors, not 2^250.70

- Severity: **informational** · Reviews: 3
- Full record: [FND-098301](https://shrincs.review/findings/FND-098301/)

Exact arithmetic on P-521 order n gives n-1 = 790328 * 1458105463 * 1647781915921980690468599 * P391. Known divisor d = 790328*q1*q2 gives Cheon cost 2^195.259830 (-65.240b vs rho), not the claimed 2^250.703954 (-9.796b); the 0xc4 Schnorr no-oracle caveat stands.

### What is happening

This discrepancy does not affect hash-based signatures or node verification. The 2^250.704 figure holds only over the 32 divisors of 790,328. The 502-bit cofactor equals 1,458,105,463 times 1,647,781,915,921,980,690,468,599 times a 391-bit probable prime. Multiplying 790,328 by those two factors gives a 130.48-bit divisor with Cheon cost 2^195.260 operations (-65.240 bits).

### Why it matters

Deployed P-521 Schnorr and hybrid verification remain unaffected: no static-DH power oracle is exposed, 2^130.48 oracle queries would be required, and 2^195.26 remains far above 2^128. However, readers citing 2^250.704 as the full Cheon bound on order minus one overstate the auxiliary-input margin by 55.444 bits.

## FND-098304 — Cheon floors on P-521 omit known n-1 (q2) and n+1 (22193543) factors, overstating margins

- Severity: **informational** · Reviews: 3
- Full record: [FND-098304](https://shrincs.review/findings/FND-098304/)

In the P-521 Cheon analysis, while the signature-verification no-oracle caveat holds, omitted factors q2=1647781915921980690468599 (n-1) and 22193543 (n+1) cut Cheon bounds from 2^235.48 to 2^195.26 and 2^256.09 to 2^243.89 (2^174.59/2^134.75 over 288 divisors).

### What is happening

This discrepancy does not affect SHRINCS or node verification code. The 471-bit cofactor splits further into an 81-bit prime (1,647,781,915,921,980,690,468,599) and a 391-bit prime, reducing the order-minus-one Cheon minimum across all 256 divisors to 2^195.260 bits. Similarly, order plus one has a known 25-bit prime factor 22,193,543 yielding 2^243.891 bits, and its full known factorization yields 288-divisor minima of 2^174.589 bits (linear oracle query cost) and 2^134.752 bits (symmetric).

### Why it matters

No signature scheme or verification rule is weakened because verification provides no auxiliary-input oracle and all conditional bounds remain above 128 bits. However, the record overstates the order-minus-one margin by 40.22 bits and the order-plus-one margin by 12.20 to 121.34 bits.

## FND-099090 — The n+1 write-up leaves a 414-bit leftover after the leftover is already split

- Severity: **informational** · Reviews: 3
- Full record: [FND-099090](https://shrincs.review/findings/FND-099090/)

Write-up of n+1 = 450 times a 513-bit leftover splits 25- and 75-bit primes, then treats the 414-bit remainder as composite so a 53.44-bit gain is a lower bound. Independent: remainder is q145*q270; 288-divisor min of sqrt(n/d)+d is 2^174.5887. No Cheon run. No ECM.

### What is happening

This is not about the hash-based signature scheme. Independent exact division of the published group order shows that four-hundred-fourteen-bit remainder is already the product of two published primes of one hundred forty-five and two hundred seventy bits. Over all two hundred eighty-eight positive divisors of one more than the order, the minimum of the square root of the order over the divisor plus the divisor itself is two to the one hundred seventy-four and six tenths, not two to the two hundred six.

### Why it matters

A reader who takes fifty-three bits as a lower bound because the leftover is unfactored will miss that the leftover is already split and that the global minimum over the two hundred eighty-eight divisors is already enumerated. Named curve bytes are unchanged.

## FND-095430 — C_513 = (n+1)/450 for P-521 is already completely factored, so no 30-digit ECM factor exists

- Severity: **informational** · Reviews: 3
- Full record: [FND-095430](https://shrincs.review/findings/FND-095430/)

GRV-063383 leaves TASK-077936 pending an ECM search for a 30-digit (~100-bit) prime factor of C_513=(n+1)/450. From pinned CURVE_N (p521.cpp:109-112), C_513 factors completely into four deterministically proved primes of 25, 75, 145, and 270 bits (8, 23, 44, 82 digits), so no 30-digit factor exists.

### What is happening

No ECM search is needed because `C_513` is already completely factored into four proved primes. Reading `CURVE_N` from `src/crypto/p521.cpp` lines 109–112 gives `n + 1 = 450 * C_513` exactly, and `C_513` equals the exact product of four primes with 8, 23, 44, and 82 decimal digits (25, 75, 145, and 270 bits). Every factor is deterministically proved prime, so no 30-digit (~100-bit) prime factor exists.

### Why it matters

This is an informational record correction. Leaving the question marked pending measured ECM data misstates settled arithmetic and prompts redundant follow-up work. It does not indicate any cryptographic weakness in P-521 or any defect in `bitcoin-dev`.

## FND-099032 — P-521 n-2 has 262 leading ones, not the 257 attributed to it

- Severity: **informational** · Reviews: 3
- Full record: [FND-099032](https://shrincs.review/findings/FND-099032/)

A null-result record correctly gives p-2 519 leading ones but says a count of 257 fits the group order n-2. Parsing the pinned CURVE_N gives 262 leading ones for both n and n-2, followed by 01001010. The 257 figure stops at a byte boundary and skips five ones.

### What is happening

That second count is wrong. The pinned group order starts with 262 ones, and subtracting 2 only changes the low end, so n-2 also starts with 262 ones. The figure 257 counts only the leading bit plus the full ff bytes and stops before the next byte, which itself starts with five ones.

### Why it matters

Only for the exact constant. The code builds the right field exponent, so nothing in the implementation changes. But anyone quoting the record for the order side would quote a false shape.
