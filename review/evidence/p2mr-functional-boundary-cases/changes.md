# Changes and sources — Add leaf-version, counter-exhaustion and hybrid-size boundary cases to the P2MR functional test

The 40-leaf tree only uses 0xc0 and 0xc6 as undefined versions. The depth-5 SHRINCS key never reaches counter 31 or 32. The only hybrid key signs at 745 or 5910 bytes, so the 681-byte minimum is never tested. Add cases for each so the boundaries are pinned.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr.py` | Add leaves of version 0x00, 0x50 and 0xfe with matching valid, annex and Merkle-commitment-mismatch cases. | [FND-288057](https://shrincs.review/findings/FND-288057/) |
| `test/functional/feature_p2mr.py` | Spend the balanced SHRINCS key at counter 31 (stateful) and 32 (stateless fallback), restoring the counter afterwards, and assert which form was produced. | [FND-292767](https://shrincs.review/findings/FND-292767/) |
| `test/functional/feature_p2mr.py` | Add a hybrid key whose SHRINCS part signs at its first leaf, spent with the 681-byte minimum signature and rejected at 680 bytes. | [FND-294464](https://shrincs.review/findings/FND-294464/) |