# Changes and sources — Add vectors rejecting SEC1-encoded P-521 public keys

A verifier that accepts SEC1 encodings would pass every current vector and unit test, because no row exercises those encodings. Add three invalid rows built from a known valid point, encoded as 0x02||X, 0x03||X and 0x04||X||Y. Assert that IsValidPubKey rejects all three.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/data/p521_schnorr_vectors.json` | Add three invalid rows that use the generator point as a 67-byte compressed (0x02, 0x03) or 133-byte uncompressed (0x04) SEC1 public key. | [FND-089458](https://shrincs.review/findings/FND-089458/) |
| `src/test/p521_tests.cpp` | Assert that IsValidPubKey accepts the 66-byte x-only generator key and rejects its three SEC1 encodings. | [FND-089458](https://shrincs.review/findings/FND-089458/) |