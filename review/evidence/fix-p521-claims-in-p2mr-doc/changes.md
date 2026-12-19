# Changes and sources — Correct P-521 parameter-selection and nonce-bias claims in doc/p2mr-pqc.md

The research text in the P-521 section of doc/p2mr-pqc.md contains several incorrect statements. a=-3 does not preclude a degree-3 endomorphism at j=54000, E-521's prime subgroup order is 519-bit with TV about 2^-507.593, the b=2063/2111 table uses a=-3 instead of a=0, and the seed-window model has non-zero variance (374,652.30, SD 612.09). The PR corrects the text only.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Notes that the curve is the standard SEC 2 one and that no claim is made that a = -3 rules out efficient endomorphisms. | [FND-105479](https://shrincs.review/findings/FND-105479/) |
| `doc/p2mr-pqc.md` | Replaces the vague 'negligible' nonce-bias statement with the explicit bound for the 1024-bit reduction modulo the 521-bit order. | [FND-105796](https://shrincs.review/findings/FND-105796/) |