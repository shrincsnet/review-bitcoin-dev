# Recorded evidence — Add hybrid vectors that isolate each failing signature component

Question: Should hybrid P2MR vectors include rows where only one component fails, and rows that pin the error order when several fail?

## FND-182516 — No hybrid vector row fails both the P-521 and SHRINCS parts, leaving their error order unpinned

- Severity: **informational** · Reviews: 3
- Full record: [FND-182516](https://shrincs.review/findings/FND-182516/)

Of the 8 pinned hybrid rows, row 4 fails only P-521, row 5 only SHRINCS, and row 7 fails both secp256k1 and P-521 (pinning secp256k1 first); no row fails both P-521 and SHRINCS, so a port checking SHRINCS before P-521 matches all 8 error strings.

### What is happening

The eight pinned hybrid rows contain no case with both the P-521 and the SHRINCS part invalid. Row 4 fails only P-521 (its SHRINCS part signs the full chain), row 5 fails only SHRINCS (its P-521 part signs the correct P-521 message), and row 6 has no SHRINCS part. Row 7 is the only multi-fault row: both its secp256k1 and P-521 messages use the key_version-0 sighash `d61242...`, not the verifier's key_version-6 sighash `ba665c...`, so both parts fail and the expected secp256k1 error pins secp256k1 before P-521. Consequently a port that verifies SHRINCS before P-521 returns the same error on all eight rows.

### Why it matters

This is an informational test-vector gap, not a correctness defect: every row's accept/reject outcome is the same under any part order. The reported ScriptError for a signature failing both P-521 and SHRINCS is unpinned, so a port swapping those two checks passes the pinned vectors. No consensus or policy behavior changes.

## FND-238149 — No 0x03 hybrid P2MR test or vector pairs an invalid P-521 signature with a valid SHRINCS signature

- Severity: **informational** · Reviews: 3
- Full record: [FND-238149](https://shrincs.review/findings/FND-238149/)

In bitcoin-dev, all four 0x03 hybrid vectors expecting a P-521 error also fail SHRINCS verification, unlike 0x07 and 98-byte ECC hybrid tests. Any verifier checking boolean consensus outcomes on all 152 script vectors passes even if it skips P-521 verification on 0x03 keys.

### What is happening

This concerns the SHRINCSNET node's P2MR tests and exported script vectors, not the SHRINCS signature scheme. In test/functional/feature_p2mr.py (lines 332 to 345 and 384 to 386) and src/test/data/p2mr_script_vectors.json (152 rows), no 0x03 test pairs an invalid P-521 signature with a valid SHRINCS signature covering that invalid P-521 signature. The four 0x03 rows expecting a P-521 error (rows 25, 29, 33, and 69) all fail SHRINCS verification too; by contrast, the 0x07 and 98-byte ECC hybrid sections each include a "P-521 signature of another key" case that isolates the P-521 check.

### Why it matters

Yes, as a test-coverage gap. The node's own interpreter enforces both checks, and its unit test compares exact error strings. However, any external implementation checking consensus accept or reject verdicts across all 152 script vectors passes every row even if it skips P-521 verification entirely for 0x03 keys and verifies only SHRINCS.

## FND-166081 — 0x07 hybrid vectors never fail on the secp256k1 component alone

- Severity: **informational** · Reviews: 3
- Full record: [FND-166081](https://shrincs.review/findings/FND-166081/)

Four 0x07 hybrid vectors: two valid, one invalid P-521, one invalid SHRINCS. None has valid P-521 and SHRINCS with an invalid secp256k1 signature, so a verifier skipping VerifySchnorrSignature for 0x07 keys would pass it. The only secp-failure vector is the 98-byte ECC leaf. Informational gap.

### What is happening

No 0x07 vector has valid P-521 and SHRINCS components with an invalid secp256k1 component. The verifier checks secp256k1, then P-521 over the sighash plus the secp256k1 signature, then SHRINCS over both. The existing 0x07 negatives fail at the P-521 and SHRINCS steps, so neither isolates secp256k1.

### Why it matters

Yes: a regression removing the secp256k1 verification for 0x07 keys would leave all eight vectors passing, so the all-components rule would be untested where three components coexist. The only secp256k1-failure vector belongs to the 98-byte ECC key leaf, a different path.

## FND-274770 — No hybrid secp256k1 vector spends a leaf hash of one leaf version under the other's control block

- Severity: **informational** · Reviews: 3
- Full record: [FND-274770](https://shrincs.review/findings/FND-274770/)

All eight hybrid secp256k1 vectors pair leaf version 0xc2 with control byte 0xc3 and 0xc4 with 0xc5; the four invalid rows vary only the signed message or key version, so no vector guards the leaf-version binding of the leaf hash.

### What is happening

This is about the node's test material, not SHRINCS itself. In src/test/data/p2mr_hybrid_secp256k1_vectors.json all eight vectors agree with themselves: the four 0xc2 rows carry control byte 0xc3, the four 0xc4 rows carry 0xc5. The four invalid rows vary only the message a component signs, or the key version. No row carries a leaf hash of one leaf version together with the other's control block.

### Why it matters

Not for correctness here. src/script/interpreter.cpp takes the leaf version from the control block when it recomputes the leaf hash, so a mismatch is rejected. What is absent is a guard: were that derivation ever changed to read the leaf version from the key, every vector in this file would still pass, because none disagree.
