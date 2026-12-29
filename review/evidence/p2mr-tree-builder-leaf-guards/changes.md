# Changes and sources — Reject malformed leaf lists and tuples in the P2MR test tree builders

p2mr_construct and taproot_tree_helper accept zero or one leaf and tuples with more than three elements. They then silently use version 0xc0 and can commit an undefined or anyone-can-spend leaf. Add guards and document the rules.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/test_framework/p2mr.py` | p2mr_construct now rejects empty and single-leaf trees and leaf tuples that are not three elements long, warns when no 0xc2 leaf exists, documents the rules, and has unit tests for each case; the Tripwire helper opts out of the warning. | [FND-237629](https://shrincs.review/findings/FND-237629/) · [FND-270822](https://shrincs.review/findings/FND-270822/) |
| `test/functional/feature_p2mr.py` | The deliberate depth-zero test tree now opts out of the single-leaf rule explicitly. | [FND-237629](https://shrincs.review/findings/FND-237629/) |