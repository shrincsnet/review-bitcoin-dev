# Recorded evidence — Correct figures and wording in the P-521 seed-window comment

Question: Should the seed-window comment block in p521.cpp be corrected so its counts, indices, ratios and labels agree with its own stated data?

## FND-092431 — Five window curves have cofactor bound 1, not only one

- Severity: **informational** · Reviews: 2
- Full record: [FND-092431](https://shrincs.review/findings/FND-092431/)

The seed-window note lists cofactor lower bound 1 on five curves: both signs of S_931 and the clean sign of S_933, S_935 and S_940. It then says only S_931 could have prime order and that one point count settles the window. A prime order needs only one sign, so those three clean signs stay open.

### What is happening

This is about that seed-window note, not about the SHRINCS scheme. A prime order needs only one sign. The note's rows leave the twist of S_933, the twist of S_935, and the curve of S_940 with the same cofactor bound as both signs of S_931. S_931 is the only index clean on both signs. That does not mean it is the only index that could have prime order, and one point count does not settle all forty candidates.

### Why it matters

The curve constant is unchanged, and the certificates were not rerun. A later count that follows the note would count only S_931 and leave three signs untested. The question asked whether any candidate in the window was a skipped prime-order curve. On the note's own screens those three signs are still open.

## FND-092530 — The center Euler index stops one seed early

- Severity: **informational** · Reviews: 3
- Full record: [FND-092530](https://shrincs.review/findings/FND-092530/)

The note sets the center Euler index to 583, which is the count of passes before the hit. Its other anchor includes the hit. Adding the hit seed makes 584.

### What is happening

This is not about SHRINCS. A merged census counts 583 Euler passes in the seeds that stop at index 1134. The hit is the next seed, index 1135, and the note treats that seed as the published curve, so it passes the same test. The note's own rule on the other anchor includes the hit. Under that rule the center Euler index is 584.

### Why it matters

A reader who takes 583 as the position of the published curve is one seed early. That number is the count of passes before the hit. The mean and median table in the same note is not this check.

## FND-092713 — The printed pair inflation is 370.6, not 273.5

- Severity: **informational** · Reviews: 3
- Full record: [FND-092713](https://shrincs.review/findings/FND-092713/)

The note prints 273.5 as the inflation for a prime twist order. An earlier note prints trial counts 612.58 and 227,041.6, whose ratio is 370.6, and it prints that conditional rate as about 1 in 370.6.

### What is happening

This is not a defect in SHRINCS. The quantity asked for is the ratio of the two waiting times. An earlier note prints 612.58 trials for a prime order and 227,041.6 trials for both orders prime, and it prints the conditional rate as about 1 in 370.6. Dividing those two printed trial counts gives 370.6. This note's 273.5 is the integer-pair figure. It is not that printed ratio. The note's own independent figure, 361, sits next to 370.6.

### Why it matters

A reader who uses 273.5 will understate the extra trials the prime-twist condition costs, relative to the trial counts and the conditional rate the earlier note already prints.

## FND-093022 — A complete addition law exists for this prime-order curve

- Severity: **informational** · Reviews: 3
- Full record: [FND-093022](https://shrincs.review/findings/FND-093022/)

The note says a short Weierstrass curve with a = -3 has no single complete addition formula. A complete law exists for every prime-order short Weierstrass curve, and the pinned comment says this curve has prime order.

### What is happening

This is not a defect in the SHRINCS signature scheme. It is a claim in that comparison note. The usual chord-and-tangent law does have exceptional cases. A complete addition law still exists for every prime-order short Weierstrass curve over a field whose characteristic is not 2 or 3, and the case a = -3 is one of its specializations. The curve comment says this curve has prime order, and its field prime is 2^521 - 1.

### Why it matters

A reader who trusts the note will think no complete addition law exists for this curve. The 2015 formulas are such a law, including when a is -3.

## FND-093331 — Census tests stream seeds, not shifts of the published coefficient

- Severity: **informational** · Reviews: 2
- Full record: [FND-093331](https://shrincs.review/findings/FND-093331/)

The note tests seed-stream indices and treats a negative index as the twist. The question asks for the published coefficient plus or minus the index, and for a fit statistic the note says it did not compute.

### What is happening

This is about a census note, not about SHRINCS. The question asks about curves whose coefficient is the published coefficient plus or minus an integer from 1 through 500. A negative step there is a different coefficient, not the twist of the positive step. The note studies seed-stream curves and their twists, then says no deviation was found. The fit comparison the question names is the one the note says it did not run.

### Why it matters

A reader can take the divisor counts as a test of the curves next to the published coefficient. They are counts for a seed stream paired with twists. The missing fit comparison is disclosed. The change of family is not. The two families are not the same set of curves.

## FND-093150 — The reported full-day rank is a model probability, not a count

- Severity: **informational** · Reviews: 3
- Full record: [FND-093150](https://shrincs.review/findings/FND-093150/)

The seed-window note gives 84.37%, 60.45% and 37.10% as the rank of block index 1,135 on the full day. Those figures match a geometric model. The note itself says the 86,400 first-hit indexes were not counted, so the requested percentile is still undefined.

### What is happening

This is about that seed-window note, not about the SHRINCS scheme. The question asks which exact percentile index 1,135 occupies among the 86,400 first-hit curves. The three percentages equal a geometric model: one minus (1 minus half the printed rate), raised to 1,136. They are not a count of timestamps. A first-hit index is missing for 86,397 of the 86,400 timestamps, so that percentile is undefined. The title and the closing sentence still give the model percentages as the rank.

### Why it matters

The stored curve constants are unchanged, and those three model percentages do reproduce. What does not stand is calling them the counted rank. Whether this index is unusually far along on that day is still open.

## FND-092432 — S_406(+b) and S_433(+b) have rational 9-torsion (9|#E) and cannot be h=3

- Severity: **informational** · Reviews: 3
- Full record: [FND-092432](https://shrincs.review/findings/FND-092432/)

GRV-060912 lists S_406(+b) and S_433(+b) among 15 cofactor-{2,3,4}-eligible curves in S_400..S_439 (27/42 eliminated) with h=3 only and no 9-torsion. Clean-room psi_9/psi_3 factoring exhibits verified order-9 points on both odd-order curves (9|#E), leaving at most 13 eligible (>=29 eliminated).

### What is happening

Both `S_406(+b)` and `S_433(+b)` have rational points of exact order 9, so
`9 | #E` on both curves. Because both also have odd order (no rational
2-torsion), `#E / 3` is divisible by 3 (composite) and neither `#E / 2` nor
`#E / 4` is an integer. Removing both curves changes the elimination count from
27 to at least 29 of 42 and reduces the shortlist from 15 to at most 13.

### Why it matters

No defect in pinned `secp521r1` code is involved, and the conservative `<= 15`
bound still holds numerically. However, the record's exact 27/15 classification
and follow-up SEA shortlist include two provably ineligible curves.
