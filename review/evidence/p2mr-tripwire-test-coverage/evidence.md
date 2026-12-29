# Recorded evidence — Cover hash type and annex tripwire spends and add missing mempool checks in test_tripwire

Question: Should test_tripwire trip the Tripwire with a hash type byte and an annex, and run testmempoolaccept on every spend it mines?

## FND-294302 — No P2MR test trips the Tripwire with a hash type byte or an annex

- Severity: **informational** · Reviews: 3
- Full record: [FND-294302](https://shrincs.review/findings/FND-294302/)

test_tripwire trips the Tripwire with one spend, which has a 132-byte SIGHASH_DEFAULT signature and no annex. No test uses a hash type byte or an annex there, and no test spends any ECC leaf with an annex. The node's trigger rule reads only the spent scriptPubKey, so this is a test gap.

### What is happening

This concerns the node's P2MR tests, not SHRINCS itself. In test/functional/feature_p2mr.py, one spend trips the Tripwire (line 590). It has a 132-byte signature with no hash type byte, and no annex (line 573). No test trips the Tripwire with a hash type byte or an annex. No test spends any leaf of the ECC leaf version with an annex; the only annex case uses the PQC leaf version (line 313).

### Why it matters

The node's trigger rule is right as written: it compares only the spent output's script (src/validation.cpp, lines 2628-2636). The annex code that both leaf versions share is tested through the PQC leaf version. The gap matters if the trigger changes, or if the ECC leaf version gets an annex rule of its own. In a model of the rules, the inputs these tests use do not reveal a changed version that misses such a spend.

## FND-299299 — Three spends in test_tripwire skip the mempool check promised by feature_p2mr.py

- Severity: **informational** · Reviews: 3
- Full record: [FND-299299](https://shrincs.review/findings/FND-299299/)

feature_p2mr.py says every spend gets a mempool check and a block check. In test_tripwire, the two spends in the tripping block and the fresh plain SHRINCS spend in the next block go straight to mine. The mempool checks use other inputs or a different signature.

### What is happening

This concerns the P2MR functional test. In test_tripwire, both transactions in the block that trips the Tripwire go straight to mine. So does a fresh SHRINCS spend in the next block. The test checks a bad signature on the first Tripwire output, then mines a different signature without asking the mempool about it.

### Why it matters

The test could pass even if node 0 refused the valid Tripwire spend in its mempool. A reader relying on the introduction would expect that refusal to fail the test.
