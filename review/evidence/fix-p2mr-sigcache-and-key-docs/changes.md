# Changes and sources — Correct comments describing cache entry layout and P2MR key example

The signature cache comments state a field order and message layout that the SHRINCS and P-521 entries do not use. A key-type example in interpreter.h gives the wrong type byte for a 49-byte key. The code is consistent, so only the comments change.

| File | Reason | Findings |
| --- | --- | --- |
| `src/script/sigcache.h` | Describe the real hash input order (public key, 8-byte little-endian message length, message, signature) for SHRINCS and P-521 cache entries instead of saying they work likewise. | [FND-181309](https://shrincs.review/findings/FND-181309/) |
| `src/script/sigcache.cpp` | State that the secp256k1 signature follows the signature message only when the key has a secp256k1 part, which is not the case for the SHRINCS+P-521 key type. | [FND-178807](https://shrincs.review/findings/FND-178807/) |