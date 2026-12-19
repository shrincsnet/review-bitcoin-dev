# Changes and sources — Correct theoretical claims in the P-521 curve analysis notes

The notes contain several mathematical or modelling errors. The CM-core search omits the 584-seed SEA records, halves the Sato-Tate tails and double-counts twists. The Galbraith-McKee total (4.854) uses naive weights where the exact value is 4.292. They also claim a=-3 excludes j=1728, claim no canonical lift exists over F_p, and compare 521-bit and 448-bit curves under different circuit models. The fix restates each with the correct reasoning.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Document that a = -3 excludes only j = 0, that b != 0 excludes the j = 1728 curve, and that canonical lifts over F_p are non-trivial with Satoh's method impractical because Phi_p has degree p + 1. | [FND-102252](https://shrincs.review/findings/FND-102252/) · [FND-102335](https://shrincs.review/findings/FND-102335/) |