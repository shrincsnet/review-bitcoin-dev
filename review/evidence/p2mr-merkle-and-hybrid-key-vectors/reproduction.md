# Reproduction — Add Merkle high-bit mutation and two-distinct-P-521-key hybrid test cases

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/feature_p2mr.py`

## Cited source locations

- `test/functional/feature_p2mr.py:139-142` (`flip`) — FND-329909
- `test/functional/feature_p2mr.py:470-480` (`control-block and Merkle-branch cases`) — FND-329909
- `src/script/interpreter.cpp:2108-2153` (`ComputeTapleafHash; ComputeTapbranchHash; ComputeMerkleRootFromPath; ComputeP2MRMerkleRoot`) — FND-329909
- `src/script/interpreter.cpp:2258-2268` (`P2MR control parsing and witness-program equality`) — FND-329909
- `src/test/data/p2mr_script_vectors.json:1-1218` (`all 152 functional-spend rows`) — FND-329909
- `src/test/p2mr_tests.cpp:59-83` (`script_vectors provenance and consensus checks`) — FND-329909
- `test/functional/test_framework/p2mr.py:65-74` (`p2mr_control_block; p2mr_sighash`) — FND-329909
- `doc/p2mr-pqc.md:48-75` (`control block, Merkle-root equality and signature-message commitment`) — FND-329909
- `test/functional/test_framework/crypto/p521.py:112-156` (`sign_schnorr flip_p and flip_r; TestFrameworkP521.test_sign_verify`) — FND-329909
- `src/test/p521_tests.cpp:21-59` (`reference_vectors signature mutations; pubkey_validity top-byte check`) — FND-329909
- `src/test/data/p521_schnorr_vectors.json:254-322` (`signature byte 0 changed; negated secret key; odd-Y nonce point`) — FND-329909
- `test/functional/feature_p2mr.py:201-266` — FND-331073
- `test/functional/feature_p2mr.py:332-386` — FND-331073
- `src/test/data/p2mr_script_vectors.json:538-561` — FND-331073
- `doc/p2mr-pqc.md:71-122` — FND-331073
- `src/script/interpreter.cpp:1914-1976` — FND-331073
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:1-269` — FND-331073
- `src/test/p2mr_tests.cpp:55-135` — FND-331073
- `test/functional/test_framework/p2mr.py:110-131` — FND-331073

## Suggested fix for FND-329909

Add a negative case from the accepted stateful spend that changes control byte 134 from `0xc2` to `0xd2`, expecting `ERR_MISMATCH`. This is byte 5 of branch index 4. Keep the existing index-0 case; the two mutations test different positions.

## Suggested fix for FND-331073

Add a 0xc2 leaf whose two hybrid keys carry distinct P-521 keys, with one valid spend and one spend that swaps or alters one P-521 signature, and export the cases into the script vectors.
