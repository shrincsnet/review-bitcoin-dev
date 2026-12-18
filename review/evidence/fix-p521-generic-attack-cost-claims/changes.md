# Changes and sources — Correct multi-target rho, lattice and SHAKE256 preimage cost claims

The multi-target rho table is an amortized per-key cost, not first-of-M work. The lattice record uses the short-DLP basis and a nearest-peak error bound that does not hold for full-width keys. The SHAKE256 preimage claim of 512 bits is really about 256 bits. This PR relabels and corrects these claims.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Adds a Limits note giving the first-of-M versus amortized rho cost, the correct lattice construction for full-width keys, and the min(output, 256) SHAKE256 preimage bound. | [FND-098424](https://shrincs.review/findings/FND-098424/) · [FND-098475](https://shrincs.review/findings/FND-098475/) · [FND-098659](https://shrincs.review/findings/FND-098659/) |