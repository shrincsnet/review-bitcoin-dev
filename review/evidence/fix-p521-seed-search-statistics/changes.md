# Changes and sources — Correct seed-search, CM census and HNP statements in the P-521 report

The report mislabels a probability, miscounts imprimitive forms and even fundamental discriminants, and mis-attributes a square-root choice to NIST. It also claims BKZ blocksizes of 'hundreds' where a GSA calculation gives 57-59. This PR fixes each statement and adds the missing labels.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | Comment-only change stating that the power-based square root is a convention and that both signs satisfy the curve equation. | [FND-103475](https://shrincs.review/findings/FND-103475/) |
| `doc/p2mr-pqc.md` | Clarifies that the even-Y rule fixes the sign of the root and that the choice of power is not NIST-mandated. | [FND-103475](https://shrincs.review/findings/FND-103475/) |