# Reproduction — Replace assert-based length checks in P2MR test helpers with explicit errors

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/test_framework/p2mr.py`
- `test/functional/test_framework/p2mr_helpers_validation_test.py`

## Cited source locations

- `test/functional/test_framework/p2mr.py:120-124` — FND-333719
- `doc/p2mr-pqc.md:79-91` — FND-333719
- `src/script/interpreter.cpp:395-412` — FND-333719
- `src/script/interpreter.cpp:441-442` — FND-333719
- `src/script/interpreter.h:288-295` — FND-333719
- `test/functional/test_framework/p2mr.py:105-107` — FND-332358
- `test/functional/test_framework/p2mr.py:70-74` — FND-332358
- `test/functional/test_framework/p2mr.py:134-176` — FND-332358
- `doc/p2mr-pqc.md:105-122` — FND-332358
- `doc/p2mr-pqc.md:275-284` — FND-332358
- `src/script/interpreter.cpp:1946-1965` — FND-332358

## Suggested fix for FND-333719

Replace the assert with an explicit conditional raise when the two component lengths are not 66 and 32 bytes, so the check survives optimisation; the SHRINCS key length may be checked the same way.

## Suggested fix for FND-332358

Assert that msg has length 32 in sign_secp256k1, or in the signer it calls, and add a case that a 31- or 33-byte message is rejected.
