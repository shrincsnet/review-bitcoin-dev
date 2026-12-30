# Recorded evidence — Test mempool eviction of a pending second Tripwire spend

Question: Should test_tripwire put a valid spend of the second Tripwire output in the mempool before the tripping block and assert it is evicted?

## FND-343098 — test_tripwire does not keep a second Tripwire spend pending in the mempool before tripping

- Severity: **informational** · Reviews: 3
- Full record: [FND-343098](https://shrincs.review/findings/FND-343098/)

In feature_p2mr.py test_tripwire, before the tripping block only ordinary ECC and PQC spends enter the mempool; no valid spend of tripwires[1] is pending when tripwires[0] trips. Its post-trip check does not exercise the MaySpendP2MREccLeaf eviction sweep for a second Tripwire spend.

### What is happening

This finding is about the P2MR functional test, not SHRINCS itself. In test_tripwire, two Tripwire outputs are funded and a valid spend of the first is mined in the tripping block. Only ordinary ECC and PQC spends are submitted to the mempool beforehand. No valid spend of the second Tripwire output is pending when the first one trips; that second output is only checked after activation. Thus the pending-second-Tripwire-spend eviction path is not covered by any test in the tree.

### Why it matters

A regression in the Tripwire mempool sweep that ignored a 33-byte 0xc5 control block would leave a pending second Tripwire spend in the mempool without failing the test suite. The interpreter and sweep are correct now, but a checked-in test does not pin this case.
