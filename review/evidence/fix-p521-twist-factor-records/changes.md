# Changes and sources — Correct P-521 twist factorization records and the residual-security claim

Several twist notes carry wrong numbers. The 5*7*69697531*635884237 product is misprinted, the 461-bit prime is misprinted, and a 490-bit leftover is described as needing ECM although it is already fully factored. A further note infers 225-bit discrete-log security from a 450-bit residual, which does not follow because the largest prime factor sets the bound. One edit pass fixes all four.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Adds a corrected twist-factorization note: the exact small-cofactor product, the 461-bit prime, the already-split 490-bit leftover, and a security statement based on the largest prime factor. | [FND-099289](https://shrincs.review/findings/FND-099289/) · [FND-101995](https://shrincs.review/findings/FND-101995/) · [FND-102339](https://shrincs.review/findings/FND-102339/) · [FND-093508](https://shrincs.review/findings/FND-093508/) |