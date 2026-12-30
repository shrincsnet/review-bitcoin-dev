# Changes and sources — Verify exported secret-key derivations in hybrid secp256k1 vector test

The test reads only the five public keys in the hybrid vector JSON, so drift in the exported secrets and seed preimage goes unnoticed. Add checks that re-derive the documented relations.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p2mr_tests.cpp` | Derive the x-only public key from the exported secp256k1 secret key and compare it with the exported public key, so drift in that secret fails the test. | [FND-336737](https://shrincs.review/findings/FND-336737/) |