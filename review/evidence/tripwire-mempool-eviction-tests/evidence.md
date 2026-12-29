# Recorded evidence — Add tests for Tripwire mempool eviction and the ECC-leaf predicate

Question: Do the tests prove the mempool drops exactly the ECC-leaf spends when the Tripwire trips again, including after a reorg and with mixed leaves?

## FND-255097 — No node test checks that the mempool drops an ECC-leaf spend accepted while the Tripwire was undone on re-trip

- Severity: **informational** · Reviews: 3
- Full record: [FND-255097](https://shrincs.review/findings/FND-255097/)

At d8b78453 feature_p2mr.py only asks testmempoolaccept after invalidating the tripping block, so no mempool entry exists when reconsiderblock trips it again. A once-per-process latch on the ConnectTip sweep passes feature_p2mr.py twice; a 12-line test extension fails on it and passes on the pin.

### What is happening

This is about the SHRINCSNET node's tests, not SHRINCS itself. After a reorganization undoes the trip, the node accepts ECC-leaf spends again; when the tripping block comes back, those spends must leave the mempool. No node test covers that. The reorganization step in feature_p2mr.py only asks testmempoolaccept, which adds nothing to the mempool, so the second trip runs with no such spend present. A node that drops these spends only the first time the Tripwire trips passes every node test.

### Why it matters

The pinned code drops the spend correctly today. Without a test, a change that runs the drop once, a reading an earlier reviewer took of this code, would leave a spend in the mempool that no later block may contain, and no test would fail.

## FND-173719 — No P2MR test submits a mixed 0xc4 and 0xc2 transaction

- Severity: **informational** · Reviews: 3
- Full record: [FND-173719](https://shrincs.review/findings/FND-173719/)

At the pinned node, the predicate unit test and every script vector use one input, while feature_p2mr.py builds each spend with one CTxIn. No test spends 0xc4 and 0xc2 leaves together during Tripwire eviction, leaving candidate deduplication unprotected.

### What is happening

This is about the SHRINCSNET node's tests, not the SHRINCS scheme itself. No pinned test submits one transaction spending both 0xc4 and 0xc2 inputs. The unit predicate test forces one input, every exported script vector has one input, and the functional spend helper always constructs a one-element input list.

### Why it matters

The current production code adds one candidate per mempool entry, but the mixed-input behavior has no regression test. A future change to candidate collection could alter duplicate handling without failing these tests. The gap is actionable even though no current consensus or relay defect was found.

## FND-259869 — No test moves a node onto a heavier Tripwire-tripped branch while ECC-leaf spends wait in its mempool

- Severity: **informational** · Reviews: 4
- Full record: [FND-259869](https://shrincs.review/findings/FND-259869/)

SHRINCSNET node: the only Tripwire chain test invalidates and reconsiders one block with an empty mempool; no test reorganizes onto a competing heavier tripped branch with pending ECC-leaf spends.

### What is happening

This is about the SHRINCSNET node, not the SHRINCS scheme. Its only test that reorganizes the chain after a trip invalidates and then reconsiders the very same tripping block, with an empty mempool. No test builds a second, heavier branch containing the tripping block while ECC-leaf spends wait in the mempool on the old branch.

### Why it matters

Only as test coverage. Reading the code, the sweep runs when each block connects, and spends returned from disconnected blocks are checked again with the ECC-disabled rule, so the case looks handled. Nothing guards that against later edits.

## FND-132894 — The may_spend_ecc_leaf test checks only 0xc3 as non-ECC, so a not-PQC check passes every test

- Severity: **informational** · Reviews: 3
- Full record: [FND-132894](https://shrincs.review/findings/FND-132894/)

This is about the SHRINCSNET node's tests. Across unit and functional tests, the only non-ECC byte reaching MaySpendP2MREccLeaf's leaf check is 0xc3. Changing == P2MR_LEAF_ECC to != P2MR_LEAF_PQC passes every test yet would evict standard P2WPKH and Taproot spends.

### What is happening

This is not about the SHRINCS signature scheme; it is about the SHRINCSNET node's tests. Across every unit and functional test reaching MaySpendP2MREccLeaf — may_spend_ecc_leaf (src/test/p2mr_tests.cpp, lines 289-309), script_vectors (lines 84-91), and test_tripwire (test/functional/feature_p2mr.py, lines 583-604) — the only non-ECC control byte reaching line 55 is 0xc3 (the PQC leaf version). Replacing equality with 0xc4 by inequality with 0xc2 passes every test.

### Why it matters

The node's code is right today. However, if a refactor rewrote line 55 as not-PQC, Tripwire eviction on a default-policy node would wrongly drop standard P2WPKH, Taproot script-path, and multi-item matching-length P2WSH spends and their unconfirmed children.
