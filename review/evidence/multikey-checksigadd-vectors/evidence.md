# Recorded evidence — Add multi-key vectors for wrong-key-type signatures and repeated keys

Question: Do the tests cover signatures placed at the wrong key type and the same key repeated under OP_CHECKSIGADD and the signature cache?

## FND-273143 — P2MR 2 of 3 PQC leaf tests never place a signature at the other key type

- Severity: **informational** · Reviews: 4
- Full record: [FND-273143](https://shrincs.review/findings/FND-273143/)

The five 2 of 3 PQC leaf cases keep every non-empty signature at its own key type; line 395 swaps only the two type 0x01 SHRINCS signatures. No pinned case sends a type 0x03 signature to a type 0x01 key or a size-valid SHRINCS signature to the type 0x03 key, leaving both placements untested.

### What is happening

This is about the node's functional tests, not the scheme itself. In the five spends at lines 391-395, a type 0x03 signature appears only at the type 0x03 key and SHRINCS signatures only at type 0x01 keys; empty items cover the rest. Line 395 swaps the two type 0x01 signatures. No case sends type 0x03 to a type 0x01 key or SHRINCS to the type 0x03 key.

### Why it matters

Informational. The specification requires signature parts and key_version to match the key type. None of the five cases sends a valid signature of another type, so a verifier that accepted one would pass them; the tests of a type 0x03 key alone send SHRINCS-only signatures that fail the size check first.

## FND-275109 — No 0xc2 or 0xc4 leaf repeats a public key under OP_CHECKSIGADD and the signature cache

- Severity: **informational** · Reviews: 3
- Full record: [FND-275109](https://shrincs.review/findings/FND-275109/)

No test in feature_p2mr.py or p2mr_tests.cpp builds a 0xc2 or 0xc4 leaf with the same PQC or ECC public key twice, so no test checks two OP_CHECKSIGADD checks of one key and message with a valid signature followed by a different invalid one under the signature cache.

### What is happening

This is about the node's P2MR tests, not SHRINCS. No test in test/functional/feature_p2mr.py or src/test/p2mr_tests.cpp builds a 0xc2 or 0xc4 leaf that puts the same PQC or ECC public key on the stack twice. Every multi-key leaf in feature_p2mr.py (lines 227, 230, 249 and 252) and every multi-key row of its 152 script vectors uses distinct keys. The unit test's cache loop (src/test/p2mr_tests.cpp, lines 147-154) rechecks one single-key witness twice, not two checks in one script.

### Why it matters

No sentence names a repeated-key leaf specifically, but doc/p2mr-pqc.md lines 71-75 requires the same OP_CHECKSIGADD opcode and src/script/sigcache.h lines 42-45 requires a cached result to depend on the signature. A cache keyed only on key and message would let a valid first check mask a different invalid signature for the same key inside one script, and no existing test would fail.
