# Changes and sources — Correct Pollard-rho comparison and scaling figures for P-521

The notes give the gap to Brainpool P512r1 as 4.5 bits or 20.05x, when the exact gap is 4.792 bits (27.70x). The negation-map speedup ratio is inverted, and the multi-target scaling signs and Decaf448 rho cost are wrong. The same-nonce ECDSA/Schnorr reuse case is also mis-stated.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Adds a section with exact Pollard-rho figures: the 4.79-bit (27.70x) Brainpool P512r1 gap, a negation-map ratio below sqrt(2), subtracted multi-target log terms, Decaf448 at 2^222.83, and O(1) key recovery from a shared ECDSA/Schnorr nonce. | [FND-104628](https://shrincs.review/findings/FND-104628/) · [FND-105444](https://shrincs.review/findings/FND-105444/) · [FND-105086](https://shrincs.review/findings/FND-105086/) |