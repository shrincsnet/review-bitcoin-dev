# Reproduction — Test mempool eviction of a pending second Tripwire spend

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/p2mr_tests.cpp`

## Cited source locations

- `test/functional/feature_p2mr.py:560-614` (`test_tripwire: funds two Tripwire outputs; lines 584-590 build in_mempool/in_block/in_mempool_pqc/tr`) — FND-343098
- `src/validation.cpp:3128-3143` (`ConnectTip removeForBlock then marker-checked scan collecting MaySpendP2MREccLeaf entries and remove`) — FND-343098
- `src/script/p2mr.cpp:25-58` (`GetP2MRTripwireScript two identical ECC leaves (control 0xc5 + leaf hash, 33 bytes); MaySpendP2MREcc`) — FND-343098
- `src/test/p2mr_tests.cpp:289-309` (`may_spend_ecc_leaf unit test checks predicate control shapes only, not ConnectTip mempool eviction`) — FND-343098

## Suggested fix for FND-343098

Before mining the tripping block, submit a valid spend of the second Tripwire output to node 0's mempool and assert that it is absent after the block, while a PQC spend remains.
