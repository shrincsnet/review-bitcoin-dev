# Changes and sources — Correct numeric cost and lattice estimates in the P-521 analysis section

Several quantitative claims in the section are off. The Gaussian-heuristic ball counts are missing, the known-order Ekera qubit formula uses the unknown-order form, and the 488-bit cofactor is really three primes. The single-group Cheon floor omits a known divisor, the Dickman ratio is 553.30 rather than 560.48, and the centering effect on W_opt is misstated. One docs PR should replace these figures with the recomputed ones.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Adds a P-521 analysis-notes section with the recomputed ball counts, Ekera register sizes, cofactor factorisation, Cheon costs, Dickman constants and centering effect. | [FND-098242](https://shrincs.review/findings/FND-098242/) · [FND-098664](https://shrincs.review/findings/FND-098664/) · [FND-099929](https://shrincs.review/findings/FND-099929/) · [FND-100383](https://shrincs.review/findings/FND-100383/) · [FND-102460](https://shrincs.review/findings/FND-102460/) · [FND-101121](https://shrincs.review/findings/FND-101121/) |