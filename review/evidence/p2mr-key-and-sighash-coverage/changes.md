# Changes and sources — Add P-521 zero-X key and plain SIGHASH_SINGLE cases to the P2MR functional test

The functional tree never includes a valid P-521 key with X=0, so a verifier that wrongly rejects it would pass. Plain SIGHASH_SINGLE (0x03) is never exercised, only SINGLE|ANYONECANPAY. Adding these cases closes both gaps.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr.py` | Adds a P-521 key with x=0 to a PQC hybrid leaf and an ECC leaf, with the P-521 signature error asserted. | [FND-341178](https://shrincs.review/findings/FND-341178/) |
| `test/functional/feature_p2mr.py` | Adds a valid plain SIGHASH_SINGLE case for SHRINCS, hybrid, hybrid secp256k1, P-521 and P-521+secp256k1 keys. | [FND-347156](https://shrincs.review/findings/FND-347156/) |