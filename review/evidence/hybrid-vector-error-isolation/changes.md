# Changes and sources — Add hybrid vectors that isolate each failing signature component

Current hybrid vectors never fail on secp256k1 alone, never fail on both P-521 and SHRINCS, never pair a bad P-521 with a good SHRINCS on 0x03, and never bind the leaf hash to the leaf version. A verifier that skips or reorders checks would still pass.

| File | Reason | Findings |
| --- | --- | --- |
| `contrib/p2mr/gen_hybrid_secp256k1_vectors.py` | Add 0x07 rows where only the secp256k1 part fails (wrong message, and one flipped bit of a valid signature) and a row where P-521 and SHRINCS both fail, expecting the P-521 error. | [FND-182516](https://shrincs.review/findings/FND-182516/) · [FND-166081](https://shrincs.review/findings/FND-166081/) |
| `test/functional/feature_p2mr.py` | Add a 0x03 hybrid case whose P-521 signature comes from another key while the SHRINCS signature is valid, expecting the P-521 error. | [FND-238149](https://shrincs.review/findings/FND-238149/) |