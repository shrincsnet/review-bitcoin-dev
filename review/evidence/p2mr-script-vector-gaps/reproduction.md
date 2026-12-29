# Reproduction — Fill P2MR script vector gaps for key types, weight, depth, hash type and signature size

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/feature_p2mr.py`

## Cited source locations

- `src/script/interpreter.cpp:414-455` (`EvalChecksigP2MR: 50-unit debit at L427 before GetP2MRKeyType at L435 and MALFORMED at L441-442`) — FND-164925
- `src/script/interpreter.cpp:2278-2284` (`0xc2 P2MR leaf validation weight initialized from witness stack size + 50`) — FND-164925
- `src/script/script_error.cpp:108-121` (`SCRIPT_ERR_TAPSCRIPT_VALIDATION_WEIGHT and SCRIPT_ERR_P2MR_PUBKEY_SIZE strings`) — FND-164925
- `test/functional/feature_p2mr.py:91-104` (`P2MR functional-test error string constants omit validation-weight error`) — FND-164925
- `src/script/interpreter.cpp:394-455` — FND-205059
- `test/functional/feature_p2mr.py:230-260` — FND-205059
- `test/functional/feature_p2mr.py:385-400` — FND-205059
- `src/test/data/p2mr_script_vectors.json:1-1` — FND-205059
- `src/script/interpreter.cpp:1936-1943` — FND-274725
- `doc/p2mr-pqc.md:101-103` — FND-274725
- `doc/p2mr-pqc.md:132-136` — FND-274725
- `src/test/p2mr_tests.cpp:61-105` — FND-274725
- `src/test/p2mr_tests.cpp:109-145` — FND-274725
- `src/test/data/p2mr_script_vectors.json:274-281` — FND-274725
- `src/test/data/p2mr_script_vectors.json:290-305` — FND-274725
- `src/test/data/p2mr_script_vectors.json:442-457` — FND-274725
- `src/test/data/p2mr_script_vectors.json:474-481` — FND-274725
- `contrib/p2mr/gen_hybrid_secp256k1_vectors.py:149-152` — FND-274725
- `src/test/data/p2mr_script_vectors.json:1178-1185` (`Merkle branch of 129 hashes vector (0-based row 147)`) — FND-140681
- `test/functional/feature_p2mr.py:471-481` (`make_cases control-block cases including depth-129 on L476`) — FND-140681
- `test/functional/feature_p2mr.py:500-505` (`test_cases shared self.tree funding`) — FND-140681
- `test/functional/feature_p2mr.py:196-199` (`check_invalid RPC error-string check`) — FND-140681
- `doc/p2mr-pqc.md:52-56` (`P2MR control block length 1 + 32m for 0 <= m <= 128`) — FND-140681
- `doc/p2mr-pqc.md:258-269` (`Test vectors for other implementations`) — FND-140681
- `src/script/interpreter.h:255-262` (`TAPROOT_CONTROL_MAX_SIZE vs P2MR_CONTROL_MAX_SIZE`) — FND-140681
- `src/script/interpreter.cpp:2125-2153` (`ComputeMerkleRootFromPath and ComputeP2MRMerkleRoot`) — FND-140681
- `src/script/interpreter.cpp:2258-2268` (`VerifyWitnessProgram P2MR control-block size and Merkle root check`) — FND-140681
- `src/test/p2mr_tests.cpp:61-84` (`script_vectors exact ScriptErrorString assertion`) — FND-140681
- `src/test/data/p2mr_script_vectors.json:114-121` (`SHRINCS, hash type 0 vector (0-based row 14)`) — FND-141663
- `src/test/data/p2mr_script_vectors.json:282-289` (`hybrid, hash type 0 vector (0-based row 35)`) — FND-141663
- `src/test/data/p2mr_script_vectors.json:482-489` (`hybrid secp256k1, hash type 0 vector (0-based row 60)`) — FND-141663
- `test/functional/feature_p2mr.py:279-301` (`make_cases signing helpers (0xc2 defaults to ALL, 0xc4 defaults to 0)`) — FND-141663
- `test/functional/feature_p2mr.py:323-377` (`0xc2 hash type 0 test cases`) — FND-141663
- `test/functional/feature_p2mr.py:423-445` (`0xc4 hash type 0 test cases (signed under hash_type=0)`) — FND-141663
- `src/script/interpreter.cpp:1640-1645` (`SignatureHashSchnorr accepting hash_type 0x00 and hashing hash_type`) — FND-141663
- `src/script/interpreter.cpp:1908-1944` (`GenericTransactionSignatureChecker::CheckP2MRSignature 0x00 checks`) — FND-141663
- `doc/p2mr-pqc.md:101-107` (`PQC leaf version mandatory non-zero hash type rule`) — FND-141663
- `doc/p2mr-pqc.md:258-269` (`Test vectors for other implementations`) — FND-141663
- `src/test/data/p2mr_script_vectors.json:1-1217` (`all 152 P2MR script vectors`) — FND-173711
- `src/test/p2mr_tests.cpp:59-105` (`script_vectors replay`) — FND-173711
- `src/script/interpreter.h:253-262` (`P2MR control-block size arithmetic`) — FND-173711
- `doc/p2mr-pqc.md:258-269` (`Test vectors for other implementations`) — FND-173711

## Suggested fix for FND-164925

Add the K=15 row expecting the weight error and the K=14 row expecting the
pubkey-size error to `p2mr_script_vectors.json` (or matching functional-test
cases). The pair fails if the debit moves below key classification.

## Suggested fix for FND-205059

Add unknown-type cases with first byte 0x00 and 0xff, each with an empty and a non-empty signature, to the functional test and the script vectors.

## Suggested fix for FND-274725

Add a 744-byte 0x07 script vector with a valid trailing hash type, expecting the signature-size error; the 745-byte valid row already exists.

## Suggested fix for FND-140681

Add a depth-129 negative vector funded to the true 129-step Merkle root of its leaf script and 129-node branch, with an otherwise valid spend, so only the 4,097-byte control-block cap rejects it.

## Suggested fix for FND-141663

In test/functional/feature_p2mr.py (lines 323, 345, and 377), pass hash_type=0 to shrincs(), hybrid(), and hybrid3() instead of rewriting the trailing byte of a 0x01 signature, and regenerate src/test/data/p2mr_script_vectors.json.

## Suggested fix for FND-173711

Add 0xc2 and 0xc4 rows at depths 0, 1 and 32, including successful commitments and mismatched or otherwise invalid controls where applicable. Record both consensus and standard results. Keep the existing depth-129 rejection row as the upper-bound control.
