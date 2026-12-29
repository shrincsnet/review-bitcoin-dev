# Reproduction — Validate hash type bytes in P2MR signing helpers and pin key-helper behaviour with regression checks

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/test_framework/p2mr.py`
- `test/functional/test_framework/p2mr_selftest.py`

## Cited source locations

- `test/functional/test_framework/p2mr.py:134-176` — FND-276432
- `test/functional/test_framework/p2mr.py:77-95` — FND-276432
- `doc/p2mr-pqc.md:101-103` — FND-276432
- `doc/p2mr-pqc.md:147-154` — FND-276432
- `src/script/interpreter.cpp:1638-1644` — FND-276432
- `src/script/interpreter.cpp:1899-1913` — FND-276432
- `src/script/interpreter.cpp:1936-1949` — FND-276432
- `test/functional/feature_p2mr.py:279-297` — FND-276432
- `test/functional/feature_p2mr.py:321-324` — FND-276432
- `test/functional/feature_p2mr.py:414-456` — FND-276432
- `contrib/p2mr/demo.py:103-108` — FND-276432
- `test/functional/test_framework/p2mr.py:77-131` (`ShrincsKey, generate_secp256k1_key, sign_secp256k1 and the four public-key encoders`) — FND-318011
- `test/functional/test_framework/p2mr.py:98-107` (`generate_secp256k1_key and sign_secp256k1, the two helpers whose changed lines the suite does not no`) — FND-318011
- `contrib/p2mr/gen_hybrid_secp256k1_vectors.py:1-30` (`the generator and its claim that running it again writes the same file`) — FND-318011
- `src/test/p2mr_tests.cpp:106-118` (`the unit test that reads the committed vector file`) — FND-318011
- `test/functional/feature_p2mr.py:201-300` (`the keys, the tree and the case list of the pinned functional test`) — FND-318011
- `doc/p2mr-pqc.md:142-159` (`the ECC leaf version: the 98-byte key and the signature it takes`) — FND-318011
- `doc/p2mr-pqc.md:258-269` (`the two committed vector files, the generator said to write one deterministically and the dump that `) — FND-318011
- `doc/p2mr-pqc.md:79-91` (`the key types and the sizes they must have`) — FND-318011

## Suggested fix for FND-276432

Validate the hash type at the start of each helper, before signing or changing state. PQC helpers should refuse zero and values outside 0x01-0x03 and 0x81-0x83. ECC helpers should accept zero as the omitted default and refuse other values outside that set.

## Suggested fix for FND-318011

Two checks, both passing as the tree stands: regenerate the vector file with the shipped
generator and compare it with the committed one; and give the encoders that carry a size check
a key of a size the specification does not define.
