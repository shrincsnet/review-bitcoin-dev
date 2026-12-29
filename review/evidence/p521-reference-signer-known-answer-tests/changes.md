# Changes and sources — Add known-answer, invalid-vector and decoder tests for the Python P-521 Schnorr reference

The Python reference (p521.py) can lose nonce hash width, key derivation width, msg binding, lift_x checks or verifier guards without any test failing. Add unit tests that pin exact outputs and run the invalid vectors.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/test_framework/crypto/p521.py` | Add a known-answer signature test, a nonce/message binding check, a full vector-file loop, direct lift_x checks and a key-width check to the P-521 unit tests. | [FND-183910](https://shrincs.review/findings/FND-183910/) · [FND-186637](https://shrincs.review/findings/FND-186637/) · [FND-186974](https://shrincs.review/findings/FND-186974/) · [FND-266006](https://shrincs.review/findings/FND-266006/) · [FND-266066](https://shrincs.review/findings/FND-266066/) · [FND-287698](https://shrincs.review/findings/FND-287698/) |