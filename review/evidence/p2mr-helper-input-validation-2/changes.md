# Changes and sources — Replace assert-based length checks in P2MR test helpers with explicit errors

pqc_hybrid_secp256k1_pubkey uses assert for length checks, which python -O strips and then returns malformed keys. sign_secp256k1 does not check that msg is 32 bytes and can produce a signature that cannot verify. Both helpers should raise explicit errors, with small tests.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/test_framework/p2mr.py` | pqc_hybrid_secp256k1_pubkey now raises ValueError instead of using an assert that python -O strips. | [FND-333719](https://shrincs.review/findings/FND-333719/) |
| `test/functional/test_framework/p2mr.py` | sign_secp256k1 now rejects messages that are not exactly 32 bytes instead of signing them. | [FND-332358](https://shrincs.review/findings/FND-332358/) |
| `test/functional/test_framework/p2mr_helpers_validation_test.py` | New unit test checks wrong-length inputs (including 31- and 33-byte messages) raise, also under python -O. | [FND-333719](https://shrincs.review/findings/FND-333719/) · [FND-332358](https://shrincs.review/findings/FND-332358/) |