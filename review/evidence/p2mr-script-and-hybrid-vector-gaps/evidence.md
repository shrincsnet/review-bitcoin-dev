# Recorded evidence — Fill P2MR script and hybrid vector gaps (scriptSig, invalid keys, state counters, large leaf)

Question: Should the shared P2MR vectors and unit tests cover non-empty scriptSig rejection, invalid secp256k1 hybrid keys, distinct SHRINCS state counters, and 65536-byte leaf hashing?

## FND-338836 — Node P2MR tests never exercise the non-empty scriptSig rejection

- Severity: **informational** · Reviews: 3
- Full record: [FND-338836](https://shrincs.review/findings/FND-338836/)

Node block and mempool script paths pair SCRIPT_VERIFY_P2MR with SCRIPT_VERIFY_WITNESS and reject non-empty scriptSig at interpreter.cpp lines 2345-2348. No pinned P2MR test has a non-empty scriptSig or expects WITNESS_MALLEATED, so omitting the check for witness v2 passes all P2MR tests.

### What is happening

All node consensus and mempool script-check paths therefore pair P2MR with the witness flag. The existing tests never present a non-empty scriptSig on a P2MR spend: all 152 rows of src/test/data/p2mr_script_vectors.json and all 8 rows of src/test/data/p2mr_hybrid_secp256k1_vectors.json have an empty scriptSig, feature_p2mr.py never assigns one, and p2mr_tests.cpp never asserts the error. A verifier that skips this check only for witness version 2 passes every existing test while accepting a spend the node rejects.

### Why it matters

An independent verifier or a refactor that checks scriptSig only for witness versions 0 and 1 would pass the full P2MR test suite while accepting a P2MR output with a non-empty scriptSig. That changes an accept-or-reject decision the verifier's comment states is needed to prevent malleability.

## FND-334013 — Hybrid secp256k1 vectors for other implementations carry no invalid secp256k1 key

- Severity: **informational** · Reviews: 2
- Full record: [FND-334013](https://shrincs.review/findings/FND-334013/)

The shared hybrid vector file has 8 spends, all with one valid secp256k1 key; no vector rejects an invalid secp256k1 part in either hybrid key type.

### What is happening

This concerns the shared test vectors, not the signing scheme. All 8 vectors carry the same valid secp256k1 key. None rejects a spend whose secp256k1 part is invalid, in either key type.

### Why it matters

Another implementation may parse the x-only key itself. A parser that checks only the range, or only the curve, passes every shared vector while disagreeing on invalid keys.

## FND-334606 — No test verifies the distinct SHRINCS state counters in the hybrid vectors

- Severity: **informational** · Reviews: 2
- Full record: [FND-334606](https://shrincs.review/findings/FND-334606/)

The four PQC hybrid rows embed shrincs_state_ctr 0, 1, 2 and 3 and their signatures encode matching leaf heights, but no test reads the field. A generator resetting the counter per row or recording it after signing would still pass every test while misstating or reusing state.

### What is happening

This concerns the node's hybrid vector file and its unit test, not SHRINCS itself. The generator records shrincs_key.counter from one ShrincsKey before signing, so the four PQC rows carry counters 0, 1, 2 and 3, but src/test/p2mr_tests.cpp, lines 109-215, never reads shrincs_state_ctr and no other test does. A generator using a fresh key per row, or recording the counter after signing, would write duplicate or shifted counters while keeping every signature valid; every existing check would still pass.

### Why it matters

Informational. The committed counters are correct and distinct, and verification does not need the field. A later generator edit that reused a counter would go unnoticed: the file would show state reuse that the BIP text forbids for one key pair, and an implementer reproducing signatures from the published secret key at the published counter could get different signatures.

## FND-343791 — make_tree keeps every leaf under 65536 bytes, leaving 5-byte 0xfe TapLeaf hashing untested

- Severity: **informational** · Reviews: 2
- Full record: [FND-343791](https://shrincs.review/findings/FND-343791/)

All 40 make_tree leaves, all 152 p2mr_script_vectors.json rows, all 8 hybrid vectors, and compute_tapleaf stay at or below 6006 bytes. Because P2MR leaves >= 65536 bytes are valid under consensus and standard policy, 16-bit CompactSize encoders pass every P2MR test while diverging on TapLeaf hashes.

### What is happening

This finding is about the SHRINCSNET node's P2MR test suite, not the SHRINCS signature scheme itself. `make_tree` in `test/functional/feature_p2mr.py` (lines 223-264) keeps every leaf script at or below 6006 bytes, and all 152 exported script vectors, all 8 hybrid vectors, and `compute_tapleaf` stay within that bound. No P2MR test exercises a 65536-byte leaf script or the 5-byte `0xfe` CompactSize TapLeaf prefix.

### Why it matters

Yes, at informational severity for vector testing. The node itself uses its shared serializer cleanly, but an independent verifier that encodes TapLeaf script lengths with a 16-bit integer (omitting the `0xfe` branch) passes every P2MR test and vector while computing the wrong TapLeaf hash on valid standard scripts of 65536 bytes or more.
