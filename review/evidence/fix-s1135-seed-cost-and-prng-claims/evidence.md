# Recorded evidence — Fix S_1135 seed search-cost and srand48 initialization statements

Question: Should the S_1135 notes use the finite 160-bit seed domain, the exact 2^-37 fixed-target fraction, and the true srand48 initial state?

## FND-092230 — S_1135 2^520 preimage and 2^260 collision costs ignore the 160-bit P-521 seed domain

- Severity: **informational** · Reviews: 2
- Full record: [FND-092230](https://shrincs.review/findings/FND-092230/)

GRV-061100 claims targeting P-521's b via 520-bit c costs 2^520 preimage hashes and ~2^260 birthday work. Because FIPS 186-2 / SP 800-186 fixes the P-521 seed domain at 160 bits (2^160 seeds, 2^162 SHA-1 calls), exhaustive search decides any preimage or collision in <= 2^162 hashes.

### What is happening

This finding is about an archived S_1135 work-factor record rather than SHRINCS or P-521 itself. In FIPS 186-2 Appendix 6.4 and SP 800-186 Appendix C.3.1, the P-521 seed S is a fixed 160-bit string, so the entire seed-to-c map has only 2^160 inputs (requiring at most 2^162 SHA-1 calls to evaluate every seed). Claiming a target preimage costs 2^520 hash calls and a collision costs 2^260 confuses reciprocal random-oracle output probabilities with finite-domain search costs: both figures vastly exceed the entire 2^160 input domain, and the true cap of 2^162 SHA-1 calls lies far below the underlying question's 2^400 threshold.

### Why it matters

The bit-slice verification and qualitative conclusion that discarding the top 120 bits introduces no truncation weakness stand, but the stated 2^520 and 2^260 work factors are impossible over the 160-bit seed domain; the supported conclusion is expected non-existence (2^-360 preimages, 2^-201 colliding pairs).

## FND-092345 — Fixed-target srand48 state fraction for S_1135 is 2^-37, not 2^-101

- Severity: **informational** · Reviews: 3
- Full record: [FND-092345](https://shrincs.review/findings/FND-092345/)

GRV-061357 applies the random-target union bound 2^48*2^11/2^160 = 2^-101 to fixed S_1135 over all 48-bit drand48 states. Because the 48-bit LCG is a bijection, stepping backwards yields 2,048 distinct states emitting S_1135 in blocks 0..2047: exact fraction 2^11/2^48 = 2^-37.

### What is happening

The union bound `N * L / 2^160` applies to a uniformly random 160-bit target,
not to the fixed target `S_1135` which is known to lie on the `drand48()`
orbit. Because the 48-bit LCG transition is a bijection on `(0, Ellipsis, 45)`,
stepping backwards by `20*j` steps from the anchor state yields 2,048 distinct
48-bit initial states that emit `S_1135` in aligned blocks `0..2047`. The exact
state fraction over all `2^48` states is therefore `2^11 / 2^48 = 2^-37`, not
`2^-101`.

### Why it matters

No defect in pinned `secp521r1` code is involved. However, quoting `2^-101`
overstates the full-48-bit-state distinguishability bound for fixed `S_1135` by
64 bits and confuses a random-target expectation with the deterministic orbit
preimage count.

## FND-092981 — srand48(t) sets Xi low 16 bits to 330E, so the recorded first state is wrong

- Severity: **informational** · Reviews: 2
- Full record: [FND-092981](https://shrincs.review/findings/FND-092981/)

Independent python3 -I: POSIX srand48(871002724) starts Xi at (t<<16)|0x330E. GRV-061535 uses X0=t; its X1=164939256335519 MATCH that wrong start. POSIX first successor is 23656402014465. After 22700 high-order eight-bit outputs POSIX MATCH the published seed; the recorded start DIFF.

### What is happening

This finding is about an archived seed-generator catalog note, not the SHRINCS signature scheme. POSIX srand48 copies the 32-bit seed into the high-order 32 bits of Xi and sets the low-order 16 bits to 330E. Starting at the raw seed instead, the recorded next state 164939256335519 is the successor of 871002724, not the successor of that POSIX start. The POSIX successor is 23656402014465. After 22700 successive high-order eight-bit outputs the POSIX stream matches the published 160-bit seed; the recorded start does not.

### Why it matters

Named 521-bit field constants in the node source are unchanged. A reader who copies the recorded start cannot reconstruct the published seed block or the first eight high-order output bytes 156998777b53cb51. The recurrence constants themselves are the POSIX values.
