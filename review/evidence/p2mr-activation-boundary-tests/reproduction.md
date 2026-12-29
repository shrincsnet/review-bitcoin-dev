# Reproduction — Test P2MR activation boundaries at height N-1 and N

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/p2mr_tests.cpp`

## Cited source locations

- `test/functional/feature_p2mr.py:83-83` — FND-268699
- `test/functional/feature_p2mr.py:188-199` — FND-268699
- `test/functional/feature_p2mr.py:484-498` — FND-268699
- `test/functional/feature_p2mr.py:500-533` — FND-268699
- `test/functional/feature_p2mr.py:657-676` — FND-268699
- `src/test/p2mr_tests.cpp:78-105` — FND-268699
- `src/test/p2mr_tests.cpp:255-287` — FND-268699
- `src/test/transaction_tests.cpp:1375-1380` — FND-268699
- `src/validation.cpp:2307-2310` — FND-268699
- `src/validation.cpp:1138-1143` — FND-268699
- `src/rpc/blockchain.cpp:1331-1344` — FND-268699
- `doc/p2mr-pqc.md:219-225` — FND-268699
- `test/functional/feature_p2mr.py:657-676` (`run_test: generate to ACTIVATION_HEIGHT - 1, assert active, mine one more block, then test_cases`) — FND-176330
- `test/functional/feature_p2mr.py:484-498` (`test_before_activation: garbage-witness 0xc2 spend below activation`) — FND-176330
- `test/functional/feature_p2mr.py:500-531` (`test_cases: testmempoolaccept and sendrawtransaction for valid and nonstandard spends`) — FND-176330
- `src/validation.cpp:1130-1143` (`MemPoolAccept::PolicyScriptChecks: tip block flags intersect P2MR_SCRIPT_VERIFY_FLAGS`) — FND-176330
- `src/validation.cpp:2269-2312` (`GetBlockScriptFlags: SCRIPT_VERIFY_P2MR set only by DeploymentActiveAt on the block`) — FND-176330
- `src/policy/policy.h:143-143` (`P2MR_SCRIPT_VERIFY_FLAGS definition`) — FND-176330

## Suggested fix for FND-268699

Add a functional test that mines a violating witness v2 spend in block P2MRHeight - 1 and asserts acceptance, then in block P2MRHeight and asserts rejection with the expected script error; or add an equivalent height-based unit test.

## Suggested fix for FND-176330

After L668, build a standard valid 0xc2 SHRINCS spend, assert `testmempoolaccept` rejects it at tip 119, then mine one block and assert the same transaction is accepted at 120. That pins the activation boundary.
