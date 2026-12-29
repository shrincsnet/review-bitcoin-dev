# Reproduction — Add vectors for control-block, leaf-version and mixed-input P2MR spends

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/p2mr_tests.cpp`

## Cited source locations

- `test/functional/feature_p2mr.py:223-266` — FND-275535
- `test/functional/feature_p2mr.py:540-558` — FND-275535
- `test/functional/test_framework/p2mr.py:55-67` — FND-275535
- `test/functional/test_framework/script.py:889-900` — FND-275535
- `src/script/interpreter.cpp:2125-2152` — FND-275535
- `src/script/interpreter.cpp:2258-2276` — FND-275535
- `doc/p2mr-pqc.md:46-59` — FND-275535
- `src/test/p2mr_tests.cpp:61-104` — FND-275535
- `src/test/p2mr_tests.cpp:275-308` — FND-275535
- `src/test/data/p2mr_script_vectors.json:1-1218` — FND-275535
- `test/functional/feature_p2mr.py:468-479` — FND-273890
- `test/functional/feature_p2mr.py:262-263` — FND-273890
- `test/functional/feature_p2mr.py:196-199` — FND-273890
- `src/policy/policy.cpp:321-340` — FND-273890
- `src/script/interpreter.cpp:2264-2296` — FND-273890
- `src/test/data/p2mr_script_vectors.json:1131-1153` — FND-273890
- `doc/p2mr-pqc.md:55-66` — FND-273890
- `doc/p2mr-pqc.md:214-217` — FND-273890
- `test/functional/feature_p2mr.py:159-186` (`fund() and spend(): P2MR spends carry one CTxIn (tx.vin = [CTxIn(outpoint)])`) — FND-171016
- `test/functional/feature_p2mr.py:560-642` (`test_tripwire: separate one-input spends mined in blocks, no second input`) — FND-171016
- `src/test/p2mr_tests.cpp:37-47` (`ScriptResult: txdata.Init with one prevout and VerifyScript on tx.vin[0]`) — FND-171016
- `src/test/p2mr_tests.cpp:145-156` (`hybrid_secp256k1_vectors cached loop: tx.vin[0] only`) — FND-171016
- `src/script/interpreter.cpp:1517-1567` (`PrecomputedTransactionData::Init: OP_1 and OP_2 34-byte spent outputs set uses_bip341_taproot`) — FND-171016
- `src/validation.cpp:2083-2137` (`CheckInputScripts: one PrecomputedTransactionData shared by all inputs of a transaction`) — FND-171016

## Suggested fix for FND-275535

Add a functional negative case and a script vector that present the 40-leaf control block for the shared 0xc2 leaf to the depth-zero output, and assert the witness-program mismatch.

## Suggested fix for FND-273890

Add a PQC spend with control byte 0xc7 and its large signature, expecting the root mismatch in mempool and block, plus the symmetric ECC-to-PQC case and matching vectors.

## Suggested fix for FND-171016

Add a functional or unit test transaction whose inputs include one P2MR script-path spend and one BIP 341 taproot key-path or tapscript `0xc0` spend, both valid, and check that it is accepted and the spent outputs disappear in one connected block. A tapscript and a taproot variant would cover both BIP 341 branches.
