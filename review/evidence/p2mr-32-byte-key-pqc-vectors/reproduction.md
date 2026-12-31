# Reproduction — Add 32-byte key test vectors to the P2MR post-quantum leaf tests

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/feature_p2mr.py`

## Cited source locations

- `test/functional/feature_p2mr.py:223-264` — FND-337245
- `test/functional/feature_p2mr.py:378-405` — FND-337245
- `test/functional/feature_p2mr.py:454-461` — FND-337245
- `src/script/interpreter.cpp:388-455` — FND-337245
- `src/script/interpreter.cpp:457-495` — FND-337245
- `src/script/interpreter.h:288-319` — FND-337245
- `doc/p2mr-pqc.md:71-105` — FND-337245
- `src/policy/policy.h:118-131` — FND-337245
- `src/test/data/p2mr_script_vectors.json:563-651` — FND-337245
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:1-269` — FND-337245
- `src/test/p2mr_tests.cpp:59-105` — FND-337245
- `src/test/p2mr_tests.cpp:107-185` — FND-337245

## Suggested fix for FND-337245

Add 32-byte leaves to the post-quantum tests and vectors: 32 zero bytes should be a consensus-valid, standardness-rejected unknown key with a non-empty signature and false with an empty one; a key starting 0x01 should fail as wrong size; optionally a valid x-only secp256k1 key with a BIP 340 signature should get the same unknown-key result.
