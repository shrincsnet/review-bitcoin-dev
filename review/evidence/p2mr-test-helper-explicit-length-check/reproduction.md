# Reproduction — Raise explicit errors for wrong component lengths in ecc_hybrid_secp256k1_pubkey

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/test_framework/p2mr.py`

## Cited source locations

- `test/functional/test_framework/p2mr.py:127-131` — FND-369383
- `test/functional/test_framework/p2mr.py:5-10` — FND-369383
- `test/functional/test_framework/crypto/p521.py:22-24` — FND-369383
- `src/script/interpreter.h:297-316` — FND-369383
- `src/script/interpreter.cpp:395-412` — FND-369383
- `src/script/interpreter.cpp:414-452` — FND-369383
- `doc/p2mr-pqc.md:142-151` — FND-369383
- `test/functional/feature_p2mr.py:215-221` — FND-369383
- `test/functional/feature_p2mr.py:257-257` — FND-369383
- `test/functional/feature_p2mr.py:454-460` — FND-369383

## Suggested fix for FND-369383

Replace the assert with an explicit raise for wrong component lengths, so the check survives optimization, and test the guard.
