# Reproduction — Extend feature_p2mr.py with Tripwire rebuild and non-32-byte decodescript checks

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/p2mr_tests.cpp`

## Cited source locations

- `test/functional/feature_p2mr.py:146-155` (`set_test_params three nodes, enforcing args only on nodes 0 and 1`) — FND-356992
- `test/functional/feature_p2mr.py:590-598` (`tripping block mined, height asserted on live nodes 0 and 1`) — FND-356992
- `test/functional/feature_p2mr.py:621-642` (`only restart is node 0 same datadir, then reorg and non-enforcing node sync`) — FND-356992
- `test/functional/feature_p2mr.py:484-499` (`P2MRTest.test_before_activation`) — FND-375081
- `src/test/p2mr_tests.cpp:249-255` (`Solver WITNESS_UNKNOWN check`) — FND-375081

## Suggested fix for FND-356992

Add a check that a fresh enforcing node syncing the whole chain, and a restart with reindex, each report the same Tripwire height and refuse the same ECC leaf spend as the node that mined the tripping block.

## Suggested fix for FND-375081

Add post-activation `decodescript` assertions in the P2MR functional test for representative non-32-byte witness version 2 programs (such as 20-byte and 33-byte pushes), confirming that the RPC reports `witness_unknown` rather than `witness_v2_p2mr`.
