# Changes and sources — Correct cofactor factorization, Cheon cost and Curve448 comparison figures

The Cheon margins ignore known factors. n-1 gives 2^195.26 and n+1 gives 2^134.752 (or 2^174.589 under sqrt+d), not 250.704 and 243.89. The 502/513/516/521-bit cofactors are composite. The 48.2-bit n+1 figure is for the full 867-cofactor order, not the prime subgroup. The 256-bit bound holds through h=85, and Curve448 |D| is 450-bit.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Records the fully factored cofactors, the recomputed Cheon, n+1, small-cofactor and Curve448 figures, and the composite classification. | [FND-096845](https://shrincs.review/findings/FND-096845/) · [FND-097387](https://shrincs.review/findings/FND-097387/) · [FND-097514](https://shrincs.review/findings/FND-097514/) · [FND-098134](https://shrincs.review/findings/FND-098134/) · [FND-096992](https://shrincs.review/findings/FND-096992/) · [FND-097218](https://shrincs.review/findings/FND-097218/) |
| `test/functional/test_framework/crypto/p521.py` | Adds a check that the documented factors divide n-1 and that the largest cofactor under 6h <= 512 is 85. | [FND-096845](https://shrincs.review/findings/FND-096845/) · [FND-096992](https://shrincs.review/findings/FND-096992/) |