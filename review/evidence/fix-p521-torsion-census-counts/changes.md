# Changes and sources — Fix P-521 torsion census counts and the 17-torsion claim

The census misses 94 curves with full 2-torsion and uses a garbled 5-division polynomial that wrongly rejects P-521. The 3-torsion elimination counts are off. A note counts 38 twists in S_960..S_1079 as torsion-free when 42 of 59 actually have 2-torsion. A degree-8 gcd is misread as the full 17-torsion being rational, which wrongly implies that 289 and 1156 divide the order.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Adds the corrected torsion census counts, the 17 odd-order twist seeds and the one-subgroup reading of the degree-8 gcd. | [FND-102841](https://shrincs.review/findings/FND-102841/) · [FND-102422](https://shrincs.review/findings/FND-102422/) · [FND-102724](https://shrincs.review/findings/FND-102724/) · [FND-092195](https://shrincs.review/findings/FND-092195/) |