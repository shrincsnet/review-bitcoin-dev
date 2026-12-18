# Changes and sources — Correct limb-span and leading-zero-bit comments for P-521 constants

Two bit-accounting statements are off. Bits 320..519 reach into limb 8 (bits 464..519), not just limbs 5..7. The 9 leading zero bits belong to the curve coefficient b and the 521-to-512 digest budget, while G_x has 8 in the 66-byte form (1 in the 521-bit field).

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | Document that bits 320..519 of the group order span limbs 5..8, with bits 464..519 in the low 56 bits of limb 8. | [FND-097643](https://shrincs.review/findings/FND-097643/) |
| `src/crypto/p521.cpp` | Document that G_x has 8 leading zero bits in the 66-byte form (1 in the 521-bit field) and that the 9-bit count belongs to b and the 521-512 digest budget. | [FND-096801](https://shrincs.review/findings/FND-096801/) |