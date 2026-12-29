# Changes and sources — Add input validation to P2MR test-framework key and script helpers

p2mr_tripwire_script and pqc_hybrid_pubkey skip the P-521 key length checks that their sibling helpers make. p2mr_tripwire_script also accepts an integer key, which becomes OP_1. p2mr_control_block emits an odd leaf version unchanged. Add the missing assertions so these cases fail loudly in tests.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/test_framework/p2mr.py` | p2mr_tripwire_script now requires a 66-byte bytes key, pqc_hybrid_pubkey checks the 48-byte SHRINCS and 66-byte P-521 key sizes, and p2mr_control_block and p2mr_sighash require an even leaf version. | [FND-270880](https://shrincs.review/findings/FND-270880/) · [FND-274659](https://shrincs.review/findings/FND-274659/) · [FND-279786](https://shrincs.review/findings/FND-279786/) · [FND-275096](https://shrincs.review/findings/FND-275096/) |
| `test/functional/test_framework/p2mr_helper_checks.py` | New standalone test showing that wrong-length keys, an integer key and an odd leaf version raise AssertionError. | [FND-270880](https://shrincs.review/findings/FND-270880/) · [FND-274659](https://shrincs.review/findings/FND-274659/) · [FND-279786](https://shrincs.review/findings/FND-279786/) · [FND-275096](https://shrincs.review/findings/FND-275096/) |