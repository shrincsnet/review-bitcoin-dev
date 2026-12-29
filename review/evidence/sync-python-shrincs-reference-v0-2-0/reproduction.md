# Reproduction — Sync Python SHRINCS test reference with spec v0.2.0 and C++ behavior

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/test_framework/p2mr.py`

## Cited source locations

- `test/functional/test_framework/crypto/shrincs.py:1563-1903` (`slh_dsa_sign, slh_dsa_verify, shrincs_keygen, shrincs_sf_leaf_select, shrincs_sign, shrincs_verify`) — FND-242509
- `src/test/data/shrincs_vectors.json:170-193` (`0-indexed vectors 21-23 (balanced depth 0 stateless vectors)`) — FND-242509
- `src/test/shrincs_tests.cpp:19-91` (`reference_vectors, malformed_input`) — FND-242509
- `test/functional/test_framework/p2mr.py:80-85` (`ShrincsKey.__init__`) — FND-242509
- `src/crypto/shrincs.cpp:335-380` (`shrincs::Verify`) — FND-242509
- `bip-XXXX.md:2313-2316` (`Caveats (depth-zero MUST NOT and InvalidFxmssStructure)`) — FND-242509
- `bip-XXXX/impl/shrincs.py:1713-1951` (`shrincs_keygen, shrincs_sf_leaf_select, shrincs_sign, shrincs_verify`) — FND-242509

## Suggested fix for FND-242509

Sync the test-framework Python reference to specification version 0.2.0 and replace the three balanced depth-zero vectors with non-zero-depth stateless vectors.
