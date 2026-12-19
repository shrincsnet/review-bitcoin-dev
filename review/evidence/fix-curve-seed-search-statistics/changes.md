# Changes and sources — Correct curve-seed search counts and sieve density estimates

Several seed-search statistics compare unlike quantities, such as extra hits against totals, or miscount shared-prefix blocks. Candidate-density and sieve-survival estimates use random-integer 1/q laws instead of the GL_2(F_l) Frobenius-trace distributions. This PR fixes the numbers and labels model expectations separately from empirical census counts.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Record the corrected counting conventions and elliptic-curve divisibility estimates for the curve-seed searches, labelling model expectations separately from observed counts. | [FND-104318](https://shrincs.review/findings/FND-104318/) · [FND-104661](https://shrincs.review/findings/FND-104661/) · [FND-105103](https://shrincs.review/findings/FND-105103/) · [FND-105327](https://shrincs.review/findings/FND-105327/) · [FND-105980](https://shrincs.review/findings/FND-105980/) · [FND-106278](https://shrincs.review/findings/FND-106278/) |