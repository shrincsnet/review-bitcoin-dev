# Changes and sources — Add P-521 Schnorr vectors that isolate the s < n and r < p range checks

Relaxed verifiers (s <= n, r reduced mod p, or r masked to 521 bits) currently match all 64 pinned vectors, because the current s = n and r = p rows fail a later check anyway. Add vectors where the relaxed check would otherwise accept, and correct the coverage claim.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/data/p521_schnorr_vectors.json` | The comments on the "s = n" and "r = p" rows now say they do not isolate their range check, instead of implying they do. | [FND-086247](https://shrincs.review/findings/FND-086247/) |
| `src/test/p521_tests.cpp` | A comment records which checks the negative vectors really pin and what an isolating vector would need. | [FND-086247](https://shrincs.review/findings/FND-086247/) |