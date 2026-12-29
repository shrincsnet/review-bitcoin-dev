# Reproduction — Add vectors for unknown, wrong-length and dropped keys in P2MR leaves

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/feature_p2mr.py`

## Cited source locations

- `test/functional/feature_p2mr.py:228-259` — FND-273153
- `test/functional/feature_p2mr.py:387-402` — FND-273153
- `test/functional/feature_p2mr.py:454-460` — FND-273153
- `src/test/data/p2mr_script_vectors.json:163-185` — FND-273153
- `src/test/data/p2mr_script_vectors.json:626-641` — FND-273153
- `src/test/data/p2mr_script_vectors.json:1018-1073` — FND-273153
- `src/script/interpreter.cpp:414-455` — FND-273153
- `src/script/interpreter.cpp:1037-1051` — FND-273153
- `src/script/interpreter.cpp:1183-1192` — FND-273153
- `doc/p2mr-pqc.md:90-99` — FND-273153
- `src/test/p2mr_tests.cpp:59-104` — FND-273153
- `test/functional/feature_p2mr.py:223-264` — FND-275581
- `test/functional/feature_p2mr.py:381-406` — FND-275581
- `test/functional/feature_p2mr.py:418-419` — FND-275581
- `test/functional/feature_p2mr.py:451-453` — FND-275581
- `src/script/interpreter.cpp:395-455` — FND-275581
- `src/script/interpreter.cpp:1198-1216` — FND-275581
- `doc/p2mr-pqc.md:77-99` — FND-275581
- `src/test/data/p2mr_script_vectors.json:1-1218` — FND-275581
- `test/functional/feature_p2mr.py:223-264` — FND-275644
- `test/functional/feature_p2mr.py:243-246` — FND-275644
- `test/functional/feature_p2mr.py:260-266` — FND-275644
- `test/functional/feature_p2mr.py:306-413` — FND-275644
- `test/functional/feature_p2mr.py:470-481` — FND-275644
- `src/script/interpreter.cpp:395-455` — FND-275644
- `src/script/interpreter.cpp:502-512` — FND-275644
- `src/script/interpreter.cpp:559-562` — FND-275644
- `src/script/interpreter.cpp:1180-1211` — FND-275644
- `doc/p2mr-pqc.md:77-99` — FND-275644

## Suggested fix for FND-273153

Add an unknown-key OP_NOT leaf in each leaf version: an empty-signature case that succeeds, a non-empty case that ends on a false stack without error, and both script vector rows.

## Suggested fix for FND-275581

Add 2-of-3 cases with a slot holding an unknown-type key and another a wrong-length known-type key, with empty and non-empty signatures. A non-empty unknown-key signature must count one under consensus and fail only relay policy; an empty one must count zero. A wrong-length known-type key must fail the script with the key-size error. Export as vectors.

## Suggested fix for FND-275644

Add a leaf version 0xc2 functional case and vector whose leaf pushes a malformed type-0x01, type-0x03 or type-0x07 key of the wrong size, then OP_DROP, then OP_TRUE, with an empty initial stack, and expect acceptance. Add a well-formed key variant and an untaken branch variant.
