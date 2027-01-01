# Changes and sources — Add missing test vectors for secp521r1 key G and leaf version 0xfe

The secp521r1 Schnorr vectors test only -G (secret key n-1) and never G (secret key 1), so a verifier with a same-X precomputation bug could pass every row. The P2MR node vectors also never reach leaf version 0xfe, the only reachable version where a one-byte encoding and a CompactSize encoding produce different Merkle roots.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | Comment-only note pointing at the existing test vectors that cover the public-key-equals-G branch; no behavior change. | [FND-373881](https://shrincs.review/findings/FND-373881/) |