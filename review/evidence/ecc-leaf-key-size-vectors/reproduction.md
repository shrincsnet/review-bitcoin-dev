# Reproduction — Add 0xc4 ECC-leaf vectors for untested key sizes

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/feature_p2mr.py`

## Cited source locations

- `src/script/interpreter.cpp:395-455` (`GetP2MRKeyType and EvalChecksigP2MR`) — FND-172822
- `src/script/interpreter.cpp:1891-1913` (`CheckP2MRSignature P2MR_ECC branch: L1902 size assertion and L1904 pubkey.first(p521::PUBKEY_SIZE)`) — FND-172822
- `src/script/interpreter.h:297-319` (`ECC leaf version size-is-type rules; P2MR_ECC_KEY_SIZE=66 and P2MR_ECC_KEY_HYBRID_SECP256K1_SIZE=98`) — FND-172822
- `src/crypto/p521.h:27-32` (`ELEMENT_SIZE=66, PUBKEY_SIZE=66, SIGNATURE_SIZE=132`) — FND-172822
- `src/crypto/p521.cpp:420-431` (`LiftX -> FeFromBytes reads the 66-byte X coordinate`) — FND-172822
- `src/crypto/p521.cpp:459-469` (`VerifySchnorr: size check, LiftX, TaggedChallenge`) — FND-172822
- `src/test/data/p2mr_script_vectors.json:1018-1073` (`0xc4 unknown-key rows 97, 99, 32 and 49 bytes (0-based indices 127, 128, 132, 133)`) — FND-172822
- `test/functional/feature_p2mr.py:248-264` (`ECC leaf definitions: 66, 98, 97, 99, 32, 49 and empty keys`) — FND-172822
- `test/functional/feature_p2mr.py:414-466` (`ECC cases, including the 97/99/32/49-byte unknown-key cases at L454-460`) — FND-172822
- `src/test/p2mr_tests.cpp:61-105` (`script_vectors replays all 152 rows under consensus and standard flags`) — FND-172822
- `src/test/p2mr_tests.cpp:109-215` (`hybrid_secp256k1_vectors: 8 rows, 98-byte ECC keys only`) — FND-172822
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:1-269` (`8 hybrid vectors: 4 PQC 147-byte keys and 4 ECC 98-byte keys`) — FND-172822
- `doc/p2mr-pqc.md:142-166` (`ECC leaf version table: 66 and 98 known, any other non-zero size unknown`) — FND-172822
- `doc/p2mr-pqc.md:258-269` (`Test vectors for other implementations: p2mr_script_vectors.json holds every spend of feature_p2mr.p`) — FND-172822
- `src/script/interpreter.cpp:395-412` (`GetP2MRKeyType`) — FND-179067
- `src/script/interpreter.cpp:422-452` (`EvalChecksigP2MR weight debit, empty-key check and UNKNOWN case`) — FND-179067
- `src/script/interpreter.cpp:2285-2291` (`P2MR ECC leaf branch and validation-weight initialisation`) — FND-179067
- `src/test/data/p2mr_script_vectors.json:1018-1081` (`ECC unknown-size and empty-key vector rows`) — FND-179067
- `test/functional/feature_p2mr.py:248-261` (`make_tree ECC key leaves`) — FND-179067
- `test/functional/feature_p2mr.py:454-461` (`Cases for unknown-size and empty ECC keys`) — FND-179067
- `src/test/p2mr_tests.cpp:61-105` (`script_vectors replay reader`) — FND-179067
- `doc/p2mr-pqc.md:144-151` (`ECC leaf key-size table and unknown-size rule`) — FND-179067
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:82-142` (`ECC 98-byte key vector rows`) — FND-179067
- `src/script/interpreter.cpp:398-401` — FND-273550
- `src/script/interpreter.cpp:443-452` — FND-273550
- `src/script/interpreter.h:297-316` — FND-273550
- `doc/p2mr-pqc.md:142-151` — FND-273550
- `doc/p2mr-pqc.md:212-217` — FND-273550
- `test/functional/feature_p2mr.py:248-261` — FND-273550
- `test/functional/feature_p2mr.py:454-461` — FND-273550
- `src/test/data/p2mr_script_vectors.json:1018-1073` — FND-273550
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:1-269` — FND-273550
- `src/test/p2mr_tests.cpp:61-105` — FND-273550

## Suggested fix for FND-172822

Add 0xc4 cases in `test/functional/feature_p2mr.py` and regenerate `src/test/data/p2mr_script_vectors.json` for 65- and 67-byte keys, and one length each in 50-65 and 67-96, with non-empty and empty signatures, alongside the 97- and 99-byte cases.

## Suggested fix for FND-179067

Add 0xc4 rows for 1- and 2-byte keys with the two-check script above, expecting a validation-weight error under consensus flags and an upgradable-pubkey error under standard flags; generate them from the functional test.

## Suggested fix for FND-273550

Add 115-byte and 147-byte key leaves to feature_p2mr.py with a one-byte non-empty signature, expecting block validity and the upgradable-pubkey policy error, and export them as script vectors.
