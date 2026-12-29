# Changes and sources — Add multi-key vectors for wrong-key-type signatures and repeated keys

The 2-of-3 PQC leaves keep each signature at its own key type, and no leaf repeats a public key. Add cross-type placement cases and repeated-key CHECKSIGADD cases for 0xc2 and 0xc4 leaves.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p2mr_tests.cpp` | Adds a unit test showing that the same key, message and signature share one cache entry while a changed signature does not, so a cached valid check cannot accept a different signature of a repeated key. | [FND-275109](https://shrincs.review/findings/FND-275109/) |