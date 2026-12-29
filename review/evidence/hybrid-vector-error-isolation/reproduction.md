# Reproduction — Add hybrid vectors that isolate each failing signature component

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `contrib/p2mr/gen_hybrid_secp256k1_vectors.py`
- `test/functional/feature_p2mr.py`

## Cited source locations

- `src/script/interpreter.cpp:1962-1975` (`GenericTransactionSignatureChecker::CheckP2MRSignature hybrid part checks`) — FND-182516
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:143-268` (`invalid hybrid vector rows 4-7`) — FND-182516
- `src/test/p2mr_tests.cpp:138-143` (`hybrid_secp256k1_vectors error assertion`) — FND-182516
- `src/script/interpreter.cpp:1915-1976` (`GenericTransactionSignatureChecker::CheckP2MRSignature`) — FND-238149
- `test/functional/feature_p2mr.py:332-386` (`P2MRTest.make_cases (0x03 and 0x07 hybrid cases)`) — FND-238149
- `src/test/data/p2mr_script_vectors.json:202-561` (`0x03 hybrid P-521 failure rows (indices 25, 29, 33, 69)`) — FND-238149
- `src/test/p2mr_tests.cpp:61-105` (`script_vectors`) — FND-238149
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:1` — FND-166081
- `src/script/interpreter.cpp:1955-1975` — FND-166081
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json` — FND-274770
- `contrib/p2mr/gen_hybrid_secp256k1_vectors.py:89-134` — FND-274770
- `src/test/p2mr_tests.cpp:144-167` — FND-274770
- `doc/p2mr-pqc.md:41-75` — FND-274770
- `test/functional/feature_p2mr.py:263-469` — FND-274770

## Suggested fix for FND-182516

Add one 0x07 hybrid row with both the P-521 and SHRINCS parts invalid, for example `p521_msg` = bare sighash and `shrincs_msg` = sighash||p521_sig. The pinned code returns `Invalid P-521 Schnorr signature`; a SHRINCS-first port returns `Invalid SHRINCS signature`.

## Suggested fix for FND-238149

Add a 0x03 case in feature_p2mr.py signing the P-521 part with another key while signing the chained message with the leaf's valid SHRINCS key, expecting the P-521 error, and regenerate p2mr_script_vectors.json.

## Suggested fix for FND-166081

Add a 0x07 vector with valid P-521 and SHRINCS signatures but a secp256k1 signature that does not verify, expecting the secp256k1 error. A case with a valid secp256k1 signature corrupted in one byte would pin the boundary from the other side.

## Suggested fix for FND-274770

One invalid vector whose witness carries the 0xc4 control block while its signature commits to the 0xc2 leaf hash. The generator already recomputes a signature message from other parameters for its key-version-0 row, so the same door takes a different leaf.
