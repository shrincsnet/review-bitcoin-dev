# Changes and sources — Correct the P-521 n-1 and n+1 divisor and Cheon-cost notes

The notes quote d=450 for n+1 and give a Cheon cost of 2^256.1. n+1 also has the prime 22,193,543 and larger divisors up to 9,987,094,350, which gives a cost of about 2^243.89. The n-1 oracle gap is 65.2 bits once the known cofactor factors are included, not 9.8. The quoted Cheon <2^200 windows fail at their closed endpoints, and the Pollard-rho gap residual is 5.485469e-68 bits.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | Adds a comment after CURVE_N with the full known divisors of n+1 and n-1, the Cheon costs derived from them, the corrected Cheon windows and the corrected Pollard-rho gap residuals. | [FND-093907](https://shrincs.review/findings/FND-093907/) · [FND-094392](https://shrincs.review/findings/FND-094392/) · [FND-094988](https://shrincs.review/findings/FND-094988/) · [FND-095024](https://shrincs.review/findings/FND-095024/) · [FND-095899](https://shrincs.review/findings/FND-095899/) |