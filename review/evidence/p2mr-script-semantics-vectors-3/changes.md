# Changes and sources — Add P2MR functional tests and vectors for multisig-verify, OP_SUCCESSx stack limit, and empty-signature hybrid keys

Three script-level behaviours currently pass all P2MR tests even if an implementation gets them wrong. Add functional cases and regenerate the stored vectors so that a wrong OP_CHECKMULTISIGVERIFY disable rule, a wrong stack-size/OP_SUCCESSx ordering, or unconditional validation of a bad hybrid key is caught.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr.py` | Import OP_CHECKMULTISIGVERIFY and add PQC and ECC leaves that use it, with a 0-of-0 stack case and a bare empty-stack case, each expecting the tapscript multisig error. | [FND-332934](https://shrincs.review/findings/FND-332934/) |
| `test/functional/feature_p2mr.py` | Spend the one-byte OP_SUCCESSx leaf with 1001 empty initial witness items, expecting consensus success and only the OP_SUCCESSx policy rejection. | [FND-333527](https://shrincs.review/findings/FND-333527/) |
| `test/functional/feature_p2mr.py` | Add leaves and cases that pair an invalid secp256k1 hybrid key with an empty signature, negated and in a two-of-three, for both leaf versions, expecting acceptance. | [FND-335231](https://shrincs.review/findings/FND-335231/) |