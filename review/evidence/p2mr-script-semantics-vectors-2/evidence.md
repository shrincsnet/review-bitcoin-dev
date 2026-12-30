# Recorded evidence — Add P2MR vectors for unbalanced conditionals, 0x50-leading stack items, small-integer keys and large CHECKSIGADD counters

Question: Should the P2MR test matrix include unbalanced OP_IF/ELSE/ENDIF leaves, a stack element beginning with 0x50, small-integer opcodes as keys, and a 0x7fffffff OP_CHECKSIGADD counter?

## FND-331634 — P2MR tests never put an unbalanced conditional in either leaf version

- Severity: **informational** · Reviews: 2
- Full record: [FND-331634](https://shrincs.review/findings/FND-331634/)

feature_p2mr.py builds all 40 make_tree leaves and the 152 script and 8 hybrid vectors without any conditional opcode. An interpreter skipping the end-of-script or stray-branch balance check only for leaf versions 0xc2 and 0xc4 would pass every pinned test while accepting an unclosed OP_IF.

### What is happening

This concerns the node's P2MR tests, not the SHRINCS scheme. test/functional/feature_p2mr.py, lines 223-264, builds all 40 make_tree leaves without OP_IF, OP_NOTIF, OP_ELSE or OP_ENDIF, and the file does not import them. The 152 script vectors and 8 hybrid vectors also contain no conditional opcode, so no pinned P2MR test checks that an unclosed OP_IF or an unmatched OP_ELSE or OP_ENDIF fails.

### Why it matters

An interpreter that skipped the end-of-script balance check, or treated stray OP_ELSE or OP_ENDIF as no-ops, only for the 0xc2 or 0xc4 leaf versions would pass every pinned P2MR test. It would accept a leaf such as OP_1 OP_IF OP_TRUE, which leaves one stack item and an unclosed condition, while the pinned node rejects it with SCRIPT_ERR_UNBALANCED_CONDITIONAL.

## FND-332029 — P2MR tests omit a 0x50-leading stack element below the script

- Severity: **informational** · Reviews: 2
- Full record: [FND-332029](https://shrincs.review/findings/FND-332029/)

At d8b78453, none of the 169 stack elements below the script and control block in 152 P2MR matrix vectors, nor the eight in the hybrid vectors, starts with 0x50. A parser that also drops such elements passes all 160 vectors but rejects a valid OP_DROP OP_TRUE spend.

### What is happening

This is about the SHRINCSNET node's P2MR tests, not the SHRINCS signature scheme. No functional matrix case deliberately supplies a stack element beginning with 0x50 below the script and control block. The 152 matrix vectors contain 169 such elements, none with that prefix; the eight hybrid vectors add eight more, also without it.

### Why it matters

An implementation that retains the trailing-annex rule but also discards 0x50-leading lower elements receives identical stacks for all 160 vectors. On the existing OP_DROP OP_TRUE leaf, a witness carrying one-byte 0x50, the script, and the control block is valid because OP_DROP consumes that element. Discarding it instead makes OP_DROP fail, so the checked-in tests cannot distinguish the two behaviors.

## FND-332178 — P2MR functional tree never puts a small-integer opcode key before OP_CHECKSIG

- Severity: **informational** · Reviews: 3
- Full record: [FND-332178](https://shrincs.review/findings/FND-332178/)

Answer to ASK-032689: yes, omitted. make_tree (feature_p2mr.py L211-266) has no leaf where OP_1..OP_16 or OP_1NEGATE supplies the 1-byte public key to OP_CHECKSIG in a 0xc2 leaf, although GetP2MRKeyType (interpreter.cpp L395-412) classifies them malformed (0x01/0x03/0x07) or unknown.

### What is happening

This is about the functional test tree, not the consensus code. No leaf
in that tree (test/functional/feature_p2mr.py, lines 211-266) ever puts
a small-integer opcode in the public-key position before the signature
check, so that classification is untested there.

### Why it matters

Only a little: an implementation that classified keys by the push opcode
instead of the popped bytes would pass this suite while disagreeing on
these leaves. The consensus code itself reads the popped bytes.

## FND-332410 — make_tree omits a 0x7fffffff OP_CHECKSIGADD leaf whose result is 5 bytes

- Severity: **informational** · Reviews: 2
- Full record: [FND-332410](https://shrincs.review/findings/FND-332410/)

Three OP_CHECKSIGADD leaves in feature_p2mr.py all start with OP_CHECKSIG, so their counters stay in 0..2. No pinned P2MR leaf or vector uses 0x7fffffff, leaving the 5-byte 2147483648 result untested in both 0xc2 and 0xc4.

### What is happening

This concerns one implementation's test suite, not the scheme itself. test/functional/feature_p2mr.py, lines 227, 230 and 252, builds the only three make_tree leaves that contain OP_CHECKSIGADD; each starts with OP_CHECKSIG, so every counter is 0, 1 or 2. No P2MR leaf or vector supplies 0x7fffffff (the largest four-byte minimal CScriptNum), so the valid increment to the five-byte 2147483648 is never exercised in 0xc2 or 0xc4.

### Why it matters

An independent P2MR verifier that holds the counter in a 32-bit signed integer, or refuses a result wider than four bytes, passes every existing P2MR test while diverging from the required value or rejecting a valid spend. Overflow would encode 2147483648 as 00 00 00 80 80 instead of 00 00 00 80 00. Implementers get no vector pinning this boundary.
