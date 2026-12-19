# Recorded evidence — Correct bias, uniformity and rejection-probability statements for P-521 scalar derivation

Question: Should the notes on 1024-bit reduction mod the P-521 order, HKDF-Expand uniformity and mask rejection state the exact statistical quantities?

## FND-104645 — HKDF-Expand uniformity claim contradicts its 512-bit support bound

- Severity: **informational** · Reviews: 3
- Full record: [FND-104645](https://shrincs.review/findings/FND-104645/)

A null-result record asserts HKDF-Expand(SHA-512, 1024) has at most 2^512 outputs yet reduces total variation distance to uniform Z_n from 1 - 2^-9 to ~2^-503. Any distribution on <= 2^512 points has TV >= 1 - 2^512/n (~0.99805). Also misstates T1/T2 collision independence and omits 4 bits vs 9.

### What is happening

This is a mathematical contradiction in a null-result record, not a defect in SHRINCS itself or in P-521. Any distribution supported on at most 2^512 elements of Z_n (where n exceeds 2^520) has statistical total variation distance at least 1 - 2^512/n (about 0.99805, or 1 - 2^-9) from uniform, never 2^-503. Expanding a 512-bit block cannot enlarge its support; even a truly uniform 1024-bit input gives roughly 2^-506.50, not 2^-503. Moreover, T2 takes both the key and the info string alongside T1, so a T1 collision does not force a T2 collision when either varies. The prose also flips 2^-9 with 1 - 2^-9 and writes 9 bits instead of 4 between 2^256 and 2^260.

### Why it matters

P-521 parameters, node code, and consensus rules are unaffected. However, conflating statistical uniformity with computational pseudorandomness leaves the record's uniformity and collision conclusions inconsistent.

## FND-105083 — The 1024-bit P-521 reduction has total variation about 2^-506.504

- Severity: **informational** · Reviews: 2
- Full record: [FND-105083](https://shrincs.review/findings/FND-105083/)

For a uniform 1024-bit integer reduced modulo the P-521 group order, the exact total-variation distance to uniform is r(n-r)/(n*2^1024), where r is the remainder of 2^1024 divided by n.

### What is happening

The discrepancy is in the research record’s probability calculation. The first residues in order each receive one extra input, and collectively receive all inputs left over after the full cycles. Under the uniform comparison distribution, those same residues already receive a share of the total probability. The distance is the excess after subtracting their share under that comparison.

### Why it matters

A reader carrying the printed equality into a probability calculation would overstate the exact P-521 distance by about a factor of ten. Both the exact result and the printed expression lie below the proposed bound of two to the power minus 503. The correction concerns the distribution for the stated uniform-input model.

## FND-105429 — Maximum relative bias of 1024-bit reduction mod P-521 order is r/2^1024 (2^-503.148), not (n-r)/2^1024

- Severity: **informational** · Reviews: 3
- Full record: [FND-105429](https://shrincs.review/findings/FND-105429/)

GRV-070256 reports the 1024-bit mod-n relative bias as (n-r)/2^1024 = 2^-506.356 (3.356 bits below 2^-503). Since r = 2^1024 mod n > n/2 (r/n = 0.9023), the maximum absolute single-residue relative bias is r/2^1024 = 2^-503.148 (only 0.148 bits below 2^-503).

### What is happening

Writing two to the 1024 as `q * n + r`, the first `r` residues get `q + 1` preimages (signed relative deviation `+(n - r) / 2^1024`), while the remaining `n - r` residues get `q` preimages (signed relative deviation `-r / 2^1024`). Because `r` is 90.23 percent of `n` (`r > n / 2`), the underrepresented residues have a larger absolute deviation. The true maximum absolute relative bias is `r / 2^1024`, equal to two to the minus 503.148, clearing two to the minus 503 by only 0.148 bits.

### Why it matters

Yes for quantitative accuracy, though no consensus or code defect exists since the corrected bias still stays below two to the minus 503. Both the stated bias and its 3.356-bit margin are off by 3.207 bits.

## FND-105434 — The 521-bit mask has nonzero rejection probability d/2^521, and three 522-bit trials occur with probability ~1/8

- Severity: **informational** · Reviews: 3
- Full record: [FND-105434](https://shrincs.review/findings/FND-105434/)

GRV-069651 correctly computes the 522-bit rejection rate and mean, but falsely claims in its title that 3 trials occur with probability ~2^-262 (actually P(T=3)=q^2*p~1/8, P(T>=3)~1/4) and falsely claims a 521-bit mask has 0 rejection and 2^-9 bias (actually P(reject)=d/2^521=2^-262.49).

### What is happening

Both claims are false. First, for a geometric distribution with rejection probability just above one half, three trials occur with probability roughly one eighth (and three or more with probability one quarter), not two to the minus 262—the record's own body contradicts its title by listing `P(3) = 0.125`. Second, because the P-521 order is strictly below two to the 521 by a 259-bit difference `d`, a uniform 521-bit draw is rejected with probability `d / 2^521` (roughly two to the minus 262.49), not zero; with rejection it is exact uniform, and even reduction modulo `n` has total-variation distance two to the minus 262.49, not a two to the minus 9 bias.

### Why it matters

Yes for design-trade-off accuracy, though consensus and node code are unaffected and the central 522-bit formulas survive. The false comparison distorts 521-bit versus 522-bit masking.
