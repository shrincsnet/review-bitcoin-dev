# Changes and sources — Correct P-521 group-order factorization and Cheon-bound notes

The notes claim only 51 bits of n-1 are factored and that ECPP is needed. They also treat d=450 as the Cheon n+1 bound and give an inverted storage metric. The edit replaces these with the Pocklington proof through the 391-bit prime, the exact n+1 minimum of 2^134.752, and the correct min(sqrt(n/d), sqrt(d)) storage trade-off. It also keeps the statement that standard Schnorr exposes no auxiliary input.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | Comment above CURVE_N now gives the full factorization of n-1 and the Pocklington proof using the 391-bit prime factor, replacing the idea that ECPP is needed. | [FND-092088](https://shrincs.review/findings/FND-092088/) |
| `doc/p2mr-pqc.md` | Added the n+1 reference calculations (d=450 and d=9,987,094,350), the exact minimum over all 288 divisors, the corrected storage metric, the 121.21-bit divisor of n-1, and the no-auxiliary-input qualification. | [FND-091520](https://shrincs.review/findings/FND-091520/) · [FND-092090](https://shrincs.review/findings/FND-092090/) · [FND-092206](https://shrincs.review/findings/FND-092206/) |