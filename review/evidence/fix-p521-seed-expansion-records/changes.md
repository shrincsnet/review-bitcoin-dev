# Changes and sources — Correct SHA-1 seed expansion in P-521 derivation notes

Three records hash a 21- or 40-byte concatenation S||i instead of the 20-byte sum (S+i) mod 2^160. Because of this they fail the S_1135 to CURVE_B anchor, and their hashes, c_499, Euler validity, seed counts (584/569/279) and the S_120 order and curve are all wrong. The fix replaces the construction, checks the anchor, and recomputes the dependent values.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | Comment-only note beside CURVE_B stating the 20-byte (S + i) mod 2^160 expansion rule and the CURVE_B anchor check, so re-derivations do not hash a concatenated input. | [FND-101550](https://shrincs.review/findings/FND-101550/) · [FND-101672](https://shrincs.review/findings/FND-101672/) · [FND-102251](https://shrincs.review/findings/FND-102251/) |