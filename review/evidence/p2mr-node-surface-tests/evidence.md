# Recorded evidence — Add functional tests for P2MR package relay, P2P relay, weight, tx versions and decodescript

Question: Do the functional tests cover how the node itself handles P2MR spends: packages, P2P relay, block templates, reported size, tx versions and decodescript?

## FND-174312 — No pinned test submits a P2MR spend as a package through submitpackage or ProcessNewPackage

- Severity: **informational** · Reviews: 3
- Full record: [FND-174312](https://shrincs.review/findings/FND-174312/)

At PIN-R4-net-node (d8b78453) the package test surfaces (mempool_package_*.py, rpc_packages.py, txpackage_tests.cpp, fuzz package_eval.cpp and tx_pool.cpp) contain no P2MR or witness-v2 reference, and feature_p2mr.py submits every P2MR spend as a standalone transaction, never as a package.

### What is happening

No pinned test submits a package containing a P2MR spend. The four package
functional tests (`mempool_package_limits.py`, `mempool_package_rbf.py`,
`mempool_packages.py`, `rpc_packages.py`), the unit test `src/test/txpackage_tests.cpp`
(33 `ProcessNewPackage` calls) and the fuzz targets `package_eval.cpp` and
`tx_pool.cpp` contain no P2MR or witness-v2 term, and `package_eval` sets no P2MR
activation height. The per-transaction results and mempool membership of a P2MR
package, before or after the Tripwire, are therefore untested.

### Why it matters

Package members have their own policy and consensus script passes and per-member
ECC-disabled flag. A change to `AcceptPackage`, the flag wiring or the result map for
a mixed 0xc2/0xc4 package would not fail any test.

## FND-275118 — feature_p2mr.py never tests P2P mempool relay or CreateNewBlock selection for P2MR spends

- Severity: **informational** · Reviews: 3
- Full record: [FND-275118](https://shrincs.review/findings/FND-275118/)

In test/functional/feature_p2mr.py, all 32 standard-valid matrix spends only run testmempoolaccept on node 0 and are mined directly via generateblock. No scenario verifies P2P relay to node 1's mempool or CreateNewBlock template selection via generate for any P2MR spend.

### What is happening

This report concerns the node's functional test suite, not the SHRINCS specification. No scenario in `test/functional/feature_p2mr.py` lines 484 to 680 ever verifies that any standard PQC or ECC spend from the 152-case matrix—or any P2MR spend at all—is admitted via `sendrawtransaction`, relayed over P2P into node 1's mempool, and selected into a block template by `CreateNewBlock`. Every P2MR spend is mined explicitly via `generateblock`, and node 1's mempool is never queried.

### Why it matters

Because `testmempoolaccept` does not insert or relay transactions and `generateblock` bypasses mempool template transaction selection (`addChunks`), a relay, weight/sigop accounting, or miner-selection regression on large PQC witnesses (up to 5,974-byte signatures) would pass `feature_p2mr.py` undetected.

## FND-270997 — feature_p2mr.py never checks the node-reported vsize or weight of large-witness P2MR spends

- Severity: **informational** · Reviews: 3
- Full record: [FND-270997](https://shrincs.review/findings/FND-270997/)

At d8b78453 the two testmempoolaccept results (L527, L634) are read only for allowed; the only weight expression (L530) logs the local tx.get_weight sum without asserting it; there is no getmempoolentry call. No expected vsize or weight exists.

### What is happening

This concerns the node's functional test, not the signature scheme. feature_p2mr.py never reads these fields. Its two testmempoolaccept calls, lines 527 and 634, read only the allowed field. Its only weight expression, line 530, logs the sum of the local test transaction objects' get_weight values and asserts nothing; it does not use a node-reported value. It has no getmempoolentry call and no expected weight or vsize value.

### Why it matters

A transaction with a 5,778-byte SHRINCS signature or another P2MR witness can be accepted even if the node counts its witness bytes at the wrong scale or rounds vsize wrongly, because the fixed 20,000-satoshi fee stays above the relay floor and below the maximum fee rate. Fee estimation and relay decisions would then use the wrong size. Current code is correct.

## FND-274098 — P2MR functional tests build only transaction version 2; versions 1 and 3 are untested

- Severity: **informational** · Reviews: 3
- Full record: [FND-274098](https://shrincs.review/findings/FND-274098/)

feature_p2mr.py sets tx.version=2 in its only spend builder (line 171), and all 160 P2MR vector transactions use version 2. Consensus accepts P2MR spends at versions 1 and 3; relay accepts both, with TRUC limits on version 3. No functional test covers a version 1 or version 3 P2MR spend.

### What is happening

This concerns the node's P2MR functional tests, not SHRINCS itself. No functional test builds a P2MR spend at version 1 or 3. Consensus places no version restriction on a spend: the P2MR verification path at src/script/interpreter.cpp lines 2242-2299 never reads it. Relay accepts version 1 as standard and version 3 as standard subject to the TRUC checks called at src/validation.cpp lines 952-974 and 1486-1489. A verifier that hardcoded version 2 in the signature hash, or a policy gate that rejected version 1 or 3 P2MR spends, would pass every existing P2MR test.

### Why it matters

Informational. Wallets may build a P2MR spend in version 1 or 3 transactions, and the signature commits to that field, so the suite does not distinguish a correct implementation from one that ignores transaction version or applies the wrong policy gate.

## FND-274045 — P2MR decodescript test checks only type and bcrt1z prefix, not address or wrappers

- Severity: **informational** · Reviews: 3
- Full record: [FND-274045](https://shrincs.review/findings/FND-274045/)

At the pinned commit, feature_p2mr.py asserts only decodescript type witness_v2_p2mr and address startswith bcrt1z; it does not assert p2sh/segwit are absent or check the full address, so a malformed bcrt1z string passes.

### What is happening

This concerns the node's Python test, not the scheme. The test at lines 491-492 reads the decoded tree script and checks only that its type is witness_v2_p2mr and that its address begins bcrt1z. It never checks that p2sh and segwit are absent and never compares or validates the address text. Lines 564-566 validate the separate Tripwire address against the Tripwire script; line 565 compares that address with itself. A malformed string beginning bcrt1z passes line 492, and an added wrapper field passes both lines.

### Why it matters

A regression that adds wrapping fields for P2MR or corrupts the regtest address text while keeping the prefix would leave every current P2MR test passing, changing the decoded output callers receive.
