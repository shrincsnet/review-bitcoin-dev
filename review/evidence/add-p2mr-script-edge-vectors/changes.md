# Changes and sources — Add P2MR script edge-case vectors for multisig, success opcodes and 1-byte keys

No current row distinguishes a verifier that adds 0 on a failed non-empty CHECKSIGADD, or one that scans for success opcodes before checking the Merkle root. None puts CHECKMULTISIG in an unexecuted branch or uses a 1-byte 0xc2 key. Add one case per gap to feature_p2mr.py and regenerate the vectors.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr.py` | Adds new leaves and cases: a 2-of-3 spend with a failing non-empty third signature, OP_CHECKMULTISIG(VERIFY) in skipped and executed branches, the 0x50 leaf with a changed Merkle branch, and 1-byte unknown and known 0xc2 keys. | [FND-273163](https://shrincs.review/findings/FND-273163/) · [FND-275541](https://shrincs.review/findings/FND-275541/) · [FND-275930](https://shrincs.review/findings/FND-275930/) · [FND-142743](https://shrincs.review/findings/FND-142743/) |