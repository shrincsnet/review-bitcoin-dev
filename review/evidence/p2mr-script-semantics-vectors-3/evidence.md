# Recorded evidence — Add P2MR functional tests and vectors for multisig-verify, OP_SUCCESSx stack limit, and empty-signature hybrid keys

Question: Should feature_p2mr.py cover OP_CHECKMULTISIGVERIFY in tapscript leaves, OP_SUCCESSx with 1001 initial witness items, and an empty signature paired with an invalid secp256k1 hybrid key?

## FND-332934 — No P2MR test exercises OP_CHECKMULTISIGVERIFY in either PQC (0xc2) or ECC (0xc4) leaves

- Severity: **informational** · Reviews: 2
- Full record: [FND-332934](https://shrincs.review/findings/FND-332934/)

At PIN-R4-net-node, OP_CHECKMULTISIGVERIFY (0xaf) is never used in feature_p2mr.py or any P2MR JSON vector file. An implementation that disables OP_CHECKMULTISIG (0xae) in 0xc2/0xc4 leaves while leaving OP_CHECKMULTISIGVERIFY (0xaf) active passes every pinned P2MR test.

### What is happening

No P2MR functional test, unit test, or JSON script vector exercises `OP_CHECKMULTISIGVERIFY` (`0xaf`) in either `0xc2` or `0xc4`. The functional test never imports `OP_CHECKMULTISIGVERIFY`, defines only one `0xc2` leaf with `OP_CHECKMULTISIG` (`0xae`), and includes no `OP_CHECKMULTISIGVERIFY` leaf or spend case (with stack items or bare). Both JSON vector files contain zero occurrences of `0xaf`.

### Why it matters

The pinned interpreter shares one guard for both opcodes, so consensus behavior at this commit is unaffected. However, an independent implementation or refactor that disables `OP_CHECKMULTISIG` (`0xae`) while leaving `OP_CHECKMULTISIGVERIFY` (`0xaf`) active in `0xc2` or `0xc4` passes every pinned P2MR test while accepting three empty pushes followed by `OP_CHECKMULTISIGVERIFY` and `OP_TRUE`.

## FND-333527 — P2MR tests never pair OP_SUCCESSx with 1001 initial witness items

- Severity: **informational** · Reviews: 2
- Full record: [FND-333527](https://shrincs.review/findings/FND-333527/)

feature_p2mr.py spends the 0x50 OP_SUCCESSx leaf only with an empty stack and has no 1001-item case; no P2MR vector exceeds 3 initial items. A P2MR-specific 1001-item-first check would pass all P2MR tests but reject a valid spend.

### What is happening

This concerns the node's P2MR tests, not the signature scheme. The functional test builds the one-byte 0x50 leaf at line 247 and spends it only with an empty witness at line 413; it never supplies 1001 items. No row in the 152 script vectors or 8 hybrid vectors has more than three initial items, and the only success-opcode row is empty.

### Why it matters

A P2MR-specific verifier that applied the 1000-item limit before scanning for OP_SUCCESSx would pass every existing P2MR test while rejecting a valid 1001-item spend that the interpreter accepts under consensus. The P2MR suite therefore leaves the required precedence over the stack-count limit untested.

## FND-335231 — P2MR tests omit an empty signature with an invalid secp256k1 hybrid key

- Severity: **informational** · Reviews: 3
- Full record: [FND-335231](https://shrincs.review/findings/FND-335231/)

At bitcoin-dev d8b78453 the P2MR harness pairs bad-secp256k1 hybrid keys only with non-empty signatures. No case or stored vector uses one with an empty signature under OP_NOT or a two-of-three script, so a verifier validating the key unconditionally passes every test yet rejects a valid spend.

### What is happening

This concerns the functional test in test/functional/feature_p2mr.py, not the signature scheme. It builds 147-byte and 98-byte hybrid keys with a 0xff secp256k1 part (lines 216-221) but spends them only with non-empty signatures (lines 380 and 450). Empty-signature cases use valid keys (lines 378-379 and 448-449), including the negated script. Neither the file nor the 152 stored vectors pairs such a key with an empty signature, under OP_NOT or in a two-of-three script. The code checks type and length only and skips the signature check, so the check is false rather than the script failing (src/script/interpreter.cpp, lines 394-440).

### Why it matters

A verifier that validates the secp256k1 point before testing whether the signature is empty passes every existing test: it gives the same error for the non-empty invalid-key case and the same results for empty-signature cases with valid keys. It rejects a valid inverted check and a valid two-of-three spend, so the tests cannot distinguish the two.
