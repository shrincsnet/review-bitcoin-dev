# Changes and sources — Correct P-521 seed-corpus counts and seed-expansion description

The notes mix up the seed counts: 569 vs 584 residues, 584 vs at most 292 j-invariants, and 583 composite-order curves vs 552 non-residue seeds. They also use raw 160-bit SHA-1 for seed variants and omit the 522-bit equality case. One PR standardises the expansion, fixes the counts, and removes the false claim about the timestamp window.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Adds a background note with the standard 520-bit expansion, the 584 of 1,136 corpus count, 584 distinct j-invariants, 552 non-residue versus 583 composite-order seeds, the seed-variant results, the timestamp self-match and the inclusive 522-bit threshold. | [FND-103309](https://shrincs.review/findings/FND-103309/) · [FND-103509](https://shrincs.review/findings/FND-103509/) · [FND-103605](https://shrincs.review/findings/FND-103605/) · [FND-103179](https://shrincs.review/findings/FND-103179/) · [FND-104029](https://shrincs.review/findings/FND-104029/) · [FND-104056](https://shrincs.review/findings/FND-104056/) |