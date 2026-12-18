# Recorded evidence — Correct P-521 twist factorization and security figures in the P2MR PQC notes

Question: Should the P-521 twist order, twist Pollard-rho figure, x-only leakage numbers, KeyAgg collision bound and P-224 trial-count formula in the docs be replaced with the independently recomputed values?

## FND-088377 — The 490-bit twist cofactor splits as 635884237 times a 461-bit prime

- Severity: **informational** · Reviews: 3
- Full record: [FND-088377](https://shrincs.review/findings/FND-088377/)

A null-result record leaves a 490-bit twist cofactor and says ECM or NFS is required. That cofactor divides exactly by 635884237, leaving a 461-bit probable prime. Trial division to 2^30 finishes the factorization.

### What is happening

This finding is not about consensus verification. The 490-bit cofactor divides exactly by the 29-bit prime 635884237, leaving a 461-bit cofactor that passes Miller-Rabin. Trial division to 100000 and p-1 with bound 5000 miss that 29-bit prime because it is larger than both bounds. Pollard rho already found the 27-bit factor; the same method finds the 29-bit one. No elliptic-curve method or number-field sieve is required.

### Why it matters

A later reader who takes the record as saying the largest twist prime is unknown, or that heavy factoring tools are required, is misled. Neighbouring write-ups already record the complete factorization and a 230-bit Pollard-rho cost. The deployed verifier rejects twist points.

## FND-088939 — Actual P-521 twist largest prime factor is 461 bits (230.3-bit rho), not 514 bits

- Severity: **informational** · Reviews: 2
- Full record: [FND-088939](https://shrincs.review/findings/FND-088939/)

GRV-059128 claims actual P-521's quadratic twist has a ~514-bit prime factor (~257-bit Pollard-rho security). Exact division of n_twist = 2^522 - CURVE_N gives 5 * 7 * 69697531 * 635884237 * P_461 where P_461 has 461 bits (log2 = 460.57), so twist Pollard-rho is 230.29 bits (26.7 bits lower).

### What is happening

No `~514`-bit prime factor exists in P-521's quadratic twist order `2^522 - n`. Exact division shows `2^522 - n = 5 * 7 * 69,697,531 * 635,884,237 * P_461`, where the four small primes remove `60.43` bits and the remaining probable prime factor `P_461` is `461` bits (`log2 = 460.57`). Actual P-521 twist Pollard-rho security is therefore `230.29` bits, overstating the prime factor by `~53` bits and the rho security by `~27` bits.

### Why it matters

Only for record and follow-up accuracy. The Dickman grinding floor (`~34.1` bits) and the qualitative conclusion that P-521 shows no twist-weakening (`230.3 >> 34.1` bits) remain true, and pinned node code is unaffected.

## FND-088842 — P-521 x-only twist leakage overstated and CRT modulus mistyped

- Severity: **informational** · Reviews: 3
- Full record: [FND-088842](https://shrincs.review/findings/FND-088842/)

GRV-058392 prints a mistyped CRT modulus (1,551,184,565,532,487,345, not divisible by 7) for 5*7*69697531*635884237 = 1,551,184,646,225,159,645 and overstates x-only twist leakage as 60.43 bits instead of 59.43 bits (single order-M query) or 56.77 bits (four separate prime queries).

### What is happening

The printed product is mistyped and not even divisible by `7`; the exact product is `1,551,184,646,225,159,645`. More importantly, an x-only oracle maps a scalar and its negation to the same `x`-coordinate, so it cannot recover the sign modulo an odd subgroup order. One composite-order x-only query leaks `59.43` bits (one bit less), and four separate prime-order queries lose four independent signs, leaking `56.77` bits of Shannon information and leaving `16` candidate residues for most scalars. Finally, `LiftX` accepts coordinates on the main curve `E(+B)`, which rejects non-residue coordinates of `-y^2 = x^3 - 3x + B` but can share raw `x`-values (such as `x = 4`) with the isomorphic twist model `E(-B)`.

### Why it matters

Only for record accuracy. Pinned node code validates `y^2 = x^3 - 3x + B` in `LiftX` and exposes only public-scalar Schnorr verification, so deployed node behavior is unaffected.

## FND-088479 — Second-key coefficient 1 lowers adversary-adversary KeyAgg collisions to 2^256, not 2^260.5

- Severity: **informational** · Reviews: 3
- Full record: [FND-088479](https://shrincs.review/findings/FND-088479/)

GRV-058856 claims adversary-adversary KeyAgg collisions stay at ~2^260.5 under 512-bit SHA-512 coefficients and a2=1. Setting L_t = [G, tG] gives Q_t = (a_t + t)G with a_t in [0, 2^512) and no wrap mod n, yielding birthday collisions at M ~ 2^256 (E=0.5 at 2^256, E=2.0 at 2^257).

### What is happening

Setting `P_1 = G` and `P_2 = [t]G` for small `t` fixes `Q_t = (a_t + t)*G` with `a_t` uniform in `[0, 2^512)` and no wrap modulo `n > 2^512 + 2^257`. Aggregate keys therefore collide inside a `~2^512` scalar interval rather than the full 521-bit group: expected collisions reach `0.5` at `M = 2^256` and `2.0` at `M = 2^257`, placing adversary-adversary collision cost at `~2^256`, 4.5 bits below `2^260.5`.

### Why it matters

It corrects the record's central adversary-adversary birthday collision bound from `~2^260.5` down to `~2^256`. It does not affect pinned node consensus rules: `doc/p2mr-pqc.md` and `src/crypto/p521.cpp` implement single-signature verification only with no KeyAgg path.

## FND-089035 — P-224 curve isomorphism breaks the uniform two-root trial-count formula across NIST prime curves

- Severity: **informational** · Reviews: 3
- Full record: [FND-089035](https://shrincs.review/findings/FND-089035/)

An earlier null-result record claims E_2[k_L] = L*ln(2) for all five NIST prime curves and lists 155.3 for P-224. Because p_224 = 2^224 - 2^96 + 1 = 1 (mod 4), (x, y) -> (-x, i*y) makes E(+b) and E(-b) isomorphic with equal order, so E_2[k_224] = E_1[k_224] = 310.53.

### What is happening

This finding is about a mathematical error in that NIST prime-curve trial-count record, not about SHRINCS or the deployed P-521 verifier. The uniform two-root formula fails for P-224 because its field prime p = 2^224 - 2^96 + 1 satisfies p = 1 (mod 4), so -1 has a square root i in the prime field. The map (x, y) -> (-x, i*y) is an isomorphism between y^2 = x^3 - 3x + b and y^2 = x^3 - 3x - b, forcing identical group orders. Testing -b gives no second trial, so E_2[k_224] equals 310.53, not 155.26.

### Why it matters

The P-224 two-root benchmark is understated by a factor of two. P-521's row, tail probabilities, NIST parameters, and deployed P-521 code are unaffected.
