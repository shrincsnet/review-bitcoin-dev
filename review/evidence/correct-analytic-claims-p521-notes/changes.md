# Changes and sources — Correct analytic and probabilistic claims in P-521 notes

The notes contain a density shift off by a factor of ln(p), an incomplete GRH class-number bound, a cofactor band rate that counts only least prime factors, and a false coprimality claim. They also claim the Hasse bits stay unchanged for negative traces. Each needs a verified correction.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Adds a section stating the corrected density shift, class number bound, cofactor band probability, sum and parity relations, and the effect of negative traces on the bits of p + 1. | [FND-101228](https://shrincs.review/findings/FND-101228/) · [FND-101238](https://shrincs.review/findings/FND-101238/) · [FND-101606](https://shrincs.review/findings/FND-101606/) · [FND-101577](https://shrincs.review/findings/FND-101577/) · [FND-101531](https://shrincs.review/findings/FND-101531/) |