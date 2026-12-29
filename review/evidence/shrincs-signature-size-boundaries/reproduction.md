# Reproduction — Add SHRINCS signature size boundary cases for hybrid key types

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/feature_p2mr.py`

## Cited source locations

- `test/functional/feature_p2mr.py:306-345` — FND-273253
- `test/functional/feature_p2mr.py:369-373` — FND-273253
- `src/script/interpreter.cpp:1884-1943` — FND-273253
- `src/crypto/shrincs.h:24-31` — FND-273253
- `doc/p2mr-pqc.md:109-136` — FND-273253
- `src/test/data/p2mr_script_vectors.json:1-1218` — FND-273253
- `test/functional/feature_p2mr.py:306-386` — FND-273564
- `test/functional/feature_p2mr.py:322-326` — FND-273564
- `test/functional/feature_p2mr.py:371-373` — FND-273564
- `src/script/interpreter.cpp:1884-1888` — FND-273564
- `src/script/interpreter.cpp:1936-1943` — FND-273564
- `src/crypto/shrincs.h:23-31` — FND-273564
- `src/crypto/shrincs.cpp:345-365` — FND-273564
- `doc/p2mr-pqc.md:109-111` — FND-273564
- `doc/p2mr-pqc.md:132-136` — FND-273564
- `src/test/data/p2mr_script_vectors.json:1-1218` — FND-273564
- `src/test/data/shrincs_vectors.json:1-330` — FND-273564
- `test/functional/test_framework/crypto/shrincs.py:1679-1723` — FND-273564
- `test/functional/test_framework/crypto/shrincs.py:1786-1816` — FND-273564
- `bip-XXXX.md:82-88` — FND-273564
- `bip-XXXX.md:436-437` — FND-273564

## Suggested fix for FND-273253

Add two type 0x03 hybrid cases in feature_p2mr.py, modelled on the type 0x07 one byte too long and one byte too short cases: one inserts a byte before the hash type, the other removes a SHRINCS byte, each expecting the signature-size error, with matching script vectors.

## Suggested fix for FND-273564

Add per-type cases with a 4619-byte SHRINCS signature reaching the signature check and a 4620-byte one rejected with the size error, covering full signature lengths 4620 and 4621, 4752 and 4753, and 4816 and 4817 bytes.
