# Changes and sources — Correct auxiliary-input attack cost figures for P-521

Several recorded cost bounds leave out known factors (the 81-bit factor of n-1, the factor 22193543 of n+1). The twist leakage ceiling is also mislabeled and a crossing threshold uses the wrong formula variant. Update the numbers and add the missing qualifications.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Record corrected Cheon cost figures for n-1 and n+1 (including the 81-bit and 22193543 factors), the hypothetical-factor bound, the literal-versus-symmetric formula note, and the full twist leakage range, while keeping the no-oracle caveat for Schnorr. | [FND-099795](https://shrincs.review/findings/FND-099795/) · [FND-099603](https://shrincs.review/findings/FND-099603/) · [FND-100553](https://shrincs.review/findings/FND-100553/) · [FND-100382](https://shrincs.review/findings/FND-100382/) · [FND-099788](https://shrincs.review/findings/FND-099788/) |