# Changes and sources — Update twist null results for P-521 sweeps and the empty S_600..S_799 sample

A twist note calls the P-521 question blocked and calls P-256/P-384 out of scope, but merged both-sign sweeps already show zero prime curve or twist orders for P-521 S_0..S_1134. Another note reports a 13.83-bit median 2^16-smooth twist for S_600..S_799, which holds no prime-order curves. The median is computed over composite seeds with ell=2 included.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Adds a limits note replacing the blocked-tool claim with the settled P-521 sweep result, listing P-256/P-384 twist sweeps as open work, and stating the empty prime-order sample for seeds 600..799 with the ell != 2 conditioning caveat. | [FND-091977](https://shrincs.review/findings/FND-091977/) · [FND-102817](https://shrincs.review/findings/FND-102817/) |