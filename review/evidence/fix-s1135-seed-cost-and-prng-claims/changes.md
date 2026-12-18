# Changes and sources — Fix S_1135 seed search-cost and srand48 initialization statements

The notes claim 2^520 preimage and 2^260 collision costs, but the P-521 seed domain is only 160 bits, so exhaustive search is capped near 2^162 SHA-1 calls. They apply a random-target bound of 2^-101 to a fixed target, where the exact fraction is 2^-37. They also use the wrong srand48 start: the low 16 bits of the state should be 0x330E. This PR corrects all three.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Add a note that caps seed search at the finite 160-bit domain, separates the random-target bound from the exact 2^-37 fixed-target fraction, and gives the correct srand48 initial state and first successor. | [FND-092230](https://shrincs.review/findings/FND-092230/) · [FND-092345](https://shrincs.review/findings/FND-092345/) · [FND-092981](https://shrincs.review/findings/FND-092981/) |