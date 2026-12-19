# Changes and sources — Correct x87 rounding and POSIX rand() claims in the P-521 provenance notes

The rounding note says FRNDINT on drand48()*256.0 matches (X>>40)&0xFF in all four rounding modes. That is false for RC=00 and RC=10, because exact input does not make FRNDINT behave like floor. The rand() note reports 2^-118.03 as an exact probability where exhaustive checks show zero hits and cap random-target odds at 2^-129 or lower. The fix corrects both.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Adds a provenance note that limits x87 FRNDINT equivalence to RC=01/RC=11, reports the RC=00 and RC=10 divergence counts, and states zero rand() hits with single-cycle bounds instead of 2^-118.03. | [FND-101389](https://shrincs.review/findings/FND-101389/) · [FND-101973](https://shrincs.review/findings/FND-101973/) |