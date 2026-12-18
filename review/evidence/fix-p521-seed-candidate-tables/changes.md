# Changes and sources — Correct P-521 candidate seed survivor and cofactor tables

Several survivor tables use a min(r, p-r) root flip that evaluates the wrong curve. This misreports 3-torsion and survivor sets in S_930..935, S_980..989 and S_120..239. The smallest known cofactor is also 16 (S_261 and S_906), not 619.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Records the corrected survivor lists for S_930..935, S_980..989 and S_120..239 using the canonical -b = p - b convention, and the verified h = 16 candidates S_261 and S_906. | [FND-089096](https://shrincs.review/findings/FND-089096/) · [FND-089179](https://shrincs.review/findings/FND-089179/) · [FND-089661](https://shrincs.review/findings/FND-089661/) · [FND-089249](https://shrincs.review/findings/FND-089249/) |