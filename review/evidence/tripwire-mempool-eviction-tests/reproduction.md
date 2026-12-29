# Reproduction — Add tests for Tripwire mempool eviction and the ECC-leaf predicate

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/p2mr_tests.cpp`

## Cited source locations

- `doc/p2mr-pqc.md:206-210` (`The Tripwire: a reorganization removes the marker; when the Tripwire trips the mempool drops ECC-lea`) — FND-255097
- `src/validation.cpp:3133-3143` (`Chainstate::ConnectTip: Tripwire mempool sweep, gated only on the marker coin's height`) — FND-255097
- `test/functional/feature_p2mr.py:603` (`test_tripwire: the only assertion that the sweep removed a mempool entry (first trip)`) — FND-255097
- `test/functional/feature_p2mr.py:621-638` (`test_tripwire: restart, then invalidateblock / testmempoolaccept / reconsiderblock with an empty mem`) — FND-255097
- `src/test/p2mr_tests.cpp:289-309` (`may_spend_ecc_leaf one-input test`) — FND-173719
- `test/functional/feature_p2mr.py:168-186` (`FeatureP2MRTest.spend one-input construction`) — FND-173719
- `test/functional/feature_p2mr.py:560-638` (`test_tripwire single-input scenarios`) — FND-173719
- `src/validation.cpp:3129-3143` (`ConnectTip Tripwire candidate collection`) — FND-173719
- `src/script/p2mr.cpp:45-58` (`MaySpendP2MREccLeaf`) — FND-173719
- `src/validation.cpp:3133-3143` (`Chainstate::ConnectTip`) — FND-259869
- `test/functional/feature_p2mr.py:560-641` (`test_tripwire`) — FND-259869
- `src/script/p2mr.cpp:45-58` (`MaySpendP2MREccLeaf`) — FND-132894
- `src/script/p2mr.h:53-58` (`MaySpendP2MREccLeaf declaration and contract`) — FND-132894
- `src/script/interpreter.h:253-315` (`TAPROOT_LEAF_MASK, P2MR_CONTROL_BASE_SIZE, P2MR_LEAF_PQC, P2MR_LEAF_ECC`) — FND-132894
- `src/test/p2mr_tests.cpp:84-91` (`script_vectors ECC assertion branch`) — FND-132894
- `src/test/p2mr_tests.cpp:289-309` (`may_spend_ecc_leaf`) — FND-132894
- `test/functional/feature_p2mr.py:583-604` (`P2MRTest.test_tripwire mempool eviction check`) — FND-132894
- `src/validation.cpp:3133-3143` (`ConnectTip Tripwire mempool sweep`) — FND-132894
- `src/test/data/p2mr_script_vectors.json:1122-1137` (`Rows 140 and 141 (0xc0 and 0xc6 undefined leaf versions)`) — FND-132894
- `src/script/interpreter.cpp:2169-2307` (`VerifyWitnessProgram`) — FND-132894
- `src/policy/policy.cpp:281-285` (`IsWitnessStandard Pay-to-Anchor check`) — FND-132894

## Suggested fix for FND-255097

In test_tripwire, after invalidating the tripping block, send the ECC-leaf spend with sendrawtransaction, check it is in the mempool, reconsider the block, and assert it has left the mempool and that a newly mined block does not contain it. Do this before the restart as well as after it.

## Suggested fix for FND-173719

Add a local-regtest case with 0xc4 and 0xc2 inputs in both orders and assert one removal. Also add two 0xc4 inputs: the mixed 0xc4/0xc2 transaction has only one qualifying input, so the two-ECC case is what distinguishes per-input insertion from per-transaction insertion.

## Suggested fix for FND-259869

Add a functional test with two competing branches. The first holds pending ECC-leaf spends and a descendant. The second is heavier and contains the tripping block. After the switch, assert that those spends and the descendant are gone and that spends from the old branch are refused.

## Suggested fix for FND-132894

Add negative assertions to may_spend_ecc_leaf for a 33-byte P2WPKH public key (0x02 or 0x03), a Taproot tapscript control block (0xc0 or 0xc1), and another leaf version (0xc7), and keep a standard non-P2MR spend in the mempool during test_tripwire.
