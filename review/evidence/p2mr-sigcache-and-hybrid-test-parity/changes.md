# Changes and sources — Tighten P2MR signature cache, hybrid vector and unknown-key signature tests

Make the hybrid vector test compare the script error as well as the boolean result. Add a three-state (uncached, store=true, store=false) equivalence test for SHRINCS and P-521 verification. Add vectors for unknown 0xc2 keys with 1-byte 0x00 and 0x99 signatures.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p2mr_tests.cpp` | Assert that the result and script error agree and match the vector in the cached hybrid loop, and add a check of each vector with an empty cache and store=false, with store=true, and with store=false against the filled cache. | [FND-139163](https://shrincs.review/findings/FND-139163/) · [FND-163401](https://shrincs.review/findings/FND-163401/) |