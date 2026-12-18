# Changes and sources — Correct curve-search elimination counts and claims in the P-521 parameter notes

Several numeric and structural claims in the notes are wrong. The 3-torsion sieve leaves 110 curves, not 115, and +153 has 3-torsion, so 16 survive rather than 17. The 45-digit ECM budget is 4,480 expected curves. Negating c brings back the 552 twists, and b=888 has an order-5 point. The a=-3, b=-1984 curve has prime order. p = 2^521-1 is 1 mod 3, so these curves are ordinary rather than supersingular. 2^521-115 is a residue-1 candidate, and the empty-range density is about 1/181, not 1/80.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | Adds a comment stating that p = 2^521 - 1 is 1 mod 3 (ordinary j=0 curves) with the order-3 point as counterexample to an order of p + 1; no executable code changes. | [FND-096952](https://shrincs.review/findings/FND-096952/) |