# Changes and sources — Commit to the full public key in the P2MR signature message

CheckP2MRSignature currently commits only to key_version, so leading signature parts can be reused across two same-type hybrid keys that share leading component keys. The fix replaces key_version with the full public key in the message extension, matching the spec text, and adds tests for the cross-key reuse case.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Documents that the signature message commits only to the key type and warns against sharing component keys between same-type hybrid keys in one leaf. | [FND-358100](https://shrincs.review/findings/FND-358100/) |