# Reproduction — Add multi-key vectors for wrong-key-type signatures and repeated keys

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/p2mr_tests.cpp`

## Cited source locations

- `test/functional/feature_p2mr.py:201-215` — FND-273143
- `test/functional/feature_p2mr.py:227` — FND-273143
- `test/functional/feature_p2mr.py:279-283` — FND-273143
- `test/functional/feature_p2mr.py:384-395` — FND-273143
- `test/functional/feature_p2mr.py:316-343` — FND-273143
- `doc/p2mr-pqc.md:79-117` — FND-273143
- `doc/p2mr-pqc.md:132-136` — FND-273143
- `src/script/interpreter.cpp:1885-1888` — FND-273143
- `src/script/interpreter.cpp:1917-1976` — FND-273143
- `test/functional/test_framework/p2mr.py:110-143` — FND-273143
- `src/test/data/p2mr_script_vectors.json:586-625` — FND-273143
- `src/test/p2mr_tests.cpp:61-107` — FND-273143
- `test/functional/feature_p2mr.py:211-266` — FND-275109
- `test/functional/feature_p2mr.py:384-395` — FND-275109
- `test/functional/feature_p2mr.py:418-419` — FND-275109
- `test/functional/feature_p2mr.py:451-453` — FND-275109
- `src/test/p2mr_tests.cpp:61-104` — FND-275109
- `src/test/p2mr_tests.cpp:109-215` — FND-275109
- `src/test/p2mr_tests.cpp:147-154` — FND-275109
- `src/test/p2mr_tests.cpp:255-287` — FND-275109
- `src/test/data/p2mr_script_vectors.json:1-1218` — FND-275109
- `src/script/sigcache.h:42-47` — FND-275109
- `src/script/sigcache.cpp:58-75` — FND-275109
- `src/script/sigcache.cpp:112-130` — FND-275109
- `src/script/interpreter.cpp:414-455` — FND-275109
- `src/script/interpreter.cpp:1198-1216` — FND-275109
- `doc/p2mr-pqc.md:71-75` — FND-275109
- `test/functional/test_framework/p2mr.py:179-183` — FND-275109

## Suggested fix for FND-273143

Add cases sending a valid type 0x03 signature to a type 0x01 key and a size-valid SHRINCS signature to the type 0x03 key, assert rejection, and record them as script vectors.

## Suggested fix for FND-275109

Add a 0xc2 and a 0xc4 leaf that push one public key twice, spend each with two copies of the same valid signature expecting success and with one valid and one changed signature expecting the signature error, export script vectors for the unit test, and add a cached unit check of the pair.
