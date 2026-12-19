# Changes and sources — Correct twist-cofactor hit-rate and first-hit census arithmetic

Inclusion-exclusion is applied to disjoint events n_twist = h*q, so the factor, probability and expected count are understated (54/35 should be 176/105, and 738 should be about 802). A separate census divides the 1,296,000-timestamp window by 361.13 when that window already gives one prime-order curve per timestamp. It also keeps even cofactors that an odd twist order cannot have.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | Adds a comment stating that the twist order 2^522 - n is odd, so even twist cofactors cannot occur. | [FND-093216](https://shrincs.review/findings/FND-093216/) · [FND-113463](https://shrincs.review/findings/FND-113463/) |