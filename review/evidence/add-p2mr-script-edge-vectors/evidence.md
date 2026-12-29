# Recorded evidence — Add P2MR script edge-case vectors for multisig, success opcodes and 1-byte keys

Question: Should the P2MR functional tests and script vectors cover CHECKSIGADD with a failed third signature, unexecuted CHECKMULTISIG, a 0x50 leaf with a bad branch, and 1-byte 0xc2 keys?

## FND-273163 — No 2-of-3 case mixes two valid signatures with a third non-empty invalid one

- Severity: **informational** · Reviews: 3
- Full record: [FND-273163](https://shrincs.review/findings/FND-273163/)

feature_p2mr.py and p2mr_script_vectors.json have no 2-of-3 spend with two valid signatures and a third non-empty invalid signature: success rows leave a slot empty and wrong-key rows lack two valid signatures. A verdict-only verifier that adds 0 on a failed non-empty OP_CHECKSIGADD passes all rows.

### What is happening

This concerns the node's P2MR tests and script vectors, not the SHRINCS scheme. The three 2-of-3 leaves in test/functional/feature_p2mr.py have 11 rows in src/test/data/p2mr_script_vectors.json. Every success row has two valid signatures and one empty slot; the three-signature row fails only on the count; wrong-key rows fail before or without two valid signatures. No case pairs two valid signatures with a third non-empty invalid signature in an unneeded slot.

### Why it matters

A verifier that compares only accept/reject verdicts across the exported rows can turn a failed non-empty OP_CHECKSIGADD into zero and continue, accept a two-of-three witness with two valid signatures and one invalid signature, and pass every existing row. The node's functional test at line 386 checks the exact P-521 error for one failed non-empty check beside one valid and one empty slot, so the interpreter version already fails that assertion; verdict-only implementations do not.

## FND-275541 — P2MR tests never put OP_CHECKMULTISIG in an unexecuted branch

- Severity: **informational** · Reviews: 3
- Full record: [FND-275541](https://shrincs.review/findings/FND-275541/)

feature_p2mr.py L246 runs OP_CHECKMULTISIG straight-line and L412 expects its tapscript error, not a false-evaluation error; the 152 script vectors and 8 hybrid vectors have no conditional opcode, so no pinned leaf tests execution-only refusal.

### What is happening

This is about the node's P2MR tests, not the SHRINCS scheme. feature_p2mr.py, line 246, builds the only P2MR leaf with either multisig opcode, and line 412 runs it straight-line. The 152 script vectors contain one leaf with OP_CHECKMULTISIG, also executed, and none has OP_IF, OP_NOTIF, OP_ELSE or OP_ENDIF. No pinned test puts either multisig opcode in an unexecuted branch.

### Why it matters

An interpreter that rejected either opcode before the execution check, with the same tapscript error, would pass every pinned test. It would reject valid spends whose leaf script is OP_0 OP_IF OP_CHECKMULTISIG OP_ENDIF OP_1, which the pinned interpreter accepts. The pinned code is correct; execution-only refusal is unpinned against a plausible refactor.

## FND-275930 — No node test pairs the 0x50 success-opcode leaf with a failing Merkle branch

- Severity: **informational** · Reviews: 3
- Full record: [FND-275930](https://shrincs.review/findings/FND-275930/)

At shrincsnet/bitcoin-dev d8b78453, feature_p2mr.py and its 152 script vectors spend the single-byte 0x50 leaf only with a valid control block; all ten failing control/Merkle/script rows use a leaf without a success opcode. A verifier that scanned before checking the root would pass every test.

### What is happening

This is about the SHRINCSNET node's tests, not the SHRINCS scheme. No case presents the 0x50 script with a control block or Merkle branch whose computed root differs from the witness program. Every refusing control-block or Merkle case uses another leaf. The tests therefore cannot distinguish scanning for OP_SUCCESSx first from checking the root first.

### Why it matters

The document requires the root check before the script runs, and the interpreter does it at src/script/interpreter.cpp lines 2265-2268 before the scan at lines 2071-2087. A verifier that scanned an uncommitted script first would accept under consensus any output of this kind with a one-byte 0x50 script and an arbitrary branch, yet would pass every case and vector row: the ten rejecting rows in p2mr_script_vectors.json use a SHRINCS OP_CHECKSIG script, and the sole OP_SUCCESSx row, row 90, has a valid root.

## FND-142743 — P2MR tests and script vectors never exercise a 1-byte 0xc2 public key with empty pubkey_data

- Severity: **informational** · Reviews: 3
- Full record: [FND-142743](https://shrincs.review/findings/FND-142743/)

Both CHECKSIGMUX leaf-version-0xc2.mediawiki and bitcoin-dev EvalChecksigP2MR accept 1-byte unknown 0xc2 keys on non-empty signatures and reject 1-byte known keys, yet all 152 p2mr_script_vectors.json rows, feature_p2mr.py, and p2mr_tests.cpp only use 0-byte or >=33-byte 0xc2 keys.

### What is happening

No test in `test/functional/feature_p2mr.py`, `src/test/p2mr_tests.cpp`, `src/test/data/p2mr_script_vectors.json`, or `src/test/data/p2mr_hybrid_secp256k1_vectors.json` exercises a one-byte public key in a `0xc2` leaf. Every non-empty `0xc2` public key across all 152 script vectors is at least 33 bytes long.

### Why it matters

Only for regression and cross-implementation test coverage. The interpreter implements the rule correctly, and relay policy rejects unknown keys. However, `doc/p2mr-pqc.md` (lines 258–269) offers `p2mr_script_vectors.json` as consensus vectors for other implementations. Changing `EvalChecksigP2MR` from `pubkey.empty()` to `pubkey.size() < 2` would reject every one-byte unknown key yet still pass all existing unit, functional, and vector tests.
