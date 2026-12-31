# Reproduction — Extend P2MR tests: multi-input Tripwire, post-Tripwire flags, CHECKSIGADD counters, empty hybrid3 slot

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/p2mr_tests.cpp`

## Cited source locations

- `src/test/p2mr_tests.cpp:289-309` (`may_spend_ecc_leaf`) — FND-354071
- `src/test/p2mr_tests.cpp:78-94` (`script_vectors`) — FND-354073
- `src/test/p2mr_tests.cpp:141-147` (`hybrid_secp256k1_vectors`) — FND-354073
- `test/functional/feature_p2mr.py:223-264` — FND-333526
- `test/functional/feature_p2mr.py:384-395` — FND-333526
- `test/functional/feature_p2mr.py:451-453` — FND-333526
- `src/script/interpreter.cpp:379-382` — FND-333526
- `src/script/interpreter.cpp:510-514` — FND-333526
- `src/script/interpreter.cpp:545-545` — FND-333526
- `src/script/interpreter.cpp:1198-1217` — FND-333526
- `src/script/interpreter.cpp:1339-1342` — FND-333526
- `src/script/interpreter.cpp:2278-2292` — FND-333526
- `doc/p2mr-pqc.md:71-75` — FND-333526
- `src/policy/policy.h:104-125` — FND-333526
- `src/validation.cpp:2269-2313` — FND-333526
- `src/test/data/p2mr_script_vectors.json:1-1218` — FND-333526
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:1-269` — FND-333526
- `src/test/p2mr_tests.cpp:56-95` — FND-333526
- `src/test/p2mr_tests.cpp:139-146` — FND-333526
- `test/functional/feature_taproot.py:1018-1035` — FND-333526
- `test/functional/feature_taproot.py:1072-1076` — FND-333526
- `test/functional/feature_p2mr.py:227-230` (`pqc_hybrid3_2of3 key and opcode order`) — FND-347919
- `test/functional/feature_p2mr.py:279-290` (`SHRINCS, hybrid and hybrid3 signing helpers`) — FND-347919
- `test/functional/feature_p2mr.py:384-386` (`All pqc_hybrid3_2of3 cases`) — FND-347919
- `src/script/interpreter.cpp:414-440` (`EvalChecksigP2MR empty-signature path`) — FND-347919
- `src/script/interpreter.cpp:1198-1216` (`OP_CHECKSIGADD adds zero for an empty signature`) — FND-347919
- `src/test/data/p2mr_script_vectors.json:538-561` (`Serialized pqc_hybrid3_2of3 rows 67-69`) — FND-347919

## Suggested fix for FND-354071

Add multi-input test cases to `may_spend_ecc_leaf` in `src/test/p2mr_tests.cpp` covering `vin[0]` = legacy empty witness, `vin[0]` = non-P2MR witness (`len % 32 == 0`), and `vin[0]` = P2MR PQC (`0xc2`) paired with `vin[1]` = P2MR ECC (`0xc4`), asserting `MaySpendP2MREccLeaf` returns `true` in all three cases.

## Suggested fix for FND-354073

Add `ScriptResult` assertions for `STANDARD_SCRIPT_VERIFY_FLAGS | SCRIPT_VERIFY_P2MR | SCRIPT_VERIFY_P2MR_ECC_DISABLED` to both `script_vectors` (`src/test/p2mr_tests.cpp:78-94`) and `hybrid_secp256k1_vectors` (`L141-147`), checking exact error precedence for all 152 + 8 vectors (including the 12 rows where `standard_error != error`).

## Suggested fix for FND-333526

Add a 0xc2 and a 0xc4 leaf of the form <key> OP_CHECKSIGADD <expected> OP_NUMEQUAL, with witnesses supplying a minimal negative number, a non-minimal number and a five-byte number, plus invalid-signature versions that assert the script-number error before the signature error; add matching spend cases and script vectors.

## Suggested fix for FND-347919

Add a valid case whose initial signature items are hybrid, empty and SHRINCS. Stack order then gives SHRINCS a valid signature, hybrid3 an empty signature and hybrid a valid signature, producing two successes.
