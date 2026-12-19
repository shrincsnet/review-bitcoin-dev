# Changes and sources — Correct P-521 security-margin and attack-cost estimates

Five security-estimate statements are wrong or unpinned. Grinding capacity is given as 0 bits where it is finite, and the Bleichenbacher-vs-lattice gap is off by roughly four orders of magnitude. The embedding degree is exactly (n-1)/4 rather than a 68-bit floor. The Cheon comparison omits the n+1 factor 22,193,543 and reverses dominance. The modular-polynomial share is 1.19%, not under 1%.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Records the exactly computed P-521 grinding capacity, lattice gap, embedding degree, Cheon costs and modular-polynomial cost share in place of the earlier approximate claims. | [FND-092439](https://shrincs.review/findings/FND-092439/) · [FND-091674](https://shrincs.review/findings/FND-091674/) · [FND-102774](https://shrincs.review/findings/FND-102774/) · [FND-102825](https://shrincs.review/findings/FND-102825/) · [FND-102881](https://shrincs.review/findings/FND-102881/) |