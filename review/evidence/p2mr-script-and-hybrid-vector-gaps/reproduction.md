# Reproduction — Fill P2MR script and hybrid vector gaps (scriptSig, invalid keys, state counters, large leaf)

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `contrib/p2mr/gen_hybrid_secp256k1_vectors.py`

## Cited source locations

- `src/script/interpreter.cpp:2242-2252` — FND-338836
- `src/script/interpreter.cpp:2339-2354` — FND-338836
- `src/script/interpreter.cpp:2385-2396` — FND-338836
- `src/script/interpreter.h:140-156` — FND-338836
- `src/policy/policy.h:104-131` — FND-338836
- `src/validation.cpp:2023-2031` — FND-338836
- `src/validation.cpp:432-445` — FND-338836
- `src/validation.cpp:1137-1150` — FND-338836
- `src/validation.cpp:1182-1189` — FND-338836
- `src/validation.cpp:2269-2312` — FND-338836
- `src/validation.cpp:2508-2527` — FND-338836
- `src/validation.cpp:2606-2625` — FND-338836
- `src/kernel/chainparams.cpp:123-126` — FND-338836
- `src/kernel/chainparams.cpp:255-257` — FND-338836
- `src/test/data/p2mr_script_vectors.json:1-1218` — FND-338836
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:1-269` — FND-338836
- `src/test/p2mr_tests.cpp:37-48` — FND-338836
- `src/test/p2mr_tests.cpp:78-93` — FND-338836
- `src/test/p2mr_tests.cpp:141-152` — FND-338836
- `test/functional/feature_p2mr.py:168-186` — FND-338836
- `contrib/p2mr/demo.py:131-138` — FND-338836
- `src/script/sign.cpp:817-817` — FND-338836
- `src/script/sign.cpp:848-849` — FND-338836
- `src/script/sign.cpp:866-866` — FND-338836
- `src/script/sign.cpp:1077-1077` — FND-338836
- `src/test/transaction_tests.cpp:1375-1393` — FND-338836
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:1-269` — FND-334013
- `doc/p2mr-pqc.md:258-266` — FND-334013
- `src/script/interpreter.cpp:1962-1966` — FND-334013
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:1-269` — FND-334606
- `contrib/p2mr/gen_hybrid_secp256k1_vectors.py:60-64` — FND-334606
- `contrib/p2mr/gen_hybrid_secp256k1_vectors.py:138-149` — FND-334606
- `src/test/p2mr_tests.cpp:109-215` — FND-334606
- `test/functional/test_framework/p2mr.py:77-95` — FND-334606
- `bip-XXXX.md:314-316` — FND-334606
- `bip-XXXX.md:2974-2998` — FND-334606
- `doc/p2mr-pqc.md:258-269` — FND-334606
- `test/functional/test_framework/crypto/shrincs.py:1810-1816` — FND-334606
- `test/functional/feature_p2mr.py:223-266` (`P2MRTest.make_tree`) — FND-343791
- `src/script/interpreter.cpp:541-569` (`EvalScriptImpl`) — FND-343791
- `src/script/interpreter.cpp:2108-2111` (`ComputeTapleafHash`) — FND-343791
- `src/policy/policy.cpp:324-341` (`IsWitnessStandard`) — FND-343791
- `src/policy/policy.h:38-38` (`MAX_STANDARD_TX_WEIGHT`) — FND-343791
- `src/test/p2mr_tests.cpp:61-105` (`script_vectors`) — FND-343791

## Suggested fix for FND-338836

Add a P2MR case that spends a valid P2MR output with a valid witness plus a non-empty scriptSig and expects SCRIPT_ERR_WITNESS_MALLEATED, as a row in src/test/data/p2mr_script_vectors.json and a matching functional case.

## Suggested fix for FND-334013

Add invalid-key vectors of both kinds, at or above the field prime and below it off the curve, for both the type 0x07 key and the 98-byte key, each expecting the secp256k1 hybrid error.

## Suggested fix for FND-334606

Add an assertion to the hybrid vector test that the four PQC rows have distinct shrincs_state_ctr values and that each value maps, under the published structure, to the leaf height carried in that row's SHRINCS signature.

## Suggested fix for FND-343791

Add a `compute_tapleaf` unit-test case (and a P2MR spend vector) with a valid 65536-byte `0xc2` leaf script (such as 65535 `OP_NOP` bytes plus `OP_TRUE`) pinning the `0xfe` CompactSize prefix.
