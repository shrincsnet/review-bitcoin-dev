# Changes and sources — Fill P2MR script vector gaps for key types, weight, depth, hash type and signature size

The 152 existing vectors miss several boundaries that an independent implementation could get wrong while still passing. Add the missing rows, and regenerate the file from feature_p2mr.py, using hash_type=0 for 0xc2 hash-type-0 cases.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr.py` | Sign the SHRINCS, hybrid and hybrid secp256k1 hash-type-0 cases over the hash type 0 message instead of patching the trailing byte of a hash type 0x01 signature, so only the hash type ban can reject them. | [FND-141663](https://shrincs.review/findings/FND-141663/) |