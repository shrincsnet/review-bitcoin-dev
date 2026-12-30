# Reproduction — Add P2MR tests for oversized v2 programs and unknown leaf versions with edge-case scripts

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/p2mr_tests.cpp`

## Cited source locations

- `src/script/solver.cpp:170-173` (`Solver: witness version 2, exactly WITNESS_V2_P2MR_SIZE bytes, is WITNESS_V2_P2MR`) — FND-336530
- `src/test/p2mr_tests.cpp:250-251` (`p2mr_tests/address: Other sizes of witness v2 programs are not P2MR, checked at 20 bytes only`) — FND-336530
- `doc/p2mr-pqc.md:32-39` (`Output and address: a witness program of version 2 and 32 bytes, RPC type witness_v2_p2mr`) — FND-336530
- `test/functional/feature_p2mr.py:262-263` — FND-341452
- `test/functional/feature_p2mr.py:468-469` — FND-341452
- `test/functional/feature_p2mr.py:243-247` — FND-341452
- `test/functional/feature_p2mr.py:407-413` — FND-341452
- `test/functional/feature_p2mr.py:462-465` — FND-341452
- `test/functional/feature_p2mr.py:106-108` — FND-341452
- `src/script/interpreter.cpp:2242-2296` — FND-341452
- `src/script/interpreter.cpp:2067-2106` — FND-341452
- `src/script/interpreter.cpp:2108-2111` — FND-341452
- `src/script/interpreter.cpp:382-386` — FND-341452
- `src/script/interpreter.cpp:781-784` — FND-341452
- `src/script/interpreter.cpp:561-562` — FND-341452
- `src/script/interpreter.h:286-295` — FND-341452
- `src/script/interpreter.h:310-314` — FND-341452
- `src/policy/policy.cpp:321-341` — FND-341452
- `src/policy/policy.h:134-137` — FND-341452
- `doc/p2mr-pqc.md:57-69` — FND-341452
- `src/test/data/p2mr_script_vectors.json:1122-1137` — FND-341452
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:1-269` — FND-341452
- `src/test/p2mr_tests.cpp:61-104` — FND-341452
- `test/functional/test_framework/p2mr.py:43-45` — FND-341452

## Suggested fix for FND-336530

Two more checks in the same test, for 33 and 40 bytes, both expecting an unknown witness program. They pass on the pinned tree and fail on the change.

## Suggested fix for FND-341452

Add functional cases and vectors that spend 0xc6 (and 0xc0) with a script carrying a push over the 520-byte limit, e.g. 521 bytes, and one starting with OP_RETURN. Both expect consensus success and the non-standard policy error the existing unknown-leaf cases carry.
