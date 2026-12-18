# Recorded evidence — Correct seed, timestamp and stream claims in the P-521 provenance notes

Question: Should the provenance notes stop claiming a shared srand48 stream and unique chronology, and instead state the verified timestamps, collisions and seed-bit facts?

## FND-102456 — P-256 and P-384 do not share P-521's srand48(871002724) stream

- Severity: **informational** · Reviews: 2
- Full record: [FND-102456](https://shrincs.review/findings/FND-102456/)

GRV-068132 claims a single un-reseeded srand48(871002724) stream yields P-521 (S_1135), P-256 (S_1934), and P-384 (S_2703). Direct verification proves S_1934 and S_2703 do not match P-256/P-384; P-256 uses t=871696354 (k=1841, +8.03d) and P-384 uses t=872952608 (k=2687, +22.57d).

### What is happening

This discrepancy is in the note's provenance claim, not in SHRINCS or P-521. NIST P-256 and P-384 do not come from the `srand48(871002724)` stream at all. Direct evaluation of `srand48(871002724)` reproduces P-521 at block `1135`, but produces completely unrelated bytes at blocks `1934` and `2703`, and neither the P-256 nor the P-384 seed appears anywhere in the first 100,000 bytes (5,000 blocks) of that stream. Instead, P-256 and P-384 come from distinct `srand48` calls seeded days and weeks later: P-256 at `t = 871696354` (August 16, 1997, block `1841`) and P-384 at `t = 872952608` (August 30, 1997, block `2687`).

### Why it matters

Pinned P-521 curve parameters (`src/crypto/p521.cpp` lines 94-112) and Schnorr verification (`doc/p2mr-pqc.md` lines 167-178) are unaffected. However, readers relying on the note would falsely believe that P-521, P-256, and P-384 share one 32-bit seed and would overstate joint BADA55 rigidity amortization across the three NIST curves.

## FND-102184 — Cross-week POSIX srand48 LCG trajectories collide 170 times at step distance 65,536

- Severity: **informational** · Reviews: 3
- Full record: [FND-102184](https://shrincs.review/findings/FND-102184/)

GRV-068090 claims no LCG collision between Week 1 [873072000,873676799] and Week 2 [873676800,874281599] after sampling 50 seeds for 2,000 steps. Exhaustive check proves 170 colliding pairs (87 fwd, 83 bwd) within 100,000 steps, all at exact minimum distance 65,536.

### What is happening

This discrepancy is in the note's LCG analysis, not in SHRINCS or P-521. Because every `srand48(t)` seed fixes the low 16 bits to `0x330E` and those bits have exact period `65,536`, collisions within 100,000 steps occur if and only if the step offset is `+/-65,536`—impossible to see in 2,000 steps—and the colliding subspace collapses from `2^48` to `2^32`. Exhaustive exact enumeration finds **170 colliding cross-week pairs** (87 forward, 83 backward), all at exact minimum step distance **65,536**.

### Why it matters

Pinned P-521 parameters (`src/crypto/p521.cpp` lines 94-112) and Schnorr verification (`doc/p2mr-pqc.md` lines 167-178) are unaffected. However, a reader relying on the note would wrongly treat September 1997 cross-week `srand48` ensembles as collision-free, overlooking 170 exact trajectory merges after step 65,536.

## FND-101156 — The unique 1997-1998 chronology omits a second in-window 256-bit start time

- Severity: **informational** · Reviews: 3
- Full record: [FND-101156](https://shrincs.review/findings/FND-101156/)

Write-up lists one 256-bit start and calls the 1997-1998 state unique. Independent: a deposited second aligned start 902943802 sits inside the asked window and reorders 256 after 384 and 224.

### What is happening

This is not about the hash-based signature scheme. An earlier merged write-up already lists a second aligned start time for the same 256-bit seed inside the closed 1997-1998 window the question named: 902943802 at 1998-08-12 17:43:22 UTC, block 132913. That later time sits after both the 384-bit start and the 224-bit start, so the five-curve order is not unique. Block 132913 equals 1841 plus eight steps of 16384.

### Why it matters

A reader who takes the unique-order table as the full 1997-1998 census will miss that two 256-bit start times recover the published seed in that window. Using the later time reorders 256 after 384 and 224. The no-bit-length-order answer survives; uniqueness of the chronology does not. Named curve bytes are unchanged.

## FND-102244 — Alternating seed 0xAA..AA has pre-mask bit 520 equal to 1, refuting the both-zero claim

- Severity: **informational** · Reviews: 3
- Full record: [FND-102244](https://shrincs.review/findings/FND-102244/)

GRV-068120 claims both 0x55..55 and 0xAA..AA have bit_520(c)=0 and match S_1135's bit-520 zero property. Exact FIPS 186-2 SHA-1 shows H_0(0xAA..AA)=e5fefec5...9db10940175be has bit 40 (pre-mask bit 520) = 1, not 0; only 0x55..55 matches S_1135 (bit 520 = 0, Euler QR).

### What is happening

This discrepancy is in the note's bit-520 result, not in SHRINCS or P-521. Before 520-bit masking, bit 520 of `c` is bit 40 of `H_0 = SHA-1(S)`. While `0x55..55` indeed has bit 40 equal to `0` (`H_0` ends in `470c80097b4`, matching the deployed seed), `0xAA..AA` has `H_0 = e5fefec5...b10940175be`, whose bit 40 is **`1`** (nibble `0xb = 0b1011`). Checking post-mask `c` forces bit 520 to `0` tautologically for every seed; pre-mask, `0xAA..AA` has bit 520 set and `c41` differs from `c40` by `2^520`. The Euler verdicts stand.

### Why it matters

Pinned P-521 parameters (`src/crypto/p521.cpp` lines 94-112) and Schnorr verification (`doc/p2mr-pqc.md` lines 167-178) are unaffected. However, readers relying on the note would misclassify `0xAA..AA` as matching the deployed seed's pre-mask bit-520 zero property and assume its 40- and 41-bit heads coincide.

## FND-100339 — Half-range root selection swaps to the twist and keeps the 584-candidate pool

- Severity: **informational** · Reviews: 2
- Full record: [FND-100339](https://shrincs.review/findings/FND-100339/)

Question asked how choosing b<p/2 vs b>p/2 (root-sign) alters first-hit prime-order rate between E_b and E_{-b}. Write-up says it only halves the pool. Independent: p-b is the twist and keeps all 584 Euler-valid seeds. No srand48. No SHA-1. No SEA.

### What is happening

This is not about the hash-based signature scheme. Replacing a coefficient b with p minus b is the twist curve, because p minus b equals minus b in the field, and minus one is a non-residue for this prime. That replacement keeps every Euler-valid seed. The 584-pool is unchanged. Halving the pool is a different operation: keep only seeds whose Euler root already lies in one half. The question asked the root-sign convention, not that filter.

### Why it matters

A reader who treats "only halves the pool" as the answer to a root-sign convention is reading a filter result. Named curve bytes are unchanged.
