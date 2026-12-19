# Changes and sources — Use recorded exact orders and fix seed validity notes for P-521 seeds

Several notes say no point count or exact order exists for a window or seed, but a merged table already lists both orders for those curves. The S_1013 verdict ignores divisors already known from those orders. Seed S_509 fails the Euler QR gate, so the torsion table claimed for it is invalid and no curves exist.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Records the corrected seed results (full trial division for seed 1013, recorded orders for the other seeds, retraction of seed 509) instead of leaving claims of missing orders or valid curves. | [FND-091279](https://shrincs.review/findings/FND-091279/) · [FND-091796](https://shrincs.review/findings/FND-091796/) · [FND-091882](https://shrincs.review/findings/FND-091882/) · [FND-102893](https://shrincs.review/findings/FND-102893/) |