# Changes and sources — Correct seed, timestamp and stream claims in the P-521 provenance notes

The notes claim P-256, P-384 and P-521 share one srand48 stream, but they use separate timestamps. They also claim a unique 1997-1998 ordering and no cross-week LCG collisions, and both are wrong. Other claims are also off: the 0xAA..AA bit-520 statement, the half-range root selection (which swaps to the twist), and a 2556/7201 figure that is a density product, not a census.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Adds a background note with the separate seed timestamps and block indices, the 170 cross-week collisions at distance 65,536, both in-window 256-bit start times, the pre-mask bit 520 values and the twist-swap description. | [FND-102456](https://shrincs.review/findings/FND-102456/) · [FND-102184](https://shrincs.review/findings/FND-102184/) · [FND-101156](https://shrincs.review/findings/FND-101156/) · [FND-102244](https://shrincs.review/findings/FND-102244/) · [FND-100339](https://shrincs.review/findings/FND-100339/) |