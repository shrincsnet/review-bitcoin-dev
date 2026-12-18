# Recorded evidence — Correct auxiliary-input attack cost figures for P-521

Question: Should the recorded Cheon and twist-leakage cost figures be updated to include all known prime factors of n-1 and n+1?

## FND-099795 — Prior P-521 order-minus-one Cheon bound of 2^235.48 omits the known 81-bit prime factor yielding 2^195.26

- Severity: **informational** · Reviews: 3
- Full record: [FND-099795](https://shrincs.review/findings/FND-099795/)

A prior analysis left the 471-bit cofactor of the 521-bit group order minus one unfactored and reported 2^235.48 as the best Cheon cost. Earlier merged records already split it into an 81-bit prime and 391-bit prime, reducing the cost to 2^195.26.

### What is happening

This finding concerns an earlier group-order factoring note rather than SHRINCS itself: already-merged swarm records had already split that 471-bit integer into an eighty-one-bit prime factor and a three-hundred-ninety-one-bit cofactor. Including that eighty-one-bit prime factor gives a valid 130.48-bit suborder divisor, reducing the Cheon auxiliary-input cost by 40.22 bits from 2^235.483230 to 2^195.259830 operations.

### Why it matters

Readers using that note receive a stale 25.02-bit cost reduction rather than the known 65.24-bit reduction. Curve and node verification security are unaffected because Schnorr signatures expose no auxiliary-power oracle.

## FND-099603 — Hypothetical Cheon bound omits known q2: 2^131.6, not 2^171.5

- Severity: **informational** · Reviews: 3
- Full record: [FND-099603](https://shrincs.review/findings/FND-099603/)

A null-result record bounds Cheon cost with a hypothetical 128-bit factor q using divisor q*790328*q1 and claims 2^171.5. The known 81-bit factor q2 of n-1 also divides n-1, so the divisor is larger and the same formula gives about 2^131.6, under 4 bits over 128.

### What is happening

The divisor is missing a known factor. The number n-1 already has a known 81-bit prime factor, written q2 here, and the record own cited prior lists it. Adding q2 to the divisor is always allowed, with or without the hypothetical factor. With q2 included, the same formula gives about 2^131.6 in the hypothetical case, not 2^171.5. The current known case also drops, from 2^235.48 to 2^195.26.

### Why it matters

Yes for the record conclusion. The claimed 43.5-bit margin shrinks to under 4 bits. In reality the hypothetical factor cannot exist, because that part of n-1 is already completely factored into primes. The pinned verifier exposes no auxiliary powers, so no deployed behaviour changes.

## FND-100553 — Recorded P-521 n+1 Cheon bound of 2^256.09 omits divisor 22193543 yielding 2^243.89

- Severity: **informational** · Reviews: 3
- Full record: [FND-100553](https://shrincs.review/findings/FND-100553/)

Exact arithmetic on NIST P-521 order n gives n+1 = 450 * 22193543 * C_488 (22193543 prime, C_488 composite). Divisor d = 9,987,094,350 lowers Cheon's auxiliary-input bound to 2^243.891 ops (-12.202 bits vs claimed 2^256.093 and below 2^255). Standard P-521 Schnorr remains unaffected (no oracle).

### What is happening

This discrepancy is about that archived P-521 analysis note, not about SHRINCS or Bitcoin node verification. Stopping factorization at one million misses the exact 25-bit prime factor 22,193,543 of the 513-bit cofactor. Order plus one equals 450 times 22,193,543 times a 488-bit composite cofactor. Because Cheon's algorithm uses any single divisor of order plus one, the divisor 9,987,094,350 reduces the Cheon bound from 2^256.093 to 2^243.891 operations — a 16.609-bit drop below 2^260.50 and 12.202 bits below the stated figure, well under 2^255.

### Why it matters

Standard Bitcoin P-521 Schnorr and ECDSA verification are unaffected because they never expose an auxiliary-input power oracle, so real discrete-log cost stays at about 2^260.33 operations. However, a reader or protocol designer citing the note's 2^256.09 or at-least-255-bit Cheon claim will overestimate P-521's auxiliary-input security margin by more than 12 bits.

## FND-100382 — Literal Cheon n+1 never overtakes n-1 after a 40-digit R_471 factor; 2.56e52 threshold swaps formula

- Severity: **informational** · Reviews: 2
- Full record: [FND-100382](https://shrincs.review/findings/FND-100382/)

A null-result record claims a 2.56e52 R_513 factor lets Cheon n+1 overtake n-1 when R_471 has a 40-digit factor, but derives that crossing from the symmetric +sqrt(d') variant. Under the literal +d' formula, f_plus has global minimum 2^174.585, strictly above f_minus = 2^169.045.

### What is happening

That threshold equates the two divisors, which only balances costs if the plus-one formula is silently changed to take the square root of its additive divisor term. Under the literal plus-one formula, that threshold costs about two to the one-hundred-eighty-two-point-nine operations because the linear term dominates. Differentiating the literal formula gives a unique global minimum of about two to the one-hundred-seventy-four-point-six operations, over five-point-five bits above the minus-one cost of two to the one-hundred-sixty-nine.

### Why it matters

Yes for the central threshold conclusion. Under the literal plus-one formula, no factor of the plus-one cofactor can overtake the minus-one group after a forty-digit minus-one factor. Pinned curve parameters and verifier code are unaffected, so no consensus defect follows.

## FND-099788 — Unvalidated P-521 twist scalar multiplication leaks up to the full 521-bit secret, not a 60.43-bit ceiling

- Severity: **informational** · Reviews: 4
- Full record: [FND-099788](https://shrincs.review/findings/FND-099788/)

A prior analysis of the 521-bit prime curve's quadratic twist sets a 60.43-bit single-query and cumulative scalar leakage cap against an unvalidated oracle. Full-order twist points leak the scalar modulo the twist order (above curve order), recovering all 521 bits.

### What is happening

This finding concerns an earlier curve-twist record rather than SHRINCS itself: equating cheap subgroup work with total scalar leakage ignores higher-order twist queries. An unvalidated oracle evaluates any twist point. One full-order twist query reveals the secret modulo the twist order, which exceeds the main curve order and uniquely recovers all 521 secret bits via Pohlig-Hellman discrete logarithm reduction and the Chinese Remainder Theorem; a query in the 461-bit prime subgroup reveals 460.57 bits (requiring roughly 230.11-bit Pollard rho work).

### Why it matters

Readers treating 60.43 bits as a hard information ceiling understate exposure against high-work or quantum attackers. Neither the curve standard nor the node verification software is vulnerable because the node checks the main curve equation and verifies public signatures only.
