# Reproduction — Add P2MR script edge-case vectors for multisig, success opcodes and 1-byte keys

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/feature_p2mr.py`

## Cited source locations

- `doc/p2mr-pqc.md:90-130` — FND-273163
- `doc/p2mr-pqc.md:258-269` — FND-273163
- `src/script/interpreter.cpp:414-455` — FND-273163
- `src/script/interpreter.cpp:1173-1216` — FND-273163
- `src/script/interpreter.cpp:1891-1977` — FND-273163
- `test/functional/feature_p2mr.py:227-252` — FND-273163
- `test/functional/feature_p2mr.py:384-397` — FND-273163
- `test/functional/feature_p2mr.py:451-453` — FND-273163
- `src/test/data/p2mr_script_vectors.json:539-625` — FND-273163
- `src/test/data/p2mr_script_vectors.json:995-1017` — FND-273163
- `src/test/p2mr_tests.cpp:59-105` — FND-273163
- `doc/p2mr-pqc.md:68-75` — FND-275541
- `src/script/interpreter.cpp:375-380` — FND-275541
- `src/script/interpreter.cpp:571-598` — FND-275541
- `src/script/interpreter.cpp:1219-1222` — FND-275541
- `test/functional/feature_p2mr.py:101-102` — FND-275541
- `test/functional/feature_p2mr.py:196-199` — FND-275541
- `test/functional/feature_p2mr.py:223-264` — FND-275541
- `test/functional/feature_p2mr.py:246` — FND-275541
- `test/functional/feature_p2mr.py:412` — FND-275541
- `src/test/data/p2mr_script_vectors.json:714-721` — FND-275541
- `src/test/p2mr_tests.cpp:61-104` — FND-275541
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:1-269` — FND-275541
- `doc/p2mr-pqc.md:55-60` — FND-275930
- `doc/p2mr-pqc.md:71-73` — FND-275930
- `src/script/interpreter.cpp:2260-2283` — FND-275930
- `src/script/interpreter.cpp:2071-2087` — FND-275930
- `test/functional/feature_p2mr.py:247-247` — FND-275930
- `test/functional/feature_p2mr.py:413-413` — FND-275930
- `test/functional/feature_p2mr.py:471-480` — FND-275930
- `src/test/data/p2mr_script_vectors.json:722-729` — FND-275930
- `src/test/p2mr_tests.cpp:61-105` — FND-275930
- `leaf-version-0xc2.mediawiki:51-57` (`Public Key Format: flag || pubkey_data (possibly empty)`) — FND-142743
- `leaf-version-0xc2.mediawiki:67-101` (`OP_CHECKSIG, OP_CHECKSIGVERIFY, and OP_CHECKSIGADD reserved-flag auto-success`) — FND-142743
- `doc/p2mr-pqc.md:79-100` (`PQC leaf version (0xc2): known types, unknown public key types, empty key`) — FND-142743
- `doc/p2mr-pqc.md:258-269` (`Test vectors for other implementations`) — FND-142743
- `src/script/interpreter.cpp:395-455` (`GetP2MRKeyType and EvalChecksigP2MR`) — FND-142743
- `test/functional/feature_p2mr.py:223-243` (`make_tree PQC leaf scripts (all non-empty keys >= 33 bytes)`) — FND-142743
- `test/functional/feature_p2mr.py:381-407` (`PQC unknown, malformed, and empty key test cases`) — FND-142743
- `src/test/data/p2mr_script_vectors.json:514-537` (`rows 64-66: malformed 0x07 (146 B and 148 B) 0xc2 key vectors`) — FND-142743
- `src/test/data/p2mr_script_vectors.json:562-681` (`rows 70-72 and 78-84: unknown, 0x01/0x03 malformed, and empty 0xc2 key vectors`) — FND-142743
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:1-269` (`8 hybrid vectors (4x 147 B 0xc2 0x07, 4x 98 B 0xc4)`) — FND-142743
- `src/test/p2mr_tests.cpp:59-215` (`script_vectors and hybrid_secp256k1_vectors unit tests`) — FND-142743

## Suggested fix for FND-273163

Add a 2-of-3 case in test/functional/feature_p2mr.py with two valid signatures and a non-empty invalid third signature, expecting that signature's error, and regenerate the vector file.

## Suggested fix for FND-275541

Add a P2MR leaf script OP_0 OP_IF OP_CHECKMULTISIG OP_ENDIF OP_1 and a matching vector expecting success, plus an executed OP_1 branch expecting the tapscript multisig error, and the OP_CHECKMULTISIGVERIFY pair.

## Suggested fix for FND-275930

Add one case and vector spending pqc_op_success with a branch or leaf version that makes the computed root differ from the witness program, expecting the witness-program mismatch error under consensus and standard flags.

## Suggested fix for FND-142743

Add `0xc2` cases in `test/functional/feature_p2mr.py` and regenerate `src/test/data/p2mr_script_vectors.json` for a one-byte unknown key (such as `[0xff]`) with both non-empty and empty signatures, and for a one-byte known key (such as `[0x01]`).
