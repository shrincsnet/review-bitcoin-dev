# Reproduction — Verify exported secret-key derivations in hybrid secp256k1 vector test

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/p2mr_tests.cpp`

## Cited source locations

- `src/test/p2mr_tests.cpp:109-215` (`hybrid_secp256k1_vectors`) — FND-336737
- `contrib/p2mr/gen_hybrid_secp256k1_vectors.py:166-183` (`main output assembly`) — FND-336737
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:1-14` (`comment and keys object`) — FND-336737

## Suggested fix for FND-336737

Re-derive the three relations in a test: directly in C++ for the secp256k1
secret through the already-linked library context, and for all three through
the shipped Python functional framework, whose helpers already derive
x-only public keys from secret keys and rebuild ShrincsKey from seed and
structure.
