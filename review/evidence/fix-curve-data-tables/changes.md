# Changes and sources — Fix wrong values in P-521 curve data tables

The 11/13 torsion lists swap S_788 and S_862. All seven trace entries for seeds 60-69 contradict their own orders. The q=3 and q=5 Hurwitz-Kronecker baselines are wrong.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Records the corrected sieve list placement, the trace formula and the exact volcano baselines, since the original tables are not in this tree. | [FND-101530](https://shrincs.review/findings/FND-101530/) · [FND-101028](https://shrincs.review/findings/FND-101028/) · [FND-100793](https://shrincs.review/findings/FND-100793/) |