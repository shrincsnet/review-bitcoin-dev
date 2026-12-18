# Changes and sources — Add P-521 LiftX tests for x-coordinates shared with the twist

LiftX rejects twist x-coordinates only when the right-hand side is a non-residue. Same-x points shared with E(-b) map onto E(+b) instead of being rejected. The x-only leakage figures should also be 59.428076 bits (P-521) and 1.50 bits (Ed448), not 60.43 and 2.00.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | Clarify that LiftX does not reject every twist-related x-coordinate and that x-only keys identify both P and -P. | [FND-089675](https://shrincs.review/findings/FND-089675/) |