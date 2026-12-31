# Changes and sources — Test concurrent signing on one stateful SHRINCS key

ShrincsKey.sign reads and increments its counter without a lock and no test covers concurrent signing. Add a barrier-based two-thread test asserting a final count of 2 and distinct leaf indices, and add a lock if it fails.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/test_framework/p2mr.py` | Hold a lock while reading and incrementing the stateful signing counter so concurrent signers cannot reuse a leaf index. | [FND-369327](https://shrincs.review/findings/FND-369327/) |
| `test/functional/test_framework/p2mr_shrincs_key_concurrency_test.py` | Add a barrier-based test that signs two messages from two threads and asserts distinct leaf indices and a final counter of two. | [FND-369327](https://shrincs.review/findings/FND-369327/) |