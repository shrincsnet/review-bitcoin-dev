# Recorded evidence — Correct P-521 security-bound figures and estimator comment

Question: Should the P-521 security-bound figures in doc/p2mr-pqc.md and the estimator comment in p521.cpp be corrected to match the pinned parameters and the cited reductions?

## FND-089746 — Literature map understates P-521 ROM Forking Lemma security as 132.5 bits instead of 196.5 bits

- Severity: **informational** · Reviews: 3
- Full record: [FND-089746](https://shrincs.review/findings/FND-089746/)

Entry [P-194] of the Domain IX literature map (line 175) states P-521 retains '260.5 - 128 = 132.5 proven ROM bits at q_h = 2^128'. Under the Forking Lemma and Seurin's 2012 bound (eps_DL >= eps_S^2 / q_h), t_S / eps_S scales as sqrt(n / q_h), giving 196.5 bits at q_h = 2^128 (173.67 at q_h = t).

### What is happening

This finding is about the proven ROM security figure in the Domain IX literature map, not the SHRINCS signature scheme. Computing `260.5 - 128 = 132.5` subtracts `log2(q_h)` from `log2(sqrt(n))`, dividing time `t` by `q_h` instead of `sqrt(q_h)` (penalizing discrete-log advantage by `q_h^2` rather than `q_h`). Under the Forking Lemma and Seurin's 2012 bound (`eps_DL >= eps_S^2 / q_h`), combining with `eps_DL <= (2*t_S)^2 / n` gives `t_S / eps_S >= (1/2) * sqrt(n / q_h)`. For P-521 at `q_h = 2^128`, this yields `196.5` proven ROM bits (`195.5` with rewinding), and `n^(1/3) = 173.67` bits at `q_h = t_S`. On 256-bit `secp256k1`, line 175's formula collapses to `0` bits instead of `64` or `85.3`.

### Why it matters

The error understates P-521's proven ROM Forking Lemma security by `63-64` bits at `q_h = 2^128` (`41` bits at `q_h = t_S`). No verification code is affected, so severity is informational.

## FND-105375 — Replacing 1/n with 2^-512 in Bellare-Neven inflates error by 2^-512 - 1/n, not tightening to 2^-1024

- Severity: **informational** · Reviews: 3
- Full record: [FND-105375](https://shrincs.review/findings/FND-105375/)

GRV-069648 claims replacing 1/n with 2^-512 in Bellare-Neven changes the additive error from 2^-512/n to 2^-1024 and tightens the bound. Because P-521 order n > 2^512, it inflates (loosens) the error by 2^-512 - 1/n = ((n-2^512)/n)*2^-512 (~0.998047*2^-512 < 512*2^-521), with no 2^-1024 term.

### What is happening

Both claims are mathematically wrong. For a challenge space of size |H|, the Bellare-Neven additive error scales with 1/|H|; there is no 2^-512/n or 2^-1024 term. Because the P-521 group order n is a 521-bit prime strictly larger than 2^512, restricting challenges from modulo n to 512-bit hashes increases the additive error from 1/n to 2^-512 by roughly a factor of 512. The exact inflation is 2^-512 - 1/n = ((n - 2^512)/n) * 2^-512, which is positive and strictly less than 512 * 2^-521 = 2^-512.

### Why it matters

Deployed P-521 Schnorr verification remains unaffected because 2^-512 still leaves over 250 bits of margin past Pollard rho. However, a reader relying on the record gets the direction and magnitude of the proof-loss change completely backwards, believing a smaller challenge space tightens the bound to 2^-1024 instead of loosening it to 2^-512.

## FND-105110 — Key-reuse note misses O(1) same-nonce key recovery, reverses Q-scaling, and miscomputes Decaf448 rho

- Severity: **informational** · Reviews: 2
- Full record: [FND-105110](https://shrincs.review/findings/FND-105110/)

GRV-069717 claims a 2^256 joint P-521 ECDSA+Schnorr budget, '+log2 Q' / '+0.5 log2 Q' multi-target scaling, and 2^223.7 Decaf448 rho. Same-nonce reuse recovers d in <=4 ops across all 4 parity cases; multi-target cost decreases with Q; Decaf448 sqrt(pi*ell/4) is 2^222.826 (plain 2^223.326).

### What is happening

This is about a key-reuse null-result note in this review, not about the SHRINCS signature scheme. Three mathematical errors undermine its table and conclusions. First, the underlying question includes nonce reuse; when the same nonce k signs FIPS 186-5 ECDSA and even-Y P-521 Schnorr (src/crypto/p521.cpp, lines 459-494), eliminating k recovers the private key d directly in at most four sign trials, not 2^256 work. Second, multi-target cost decreases as Q increases, so the plus signs in 256 + log2(Q) and 260.3 + 0.5*log2(Q) are reversed. Third, Decaf448 has a 446-bit prime order whose Pollard-rho cost sqrt(pi*ell/4) is 2^222.826 (plain 2^223.326), not 2^223.7; the note mistakenly added 0.886 directly to the exponent.

### Why it matters

No node consensus bug is claimed. Within this review, reporting 2^256 under nonce reuse, reversed multi-target signs, and an inflated Decaf448 figure distorts the P-521 versus Decaf448 comparison.

## FND-105708 — Published P-521 trace is 2.99 bits below the Hasse radius

- Severity: **informational** · Reviews: 2
- Full record: [FND-105708](https://shrincs.review/findings/FND-105708/)

GRV-070514 gives a gap of about 2.49 bits between the published P-521 trace magnitude and the Hasse radius. The pinned order gives a gap of 2.9937177174 bits, consistent with the record's normalized trace of 0.1255455051602602.

### What is happening

The discrepancy is in the catalog entry about the trace. To express the gap in bits, divide the radius by the trace magnitude and take the base-two logarithm. The ratio is just under eight, so the gap is just under three bits. Direct calculation and exact comparisons put it between 2.9937 and 2.9938 bits.

### Why it matters

A reader could use the stated bit gap to infer a trace of about 0.178 times the Hasse radius, about 42 percent larger than the published trace. That would give a different input to any calculation that uses the normalized magnitude.

## FND-105802 — Minimum P-521 non-scalar endomorphism degree lies below 2^521

- Severity: **informational** · Reviews: 3
- Full record: [FND-105802](https://shrincs.review/findings/FND-105802/)

GRV-070652 line 50 gives 2^521 as a lower bound for non-scalar endomorphism degree. Its norm formula gives an integral endomorphism of degree (1 + |D|)/4, which is below p and 2^521. The discriminant still places the degree on the same scale as p.

### What is happening

The discrepancy is in the catalog entry about the curve. The norm formula in the entry gives a map whose degree is a little below two to the power 521. The text's approximate scale describes this value correctly. Its exact inequality does not hold.

### Why it matters

A reader using the exact statement could exclude a degree that the entry's own formula attains. The concrete degree is below the field size by about 1.58 percent, so it remains on the scale of the field size. The exact statement matters when a reader compares two degrees near the threshold.

## FND-087664 — The BKZ note compares the full basis, not the last block

- Severity: **informational** · Reviews: 3
- Full record: [FND-087664](https://shrincs.review/findings/FND-087664/)

The note says success is when the expected first vector is longer than the target. The estimator's unique-shortest test compares the secret's scale on a projected block with that block's volume.

### What is happening

That comparison is a full-basis test. The estimator's geometric-series predicate compares the secret's scale on a block whose length is the block size minus one. In the closed form, the root Hermite factor is raised to 2 times the block size, minus the dimension, minus one, not to the full dimension. In the simulator form, the squared Gram-Schmidt norm at index dimension minus block size must exceed that same block scale. A longer full-basis first vector is a different predicate.

### Why it matters

The note states no numeric block size, so no published cost changes. The pinned group order is the modulus the note says is its only curve input. Those lines state no predicate. A reader who codes the printed comparison codes the full-basis test. The node still only checks signatures.
