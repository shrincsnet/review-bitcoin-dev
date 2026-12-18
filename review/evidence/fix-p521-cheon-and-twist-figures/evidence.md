# Recorded evidence — Correct P-521 Cheon, twist-leakage and collision-margin figures in docs and comments

Question: Should the P-521 security figures in doc/p2mr-pqc.md and the p521 code comments be updated to use the full factorization of n-1 and the twist order?

## FND-089838 — P-521 C_471 cofactor is already split; GNFS claim and 2^235.48 Cheon ceiling are stale

- Severity: **informational** · Reviews: 3
- Full record: [FND-089838](https://shrincs.review/findings/FND-089838/)

GRV-059412 treats C_471 = (n-1)/1,152,381,574,361,864 as an unresolved 142-digit composite needing GNFS and sets the resolved-divisor Cheon ceiling at 2^235.48. Actually C_471 = 1,647,781,915,921,980,690,468,599 * P_391 is completely factored, giving 2^195.26 ops (40.22 bits lower).

### What is happening

The 471-bit cofactor is already completely factored in earlier merged records as the product of an 81-bit prime (1,647,781,915,921,980,690,468,599) and a 391-bit prime. The largest prime factor of the order minus one is therefore already known (390.52 bits) without general number field sieve factoring, and incorporating the 81-bit prime yields a 130.48-bit divisor whose exact complexity is 2^195.26 operations—40.22 bits lower than the reported 2^235.48 ceiling. Furthermore, at d = n^(1/3) the formula sqrt(n/d) + sqrt(d) evaluates to 2^173.67 (not 2*n^(1/3) = 2^174.67), and its continuous minimum is 2*n^(1/4) = 2^131.25 at d = sqrt(n).

### Why it matters

For the mathematical record, yes: the unresolved-factoring conclusion, the largest-prime-factor interval, the 2^235.48 ceiling, and the continuous minimum formula are all stale or misstated. For deployed Schnorr verification, no defect follows because no auxiliary secret-power oracle exists.

## FND-090086 — P-521 Cheon resolved value omits 80.5-bit prime factor of n-1, overstating security by 40.2 bits

- Severity: **informational** · Reviews: 3
- Full record: [FND-090086](https://shrincs.review/findings/FND-090086/)

A curve matrix lists P-521's resolved Cheon security as 235.48 bits using a 50.03-bit divisor of n-1. Adding the verified 80.45-bit prime factor 1647781915921980690468599 gives a 130.48-bit divisor and 195.26-bit Cheon cost (40.22 bits lower); line 90 also misstates sqrt(pi*n/4).

### What is happening

This finding is about two numerical errors in that curve comparison matrix, not about SHRINCS or a break in P-521 Schnorr signatures. The 235.48-bit Cheon figure uses only a truncated 50.03-bit divisor of n - 1 and omits the verified 80.45-bit prime factor 1647781915921980690468599 of n - 1. Because the remaining 391-bit cofactor of n - 1 is prime, multiplying in that 80.45-bit factor yields the exact optimal 130.48-bit divisor of n - 1, which lowers the Cheon complexity under the same formula from 235.48 bits to 195.26 bits — 40.22 bits lower. In addition, sqrt(pi*n/4) equals 260.33 bits, not 259.83 bits (which double-counts the negation factor of two).

### Why it matters

The comparison matrix overstates P-521's resolved Cheon margin by 40.22 bits (putting P-521 much closer to Decaf448's 175.34 bits than claimed). Plain P-521 Schnorr signatures do not publish the auxiliary powers needed for Cheon's attack, so deployed node verification is unaffected.

## FND-090089 — P-521 twist small-subgroup leakage reaches 60.43 bits, not capped at modulo 35

- Severity: **informational** · Reviews: 2
- Full record: [FND-090089](https://shrincs.review/findings/FND-090089/)

GRV-051482 claims an unvalidated P-521 twist point leaks a secret share only modulo 35 (5.13 bits). Exact factorization gives #E_twist = 5 * 7 * 69697531 * 635884237 * P_461: the omitted 27-bit and 30-bit primes raise smooth small-subgroup leakage to 60.43 bits (mod 1,551,184,646,225,159,645).

### What is happening

This finding is about a merged P-521 twist-leakage record, not the SHRINCS signature scheme. The 516-bit cofactor remaining after dividing `#E_twist = 2(p + 1) - n` by `35` is not prime; it contains two additional small prime factors, `69,697,531` (27 bits) and `635,884,237` (30 bits), leaving a 461-bit prime `P_461`. Because discrete logarithms in those two subgroups take only `~8,349` (`2^13.03`) and `~25,217` (`2^14.62`) steps via BSGS/Pollard-rho, unvalidated twist scalar multiplication leaks residues modulo `5 * 7 * 69,697,531 * 635,884,237 = 1,551,184,646,225,159,645` (**`60.43` bits**), understating conditional small-subgroup leakage by `55.30` bits.

### Why it matters

The modulo-35 cap understates conditional twist small-subgroup leakage by more than 55 bits for any unvalidated protocol consuming twist points. The pinned node has no FROST/DKG path and `p521::LiftX` rejects twist x-coordinates, so severity is informational.

## FND-090066 — SHA-512 256-bit collision ceiling sits 4.0-4.5 bits below P-521's stated 260.5-bit Pollard-rho margin

- Severity: **informational** · Reviews: 3
- Full record: [FND-090066](https://shrincs.review/findings/FND-090066/)

A null-result record rejects SHA-256's 256-bit DRBG state as 4.5 bits below P-521's 260.5-bit Pollard-rho margin (260.0 with negation), then claims SHA-512's 2^256 collision bound matches that margin. That bound has the exact same 4.5-bit (4.0-bit) shortfall; matching it needs >= 521-bit hashes.

### What is happening

This finding is about an internal arithmetic contradiction in that RFC 6979 analysis record, not about SHRINCS or a defect in the deployed P-521 verifier. While HMAC-SHA512's 512-bit state exceeds P-521's discrete-log margin, its 256-bit generic collision ceiling suffers the exact same 4.5-bit shortfall below 260.5 bits (4.0 bits below 260.0 bits with negation, and 4.0 bits comparing expected step constants 260.33 vs 256.33) that the record used to reject SHA-256's 256-bit state. SHA-512 matches P-521's conventional 256-bit security target, not its raw 260.5-bit Pollard-rho margin.

### Why it matters

Readers relying on the record would wrongly treat SHA-512 as eliminating the gap to P-521's raw discrete-log margin; closing that gap requires at least a 521-bit hash output (520 bits with negation). The RFC 6979 block trace and deployed P-521 code are unaffected.
