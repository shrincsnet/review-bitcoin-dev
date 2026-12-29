# Recorded evidence — Add vectors for control-block, leaf-version and mixed-input P2MR spends

Question: Do the tests reject a mismatched control block or leaf version, and do they accept a transaction mixing P2MR and BIP 341 inputs?

## FND-275535 — No test presents a non-empty control block for the shared 0xc2 leaf to the single-leaf output

- Severity: **informational** · Reviews: 3
- Full record: [FND-275535](https://shrincs.review/findings/FND-275535/)

The 40-leaf and depth-zero trees in feature_p2mr.py share the same 0xc2 leaf and tapleaf hash, while their output keys differ. No test presents the 40-leaf control block to the depth-zero output; a verifier accepting on hash equality before folding would pass all existing cases and accept it.

### What is happening

This is about the node's P2MR functional tests, not SHRINCS itself. The 40-leaf and depth-zero trees both contain the same 0xc2 script, so their tapleaf hash is identical, while the 40-leaf program is a Merkle root and the depth-zero program equals that hash. The interpreter folds the branch before comparing the root with the program. No test presents the 40-leaf control block to the depth-zero output: the depth-zero test spends only its one-byte control block, and other cases spend only the 40-leaf output. A verifier that accepted when the tapleaf hash equalled the program before folding the branch would pass every existing case and accept the 40-leaf leaf and 161-byte control block against the depth-zero output.

### Why it matters

Informational. The interpreter performs the fold correctly, so this is a test-coverage gap, not a runtime defect. A verifier that compares only the tapleaf hash on every spend fails the existing valid 40-leaf spends; the untested case is accepting on tapleaf-hash equality before folding while still folding otherwise.

## FND-273890 — make_cases mutates leaf version only toward ECC, leaving undefined-version mismatch untested

- Severity: **informational** · Reviews: 3
- Full record: [FND-273890](https://shrincs.review/findings/FND-273890/)

feature_p2mr.py has no ECC-to-PQC or PQC-to-undefined control-byte mutation. The sole swap (L472) goes PQC to ECC and the mempool masks it via the ECC 197-byte cap; undefined-version rows commit to 0xc6 with an empty stack. No test catches moving the root check after unknown-version success.

### What is happening

This is about the node's P2MR tests, not SHRINCS. Line 472 rebuilds a PQC spend with control byte 0xc5, so its 936-byte SHRINCS item meets the ECC 197-byte standardness cap (src/policy/policy.cpp, lines 335-339) and the mempool reports bad-witness-nonstandard before the root check. No case changes an ECC leaf to the PQC version or a PQC leaf to an undefined version. The undefined-version spends (feature_p2mr.py, lines 262-263 and 468-469) commit to 0xc6 and carry an empty stack; the vectors repeat these rows (src/test/data/p2mr_script_vectors.json, lines 1131-1136 and 1146-1153).

### Why it matters

Informational. The root comparison precedes the version branch (src/script/interpreter.cpp, lines 2265-2296), so the node is correct today. A wrong version that applied the 197-byte cap to undefined control bytes, or returned success for an undefined version before comparing the root, would pass every existing test, since no mismatched row uses a non-ECC control byte with a large item or an undefined version.

## FND-171016 — No node test spends a P2MR input and a BIP 341 input in the same transaction

- Severity: **informational** · Reviews: 3
- Full record: [FND-171016](https://shrincs.review/findings/FND-171016/)

feature_p2mr.py spend() builds one-input transactions (tx.vin=[CTxIn(outpoint)], L168-186) and p2mr_tests.cpp checks tx.vin[0] with one prevout (L37-47, 145-155). No pinned P2MR test combines a P2MR script-path input with a tapscript 0xc0 or P2TR input, leaving mixed-input sighash dispatch untested.

### What is happening

This finding is about the node test suite, not SHRINCS. No test in `test/functional/feature_p2mr.py` or `src/test/p2mr_tests.cpp` builds a transaction that spends a P2MR script-path input and a BIP 341 input together. `spend()` sets `tx.vin = [CTxIn(outpoint, nSequence=0xfffffffd)]` (lines 168-186), and `p2mr_tests.cpp` checks `tx.vin[0]` with one prevout (lines 37-47, 145-155). The only `0xc0` leaf in the functional test is a negative case (lines 262, 468); no real tapscript or taproot input is built.

### Why it matters

A regression in per-input signature-version dispatch or in the shared precomputation would pass the P2MR suite because every test transaction has one P2MR input. The node accepts P2MR spends alongside taproot and tapscript spends in the same transaction, and `ConnectBlock` shares one `PrecomputedTransactionData` across all inputs (`src/validation.cpp`, lines 2083-2137).
