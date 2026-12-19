# Changes and sources — Correct P-521 group-order, twist and torsion statements in docs

Several statements about P-521 group structure are wrong: the trace mod 11, whether negating b preserves prime order, the field of definition of the twist's full 5-torsion, how the 3-torsion roots split across the two signs, the Weil-restriction splitting, and the 4-torsion and 2-torsion claims. One PR fixes each statement and records the exact values, without touching any curve constants.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | States that negating b moves to the quadratic twist, whose order is 2(p+1) - n, so prime order is not invariant under b -> -b. | [FND-103776](https://shrincs.review/findings/FND-103776/) |