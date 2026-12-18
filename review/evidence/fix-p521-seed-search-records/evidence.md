# Recorded evidence — Update P-521 seed-search records with already-settled prime-order results

Question: Should the P-521 seed-search notes cite the merged results showing zero prime-order curves in S_0..S_1134, instead of listing the question as blocked on SEA?

## FND-089241 — The prime-order count before S_1135 was already settled as zero by merged records

- Severity: **informational** · Reviews: 3
- Full record: [FND-089241](https://shrincs.review/findings/FND-089241/)

Cross-check of a null result on P-521 candidates before S_1135: confirm the discrepancy. The record's count of 583 Euler-valid seeds is right, but it says the exact prime-order count needs SEA and is blocked. Merged records already classify all 1,166 signed curves and find no prime order.

### What is happening

The count of 583 is right; an own replay reproduces it. The blocked conclusion is not. Two merged records already answer exactly this question for the same seed family. One screens out the seeds whose curves have even order, runs SEA on the remaining curves of both signs, and finds every order composite, so no earlier curve has prime order. The other reports the same outcome. An own exact screen for even order reproduces the split of 397 even-order and 186 odd-order seeds. So the exact count is zero, and the question did not need to be reopened.

### Why it matters

For the record's status, yes: it presents a settled count as blocked and asks for it again. For the curve parameters and the pinned code, no.

## FND-089313 — The S_1062 negative twist is already certified composite by a merged listed order

- Severity: **informational** · Reviews: 3
- Full record: [FND-089313](https://shrincs.review/findings/FND-089313/)

Cross-check of a partial null result on negative twists in S_1060..S_1069: confirm the discrepancy. The record leaves the S_1062 negative twist open pending SEA. A merged record lists its exact order, and an own check shows that order is composite and annihilates points on the curve.

### What is happening

The order of that curve was already published in a merged record, which lists the exact order of the S_1062 negative twist. An own replay reproduces the seed and shows that the listed curve coefficient is exactly the negative root used by the record. The listed order lies in the Hasse interval, is composite, and sends three points on the curve to infinity. If the curve order were prime, it would have to equal the listed order, which is impossible. So the S_1062 negative twist has composite order and nothing in the slice is still open.

### Why it matters

For the record's status, yes: it marks as blocked a curve whose order is already known and composite, and asks for the computation again. For the curve parameters and the pinned code, no.

## FND-089598 — Empirical dual-root prime-order hits are 1 versus 1, not double

- Severity: **informational** · Reviews: 3
- Full record: [FND-089598](https://shrincs.review/findings/FND-089598/)

A null-result answers dual-root doubling with a 2x expected-value identity and says the empirical count still needs Schoof-Elkies-Atkin tooling. Independent Euler replay gives 584 quadratic-residue seeds. Merged both-sign counts already show 1 versus 0 hits, so the empirical ratio is 1 versus 1.

### What is happening

This finding is not about consensus verification. Independent integers reproduce the 584-seed Euler census and the 2x expected-value identity. Two earlier merged both-sign point counts already show zero prime-order curves among the 583 earlier seeds on either sign, and one published positive-root hit at the last seed. The empirical dual-root count is therefore 1 versus 1, not double, and does not require a new Schoof-Elkies-Atkin run.

### Why it matters

A reader who takes the record as saying dual-root testing doubles the observed hit rate, or that the empirical count is still unknown, is misled. Neighbouring write-ups already record the complete both-sign census. The deployed verifier uses the published positive root.

## FND-089702 — MOV bound 2^-508.7 divides by 2^521 instead of Hasse interval and ignores zero S_0..S_1134 primes

- Severity: **informational** · Reviews: 3
- Full record: [FND-089702](https://shrincs.review/findings/FND-089702/)

GRV-059060 bounds Pr[ord_n(p) <= 100] <= 5050 / 2^521 = 2^-508.7 by dividing MOV divisor slots by 2^521 instead of the Hasse interval (4*sqrt(p) = 2^262.5; ~2^254.0 primes), understating the slot-ratio bound by 258-267 bits, and claims S_0..S_1134 needs SEA despite GRV-052369 proving 0 primes.

### What is happening

This finding is about a merged P-521 MOV-bound null-result record, not the SHRINCS signature scheme. Dividing the MOV divisor-slot count by `2^521` does not bound `Pr[ord_n(p) <= 100]` for a random prime-order curve: by Hasse's theorem, `n` is confined to `[p + 1 - 2*sqrt(p), p + 1 + 2*sqrt(p)]` of width `4*sqrt(p) = 2^262.5` (containing `~2^254.0` primes), not `[1, 2^521]`. Dividing the `3 <= B <= 100` slot count (`5,047`, or exact cyclotomic degree sum `sum phi(B) = 3,042`) by the Hasse sample space yields `2^-250.2` (width) to `2^-241.7` (primes)—`258.5` to `267.0` bits larger than `2^-508.7`. Furthermore, earlier merged results already ran `ellsea` across all 372 odd-order `±b` curves in `S_0..S_1134` and proved zero prime-order curves exist there, so the `S_0..S_1134` MOV audit is vacuously `0/0`, not blocked.

### Why it matters

The `2^-508.7` bound misstates the MOV divisor-slot denominator by `~259` bits and leaves an already-settled predecessor audit marked blocked. No P-521 curve or node code is broken, so severity is informational.

## FND-089603 — P-192 and P-384 predecessor ranges exist in their own srand48 streams

- Severity: **informational** · Reviews: 2
- Full record: [FND-089603](https://shrincs.review/findings/FND-089603/)

GRV-059095 searches for P-192 and P-384 seeds inside P-521's srand48(871002724) stream and concludes S_0..S_137 and S_0..S_2686 do not exist. Actually P-192's srand48(863966734) hits its seed at S_138 and P-384's srand48(872952608) hits its seed at S_2687, giving those exact predecessor ranges.

### What is happening

Each prime curve has its own timestamp-seeded generator stream rather than sharing the 521-bit curve's timestamp. Replaying the 192-bit curve's own stream from timestamp 863966734 emits its published 20-byte seed uniquely at byte offset 2,760, which is block 138, leaving exact predecessor blocks 0 through 137. Replaying the 384-bit curve's own stream from timestamp 872952608 emits its published seed uniquely at byte offset 53,740, which is block 2,687, leaving exact predecessor blocks 0 through 2,686. Both streams and predecessor counts are already established in earlier merged records.

### Why it matters

For the record's conclusion, yes: both predecessor ranges are genuine confirmed prefixes of their respective curves rather than non-existent ranges, so the negative search inside the 521-bit stream does not answer the assigned question. For pinned node code, no defect follows.
