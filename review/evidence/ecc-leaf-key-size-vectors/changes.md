# Changes and sources — Add 0xc4 ECC-leaf vectors for untested key sizes

Key sizes 1, 2, 50-65, 67-96, 115 and 147 are never tested on 0xc4 leaves. Adding them pins the unknown-size handling, including the validation-weight and upgradable-pubkey results, and guards the 66-byte check against widening. The vectors are generated from the functional test.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr.py` | Adds ECC-leaf key leaves and cases for 1, 2, 60, 65, 67, 80, 115 and 147-byte keys, with and without a signature, plus a two-check weight-exhaustion case for the 1- and 2-byte keys. | [FND-172822](https://shrincs.review/findings/FND-172822/) · [FND-179067](https://shrincs.review/findings/FND-179067/) · [FND-273550](https://shrincs.review/findings/FND-273550/) |