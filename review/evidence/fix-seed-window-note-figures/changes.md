# Changes and sources — Correct figures and wording in the P-521 seed-window comment

Several statements in the seed-window note disagree with its own numbers or overstate what was computed. Examples: the center Euler index is 583 where 584 is meant, the inflation is printed as 273.5 where 370.6 is meant, and the claim that only one curve has cofactor bound 1 is wrong. The note also says no complete addition law exists for a=-3 prime-order curves, and presents model percentages as counted ranks. This PR makes comment-only fixes.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | Comment-only: states that the addition formulas used have exceptional cases handled by hand, and that a complete law exists for prime-order curves, instead of implying none exists. | [FND-093022](https://shrincs.review/findings/FND-093022/) |