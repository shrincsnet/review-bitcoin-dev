# Changes and sources — Raise explicit errors for wrong component lengths in ecc_hybrid_secp256k1_pubkey

Under python -O the assert is removed and an empty P-521 part yields a 32-byte unknown ECC key. Replacing the assert with an explicit raise and adding a test for the guard fixes this.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/test_framework/p2mr.py` | Replace the length assert in ecc_hybrid_secp256k1_pubkey with an explicit ValueError so it holds under python -O, and add a unit test for the guard. | [FND-369383](https://shrincs.review/findings/FND-369383/) |