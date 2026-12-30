# Changes and sources — Test mempool eviction of a pending second Tripwire spend

The current test never has a second Tripwire spend pending, so the eviction sweep in MaySpendP2MREccLeaf is not exercised. Add that pending spend and check it disappears after the block while a PQC spend remains.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p2mr_tests.cpp` | Adds a unit test checking that a spend with the control block shape of a Tripwire output (single node, ECC leaf version), alone or beside a PQC input, is flagged by the predicate that drives the mempool sweep after the Tripwire trips. | [FND-343098](https://shrincs.review/findings/FND-343098/) |