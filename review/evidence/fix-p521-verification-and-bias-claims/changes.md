# Changes and sources — Correct verification-edge-case and distribution-bias statements for P-521

A zero second scalar rebuilds -e*P, not infinity, so there is no extra nonzero check. The 1024-bit reduction distance is stated against [0,p-1] rather than [1,p-1]. The bit-520 restriction excludes half of all j-invariants, and the 37.56-bit budget does not rule out twist weakening at the write-up's own smooth-twist density.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | States that a zero second scalar is accepted by the range check, rebuilds -e*P, and is rejected only if that is infinity, so no extra nonzero check exists. | [FND-100848](https://shrincs.review/findings/FND-100848/) |
| `doc/p2mr-pqc.md` | Labels the reduction distance as measured against [0, p-1] and gives the exact figures against [1, p-1]. | [FND-102299](https://shrincs.review/findings/FND-102299/) |
| `doc/p2mr-pqc.md` | Corrects j(c) to 6912c/(4c+27), reports a total variation distance above 1/2 and 50% j-invariant exclusion, and separates this from subset sampling. | [FND-102333](https://shrincs.review/findings/FND-102333/) |
| `doc/p2mr-pqc.md` | Limits the unreachability claim to classes with inverse density above 37.56 bits, notes that 2^7.9 smooth-twist density is inside the budget, and calls the even-Y lift a verifier check. | [FND-100150](https://shrincs.review/findings/FND-100150/) |