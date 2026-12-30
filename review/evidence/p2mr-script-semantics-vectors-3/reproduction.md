# Reproduction — Add P2MR functional tests and vectors for multisig-verify, OP_SUCCESSx stack limit, and empty-signature hybrid keys

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/feature_p2mr.py`

## Cited source locations

- `test/functional/feature_p2mr.py:55-72` (`script opcode imports (OP_CHECKMULTISIGVERIFY omitted)`) — FND-332934
- `test/functional/feature_p2mr.py:211-266` (`P2MRTest.make_tree (self.tree 40 leaves at L223-264 and self.single at L266)`) — FND-332934
- `test/functional/feature_p2mr.py:407-415` (`P2MRTest.make_cases (sole OP_CHECKMULTISIG case at L412)`) — FND-332934
- `src/script/interpreter.cpp:375-380` (`IsTapscriptLike`) — FND-332934
- `src/script/interpreter.cpp:1219-1228` (`EvalScript OP_CHECKMULTISIG / OP_CHECKMULTISIGVERIFY tapscript-like guard and stack check`) — FND-332934
- `doc/p2mr-pqc.md:71-75` (`BIP 342 tapscript rules for both P2MR leaf versions`) — FND-332934
- `src/test/p2mr_tests.cpp:61-105` (`p2mr_tests::script_vectors`) — FND-332934
- `src/test/p2mr_tests.cpp:109-215` (`p2mr_tests::hybrid_secp256k1_vectors`) — FND-332934
- `src/test/data/p2mr_script_vectors.json:714-721` (`row 89 OP_CHECKMULTISIG (sole multisig vector; no OP_CHECKMULTISIGVERIFY row)`) — FND-332934
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:1-269` (`8 hybrid secp256k1 vectors (no OP_CHECKMULTISIGVERIFY)`) — FND-332934
- `test/functional/feature_p2mr.py:243-247` — FND-333527
- `test/functional/feature_p2mr.py:407-413` — FND-333527
- `src/script/interpreter.cpp:2067-2106` — FND-333527
- `src/script/interpreter.cpp:2242-2291` — FND-333527
- `src/script/interpreter.cpp:375-386` — FND-333527
- `src/script/script.cpp:413-419` — FND-333527
- `doc/p2mr-pqc.md:71-75` — FND-333527
- `src/test/data/p2mr_script_vectors.json:690-729` — FND-333527
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:1-269` — FND-333527
- `src/test/p2mr_tests.cpp:61-104` — FND-333527
- `test/functional/feature_p2mr.py:216-221` — FND-335231
- `test/functional/feature_p2mr.py:227-234` — FND-335231
- `test/functional/feature_p2mr.py:378-386` — FND-335231
- `test/functional/feature_p2mr.py:448-453` — FND-335231
- `test/functional/feature_p2mr.py:520-531` — FND-335231
- `src/script/interpreter.cpp:394-442` — FND-335231
- `doc/p2mr-pqc.md:90-99` — FND-335231
- `doc/p2mr-pqc.md:118-122` — FND-335231
- `src/test/data/p2mr_script_vectors.json:491-515` — FND-335231
- `src/test/data/p2mr_script_vectors.json:971-995` — FND-335231
- `src/test/p2mr_tests.cpp:61-104` — FND-335231

## Suggested fix for FND-332934

Import `OP_CHECKMULTISIGVERIFY` in `test/functional/feature_p2mr.py`, add `0xc2` and `0xc4` leaves covering both a valid legacy 0-of-0 stack followed by `OP_TRUE` and a bare empty-stack spend, assert the tapscript multisig error, and regenerate `src/test/data/p2mr_script_vectors.json`.

## Suggested fix for FND-333527

Add a functional case and matching vector that spend the one-byte 0x50 leaf with 1001 empty initial witness items. Expect consensus success and the non-standard OP_SUCCESSx policy error under standard flags, so both the ordering and its flag dependence are recorded.

## Suggested fix for FND-335231

Add a case using the existing invalid-secp256k1 hybrid key with an empty signature followed by OP_NOT, expecting acceptance in the mempool and a block, and a two-of-three case with that key as one member. Regenerate the stored vectors.
