# Changes and sources — Validate hash type bytes in P2MR signing helpers and pin key-helper behaviour with regression checks

The five signing helpers append any hash type, so undefined values such as 0x04 or 0x80 produce signatures the node rejects. Stateful SHRINCS signing consumes a leaf before that happens. Separately, many single-line changes to the key helpers pass all tests. Add validation and two regression checks.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/test_framework/p2mr.py` | Each of the five signing helpers now validates the hash type first (the PQC ones refuse 0, the ECC ones accept 0 as the omitted default), so bad values raise before any signing or counter change. | [FND-276432](https://shrincs.review/findings/FND-276432/) |
| `test/functional/test_framework/p2mr_selftest.py` | New unit test covering the accepted and rejected hash types and that the SHRINCS counter stays put when a call is refused. | [FND-276432](https://shrincs.review/findings/FND-276432/) |