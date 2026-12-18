# Changes and sources — Correct P-521 group-order factorizations and Cheon cost figures

The document's Cheon-attack bounds leave out known factors of n-1 and n+1, so they overstate the margins. It also treats a fully factored cofactor as unresolved and gives the wrong leading-ones count for n and n-2. This PR replaces those figures with values recomputed from the pinned CURVE_N.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Added a section recording the corrected Cheon minima for n-1 and n+1, the full factorization of C_513, the corrected leading-ones counts, the no-oracle caveat, and how to reproduce the figures. | [FND-098301](https://shrincs.review/findings/FND-098301/) · [FND-098304](https://shrincs.review/findings/FND-098304/) · [FND-099090](https://shrincs.review/findings/FND-099090/) · [FND-095430](https://shrincs.review/findings/FND-095430/) · [FND-099032](https://shrincs.review/findings/FND-099032/) |