# Recorded evidence — Correct quantum resource estimate figures for P-521 in the PQC doc

Question: Should the P-521 quantum-attack estimates in the PQC doc use the published known-order addition counts, the correct Litinski formula, the per-run Toffoli ratio, and the correct B_Delta thresholds?

## FND-097983 — Litinski fast block is 2n+sqrt(8n)+1, not 2n+sqrt(8n+1)

- Severity: **informational** · Reviews: 2
- Full record: [FND-097983](https://shrincs.review/findings/FND-097983/)

A null-result record misquotes the published fast-block tile formula, moving the plus one inside the square root. Correct routing shares are 8.2856 percent at n=256 and 5.9193 percent at n=521, not 8.1229 and 5.8350.

### What is happening

The quoted formula puts a plus one in the wrong place, inside the square root instead of after it. That small move changes every exact number that follows, at both widths and in the rounded tile counts.

### Why it matters

The direction of the result is unchanged. Routing still grows slower than the register. But the exact fractions in the record do not match its cited source, so anyone reusing them inherits the error.

## FND-098106 — Known-order s = 4 is 652 plus padding additions, not 783

- Severity: **informational** · Reviews: 3
- Full record: [FND-098106](https://shrincs.review/findings/FND-098106/)

Merged write-up prices a 2019 general-logarithm tradeoff at m+2*ceil(m/s)=783 additions at s=4. That is the unknown-order specialization. P-521's group order is published. The 2019 known-order run is about (1+1/s)m group operations: 521+131=652 plus a small pad. No circuits.

### What is happening

This is not about the hash-based signature scheme. The group order of this 521-bit curve is a published integer, so the discrete log is a known-order instance. The 2019 revisit of the general-logarithm algorithm, when the order is known, uses two exponents of lengths m plus a small pad and about m over s. Group operations are then about one plus one over s, times m, which at s equals 4 is 521 plus 131, or 652 plus the pad. The twice-ceiling extra is the unknown-order specialization, where the pad is set equal to that second length.

### Why it matters

A reader who prices a known-order 521-bit logarithm at 783 additions at s equals 4 overstates the 2019 known-order run by 131 additions, and mixes that addition count with control qubits. Named curve bytes are unchanged.

## FND-098302 — K-shot Ekera P-521 latency table uses unknown-order 521+2*ceil(521/s), misstating cutoffs

- Severity: **informational** · Reviews: 3
- Full record: [FND-098302](https://shrincs.review/findings/FND-098302/)

A null-result record applies the unknown-order count 521+2*ceil(521/s) to known-order P-521 K-shot Ekera (2019), overstating additions per shot and understating speedups and 600s cutoffs (s=8 is 587+pad, 1.775x and 1065s at pad=0, not 653, 1.596x and 957s); <2x ceiling holds.

### What is happening

This discrepancy does not affect SHRINCS or node consensus code. P-521 has a published 521-bit prime group order, so the known-order Ekera (2019) algorithm applies: two control registers of lengths 521 plus small padding and ceiling of 521 over s, totaling 521 plus padding plus ceiling of 521 over s additions per shot. Using twice the ceiling corresponds either to the unknown-order specialization or to an inapplicable short-exponent parameter regime.

### Why it matters

A 1,000-second monolithic run at s equal to 8 finishes in 563.34 seconds at zero padding (574.86 seconds at 12-bit padding), beating 600 seconds, whereas the note predicts 626.68 seconds and rejects it under a 957-second cutoff. The below-2x ceiling and single-shot no-go conclusion still hold, while every numerical table entry is inaccurate.

## FND-098435 — 600 s P-521 ratio uses neither published per-run nor run-weighted Toffoli count

- Severity: **informational** · Reviews: 3
- Full record: [FND-098435](https://shrincs.review/findings/FND-098435/)

A published 600 s P-521/secp256k1 comparison reports about 17.2x for the space-optimized Chevignard circuit. Published Table 8 counts give 16.45x per run or 23.93x across 32/22 average runs; 17.2x is a quartic extrapolation of one run. The node specification and code contain no quantum estimate.

### What is happening

This is not a SHRINCS defect, only a literature cost table. Chevignard, Fouque and Schrottenloher 2026 Table 8 gives 2^38.98 Toffolis per run with 22 average runs at 256 bits, and 2^43.02 per run with 32 average runs at P-521. Per run the ratio is 2^4.04 = 16.4498x; over all runs it is (32 * 2^43.02) / (22 * 2^38.98) = 23.9270x. The record's 9.30e12 extrapolates 5.42e11 by (521/256)^4, 4.3% above the published P-521 count 8.9189e12, ignoring the 32-to-22 run ratio. In its own 600 s model the ratios are 16.45x per run and 23.93x run-weighted.

### Why it matters

A reader taking 17.2x as the 600 s Chevignard margin gets neither ratio. The headline is 0.7x high for one run and 6.8x low run-weighted. The node specification and code contain no quantum estimate, so consensus and SHRINCS behaviour are unchanged.

## FND-098461 — Ekera Thm 2 B_Delta minima: 192,327 and 4,010, not 192,311 and 4,012

- Severity: **informational** · Reviews: 3
- Full record: [FND-098461](https://shrincs.review/findings/FND-098461/)

The accepted null result's exact finite-B_Delta thresholds for Ekera (2019) Thm. 2 Eq. (24) on P-521 are wrong. At varsigma=12, B_Delta=192,311 fails 1-10^-4; the minimum is 192,327. At varsigma=13 the minimum is 4,010, not 4,012. The varsigma=14 (2,692), B_eta=2,026 and varsigma=12 padding stand.

### What is happening

This is not about SHRINCS itself, but about two numerical entries in that table. Evaluating the stated formula for the P-521 order shows that a bound of 192,311 falls just below 1 - 10^-4; the smallest passing bound is 192,327. For padding 13 the smallest passing bound is 4,010, not 4,012. The formula, the order, and the other entries are unchanged.

### Why it matters

The record advertises these as exact finite thresholds. Two wrong minima misstate how large a classical search is needed at the margin, although the headline padding (12 additions), the padding-14 value and the eta-search threshold are unaffected. The conclusion about the paper and implementation does not change.
