# Reproduction — Add functional tests for P2MR package relay, P2P relay, weight, tx versions and decodescript

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/feature_p2mr.py`
- `test/functional/feature_p2mr_node_surface.py`

## Cited source locations

- `test/functional/feature_p2mr.py:520-530` (`test_cases valid-path single-tx testmempoolaccept call`) — FND-174312
- `src/rpc/mempool.cpp:1474-1482` (`submitpackage calls ProcessNewPackage`) — FND-174312
- `src/validation.cpp:1812-1838` (`ProcessNewPackage`) — FND-174312
- `test/functional/feature_p2mr.py:588-604` (`test_tripwire standalone resubmission after the Tripwire`) — FND-174312
- `test/functional/feature_p2mr.py:188-199` (`P2MRTest.mine (generateblock, sync_blocks) and P2MRTest.confirm (generate, sync_blocks)`) — FND-275118
- `test/functional/feature_p2mr.py:500-538` (`P2MRTest.test_cases (testmempoolaccept only, empty mempool assertion, mine via generateblock)`) — FND-275118
- `test/functional/feature_p2mr.py:583-642` (`P2MRTest.test_tripwire (only 3 sendrawtransaction P2MR spends, node-0-only mempool checks, mined by `) — FND-275118
- `src/node/miner.cpp:107-166` (`BlockAssembler::BlockAssembler (use_mempool gating m_mempool) and BlockAssembler::CreateNewBlock (ad`) — FND-275118
- `doc/p2mr-pqc.md:212-220` (`Standardness (relay policy for P2MR spends)`) — FND-275118
- `test/functional/feature_p2mr.py:500-534` — FND-270997
- `test/functional/feature_p2mr.py:626-635` — FND-270997
- `src/rpc/mempool.cpp:346-350` — FND-270997
- `src/rpc/mempool.cpp:440-452` — FND-270997
- `src/rpc/mempool.cpp:492-497` — FND-270997
- `src/rpc/mempool.cpp:580-583` — FND-270997
- `src/policy/policy.cpp:412-424` — FND-270997
- `src/test/p2mr_tests.cpp:61-215` — FND-270997
- `src/test/transaction_tests.cpp:923-937` — FND-270997
- `src/test/transaction_tests.cpp:1375-1379` — FND-270997
- `bip-XXXX.md:228-230` — FND-270997
- `test/functional/feature_p2mr.py:168-186` — FND-274098
- `test/functional/feature_p2mr.py:500-533` — FND-274098
- `src/policy/policy.h:159-163` — FND-274098
- `src/policy/policy.cpp:100-105` — FND-274098
- `src/script/interpreter.cpp:1646-1648` — FND-274098
- `src/script/interpreter.cpp:2016-2026` — FND-274098
- `src/script/interpreter.cpp:2242-2299` — FND-274098
- `src/validation.cpp:952-974` — FND-274098
- `src/validation.cpp:1486-1491` — FND-274098
- `src/test/transaction_tests.cpp:797-812` — FND-274098
- `src/test/data/p2mr_script_vectors.json:1-1218` — FND-274098
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:1-269` — FND-274098
- `src/test/p2mr_tests.cpp:59-155` — FND-274098
- `test/functional/feature_p2mr.py:491-492` — FND-274045
- `test/functional/feature_p2mr.py:564-566` — FND-274045
- `src/rpc/rawtransaction.cpp:490-494` — FND-274045
- `src/rpc/rawtransaction.cpp:524-542` — FND-274045
- `src/rpc/rawtransaction.cpp:556-604` — FND-274045
- `doc/p2mr-pqc.md:30-39` — FND-274045
- `src/addresstype.cpp:94-99` — FND-274045

## Suggested fix for FND-174312

Add a functional child-with-parents package test (a 0xc4 parent and a 0xc2 child)
through `submitpackage`, before and after the Tripwire, asserting per-transaction
results and mempool membership, plus a `ProcessNewPackage` unit case on a
P2MR-active regtest chain.

## Suggested fix for FND-275118

Send representative standard PQC (including a stateless SHRINCS spend) and ECC spends from `test_cases` to node 0 with `sendrawtransaction`, wait for P2P relay to node 1's mempool (`sync_mempools` on nodes 0 and 1), and mine them from the mempool with `self.confirm()` (`generate`), asserting both outputs are spent and both mempools empty.

## Suggested fix for FND-270997

Add assertions in feature_p2mr.py that compare testmempoolaccept and, after admission, getmempoolentry weight and vsize_bip141 for several witness sizes (a 132-byte P-521 signature, a stateful SHRINCS signature and the 5,778-byte stateless signature) with values computed as four times the non-witness bytes plus one per witness byte, rounded up to virtual size. Keep the transactions below the standard weight limit.

## Suggested fix for FND-274098

Add matrix cases that rebuild a valid P2MR spend as version 1 and as a standalone version 3 spend from a confirmed output, re-signing and asserting relay and block acceptance; add a version 3 child over 1,000 virtual bytes to pin the TRUC child rejection.

## Suggested fix for FND-274045

Assert that the decoded tree script has no p2sh and no segwit field, and compare its address with a written-out bech32m string or round-trip it through validateaddress back to the 34-byte script.
