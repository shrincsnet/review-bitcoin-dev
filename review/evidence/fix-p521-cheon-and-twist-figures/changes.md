# Changes and sources — Correct P-521 Cheon, twist-leakage and collision-margin figures in docs and comments

The resolved Cheon figure omits an 80.45-bit prime factor of n-1. The correct cost is 2^195.26, not 2^235.48, and sqrt(pi*n/4) should be 260.33 bits. The twist small-subgroup leakage is 60.43 bits (modulus 5*7*69697531*635884237), not mod 35. The SHA-512 256-bit collision ceiling should be described as matching only the 256-bit security target, not the raw 260.5-bit Pollard-rho margin.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Adds a bullet to the Limits section with the corrected P-521 Cheon (195.26 bits), square-root (260.33 bits), twist-leakage (60.43 bits) and SHA-512 comparison figures, since the old wording is not present at this commit. | [FND-089838](https://shrincs.review/findings/FND-089838/) · [FND-090086](https://shrincs.review/findings/FND-090086/) · [FND-090089](https://shrincs.review/findings/FND-090089/) · [FND-090066](https://shrincs.review/findings/FND-090066/) |