# Changes and sources — Test that a non-activating node mines a garbage witness-v2 spend that activated nodes reject

Every block in the test is mined on node 0, so the anyone-can-spend behaviour on non-activating node 2 and the resulting refusal by nodes 0 and 1 is never tested. Add a scenario covering that split.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr.py` | Runs the existing test, then adds a scenario where non-activating node 2 mines a garbage witness-v2 spend that nodes 0 and 1 reject while node 2 keeps the block. | [FND-335810](https://shrincs.review/findings/FND-335810/) |