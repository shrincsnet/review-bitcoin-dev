# Recorded evidence — Test P2MR activation boundaries at height N-1 and N

Question: Are the P2MR rule and mempool-policy boundaries pinned exactly at P2MRHeight - 1 and P2MRHeight?

## FND-268699 — No test mines a violating witness v2 spend at P2MRHeight - 1 and P2MRHeight

- Severity: **informational** · Reviews: 4
- Full record: [FND-268699](https://shrincs.review/findings/FND-268699/)

feature_p2mr.py mines its only accepted garbage witness v2 spend at height 112, not 119, and mines empty blocks at 119 and 120; rejections are tested from height 122. p2mr_tests.cpp only checks flag combinations without heights.

### What is happening

This is about the node's tests, not the signature scheme. No test in the cited files mines a block at P2MRHeight - 1 and a block at P2MRHeight that each contain a witness v2 spend violating the P2MR rules. test/functional/feature_p2mr.py, lines 484-498 mines its accepted garbage spend at height 112, not 119; lines 668-671 mine empty blocks at 119 and 120; lines 196-199 and 500-531 reject invalid spends at heights 122 and above. src/test/p2mr_tests.cpp, lines 78-93 checks flags without heights.

### Why it matters

The text requires witness v2 spendable in a block below activation and rejected at it. With no violating spend in block P2MRHeight - 1, an implementation enabling P2MR one block early passes every test: block 112 stays inactive, block 119 has only a coinbase, and line 671 still sees P2MR at block 120.

## FND-176330 — No functional test submits a valid 0xc2 SHRINCS spend at tip ACTIVATION_HEIGHT - 1

- Severity: **informational** · Reviews: 3
- Full record: [FND-176330](https://shrincs.review/findings/FND-176330/)

feature_p2mr.py steps from tip ACTIVATION_HEIGHT - 1, where getdeploymentinfo reports p2mr active, straight to ACTIVATION_HEIGHT before any testmempoolaccept call. No pinned functional test offers a valid 0xc2 SHRINCS spend at the -1 tip, so the one-block mempool refusal is unasserted.

### What is happening

No pinned functional test offers a valid 0xc2 SHRINCS spend to the mempool at tip 119. `run_test` mines to 119, asserts p2mr is active (L668-669), immediately mines block 120 (L670), then calls `test_cases` (L673), where the first `testmempoolaccept` for a valid case sits at L527. The earlier `test_before_activation` (L484-498) runs at height 110 and sends a garbage witness, testing the pre-deployment path instead. No other of 330 functional tests references P2MR activation.

### Why it matters

Coverage gap only, not a runtime defect. The prior policy record documents that the mempool refuses P2MR spends for one block before activation while the RPCs report P2MR active. Because the test steps over that tip height, neither the refusal nor a fix is detected: a regression accepting the spend at 119, or still refusing it after a fix, would pass every functional test.
