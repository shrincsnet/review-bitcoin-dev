# Recorded evidence — Test concurrent signing on one stateful SHRINCS key

Question: Should the test framework guard or verify ShrincsKey.sign so two concurrent signers never reuse a leaf index?

## FND-369327 — No test runs two signers on one stateful SHRINCS key; the test signer's counter is read and bumped unguarded

- Severity: **informational** · Reviews: 2
- Full record: [FND-369327](https://shrincs.review/findings/FND-369327/)

In the node's test framework, ShrincsKey.sign reads its counter and then increments it with no lock or barrier, and no pinned test runs two signers at once or checks leaf indices, so the question's barrier test does not exist.

### What is happening

This is about the SHRINCSNET node's test framework, not the SHRINCS specification. Nothing in the test code makes two signers contend for the same key at the same moment, so the read-then-increment step is never checked under concurrency. No test pauses between the read and the increment, forces two threads to sign different messages, or asserts the count and the leaf indices that result. The test the question describes does not exist.

### Why it matters

Only slightly. The test signer is documented as test-only and signs from one thread, so no failure is reachable today. It matters to someone who copies the wrapper as a model for a real signer: the unguarded sequence would reuse a one-time leaf under concurrent callers, and no test shows that.
