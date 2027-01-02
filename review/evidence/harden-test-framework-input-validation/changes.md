# Changes and sources — Add input validation to SHRINCS and P2MR signing helpers in the functional test framework

In shrincs.py, fxmss_node has no depth guard and can hit RecursionError. fxmss_sign does not bound tree depth or leaf index, so it can emit oversized or out-of-tree signatures. fxmss_pubkey_from_sig relies on bare asserts that are stripped under python -O. In p2mr.py, sign_ecc and sign_ecc_hybrid_secp256k1 test hash_type for truthiness, so None, empty values and False become SIGHASH_DEFAULT and True becomes SIGHASH_ALL. The fix adds explicit bounds and type checks that raise clear exceptions, plus unit tests for the failure cases.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/test_framework/p2mr.py` | Added a shared hash_type check (int only, no bool, 0..255) and an explicit non-zero comparison so invalid values can no longer silently become SIGHASH_DEFAULT or SIGHASH_ALL in the ECC signers. | [FND-388551](https://shrincs.review/findings/FND-388551/) |