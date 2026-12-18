# Changes and sources — Update P-521 seed-search records with already-settled prime-order results

Merged records already classify all 1,166 signed curves for S_0..S_1134 and find no prime order. The S_1062 negative twist is certified composite. Dual-root empirical hits are 1 versus 1. The MOV bound should use the Hasse interval. The P-192 and P-384 predecessor ranges should be taken from their own srand48 streams.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | Records the settled seed-search results (zero prime-order curves before S_1135, composite S_1062 twist, 1 vs 0 dual-root hits, Hasse-interval MOV ratio, per-stream P-192/P-384 ranges) as a comment next to the curve constants. | [FND-089241](https://shrincs.review/findings/FND-089241/) · [FND-089313](https://shrincs.review/findings/FND-089313/) · [FND-089598](https://shrincs.review/findings/FND-089598/) · [FND-089702](https://shrincs.review/findings/FND-089702/) · [FND-089603](https://shrincs.review/findings/FND-089603/) |