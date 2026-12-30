# Reproduction — Add P2MR vectors for unbalanced conditionals, 0x50-leading stack items, small-integer keys and large CHECKSIGADD counters

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/p2mr_tests.cpp`

## Cited source locations

- `test/functional/feature_p2mr.py:223-264` — FND-331634
- `doc/p2mr-pqc.md:71-75` — FND-331634
- `src/script/interpreter.cpp:375-380` — FND-331634
- `src/script/interpreter.cpp:751-765` — FND-331634
- `src/script/interpreter.cpp:1349-1350` — FND-331634
- `src/test/data/p2mr_script_vectors.json:1-1218` — FND-331634
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:1-269` — FND-331634
- `src/test/p2mr_tests.cpp:61-104` — FND-331634
- `test/functional/feature_p2mr.py:168-186` (`P2MRTest.spend`) — FND-332029
- `test/functional/feature_p2mr.py:223-264` (`P2MRTest.make_tree, including pqc_drop and pqc_op_success`) — FND-332029
- `src/test/data/p2mr_script_vectors.json:1-1218` (`152 serialized functional-matrix spends`) — FND-332029
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:1-269` (`Eight serialized hybrid spends`) — FND-332029
- `src/script/interpreter.cpp:2242-2291` (`VerifyWitnessProgram P2MR branch`) — FND-332029
- `src/script/interpreter.cpp:899-905` (`OP_DROP requires one stack element`) — FND-332029
- `src/script/interpreter.cpp:2067-2105` (`ExecuteWitnessScript copies the remaining span and runs the leaf`) — FND-332029
- `doc/p2mr-pqc.md:44-66` (`Spending witness layout and last-element annex rule`) — FND-332029
- `src/test/p2mr_tests.cpp:59-215` (`Matrix and hybrid vector consumers`) — FND-332029
- `test/functional/feature_p2mr.py:211-266` (`P2MRTest.make_tree`) — FND-332178
- `src/script/interpreter.cpp:395-412` (`GetP2MRKeyType`) — FND-332178
- `test/functional/feature_p2mr.py:223-264` — FND-332410
- `test/functional/feature_p2mr.py:384-395` — FND-332410
- `test/functional/feature_p2mr.py:451-453` — FND-332410
- `src/script/interpreter.cpp:1198-1217` — FND-332410
- `src/script/interpreter.cpp:375-380` — FND-332410
- `doc/p2mr-pqc.md:71-75` — FND-332410
- `src/test/data/p2mr_script_vectors.json:1-1218` — FND-332410
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:1-269` — FND-332410
- `src/test/p2mr_tests.cpp:59-105` — FND-332410

## Suggested fix for FND-331634

Add, in both leaf versions, a leaf with an unclosed OP_IF and one with a stray OP_ELSE or OP_ENDIF, each expecting SCRIPT_ERR_UNBALANCED_CONDITIONAL, plus matching vectors replayed by src/test/p2mr_tests.cpp.

## Suggested fix for FND-332029

Add a matrix case through pqc_drop whose stack function returns a one-byte 0x50 element, with no annex and success expected under both standardness and consensus. Regenerate the matrix vectors so the unit test also exercises retention of that element.

## Suggested fix for FND-332178

Add leaves with a small-integer opcode as the key before the signature
check, covering one malformed type byte and one unknown byte, with the
expected errors asserted.

## Suggested fix for FND-332410

Add a 0xc2 and a 0xc4 make_tree leaf whose witness supplies the counter, for example a signature, the four-byte push 0x7fffffff and a public key under OP_CHECKSIGADD, and compare the result with the five-byte 0x0000008000 with OP_EQUAL or check its size, then add matching spend cases and script vectors.
