# Changes and sources — Correct quantum-attack resource estimates for P-521

Several estimates in the doc contradict the cited papers. The Chevignard RNS table understates the moduli count by over 5,000x. The qubit-cap analysis uses an invented 2^w model instead of Haner et al. accounting. The Draper QFT T-count omits rotation multiplicity and the QFT/modular layers. The Ekera-Hastad depth and lattice formulas are wrong. This PR replaces each with the cited-source figures.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Records the quantum resource figures as given by their cited sources (RNS modulus size, in-place lookup qubit cost, per-layer QFT T-counts, Ekera-Hastad scaling) so the Limits section does not imply the earlier incorrect estimates. | [FND-087421](https://shrincs.review/findings/FND-087421/) · [FND-106391](https://shrincs.review/findings/FND-106391/) · [FND-106505](https://shrincs.review/findings/FND-106505/) · [FND-106306](https://shrincs.review/findings/FND-106306/) |