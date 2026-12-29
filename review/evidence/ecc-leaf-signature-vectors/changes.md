# Changes and sources — Extend 0xc4 ECC-leaf vectors for opcodes, hash types, off-curve keys and multisig

The 0xc4 tests use only OP_CHECKSIG with one-byte signatures, only hash type 0x00 on the 66- and 98-byte keys, and only on-curve keys. Add ECC-leaf cases for each of these gaps and regenerate the script vectors.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr.py` | Add 0xc4 leaves and cases for a 32-byte key with CHECKSIGVERIFY, CHECKSIGADD, empty, 520- and 521-byte signatures. | [FND-090590](https://shrincs.review/findings/FND-090590/) |
| `test/functional/feature_p2mr.py` | Add 66- and 98-byte ECC keys whose P-521 X is 3 (in range, off the curve) and expect the P-521 signature error. | [FND-176254](https://shrincs.review/findings/FND-176254/) |
| `test/functional/feature_p2mr.py` | Add undefined hash types 0x04 and 0x80 for both ECC key sizes and 0x80 for a SHRINCS key, expecting the hash type error. | [FND-277708](https://shrincs.review/findings/FND-277708/) |
| `test/functional/feature_p2mr.py` | Add 0xc4 leaves with OP_CHECKMULTISIG and a bare OP_SUCCESS byte, marked ecc so the Tripwire test covers them too. | [FND-278263](https://shrincs.review/findings/FND-278263/) |