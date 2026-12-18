# Reproduction — Make the SHRINCS reference module and hybrid vector generator run on the documented Python versions

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `contrib/p2mr/gen_hybrid_secp256k1_vectors.py`

## Cited source locations

- `contrib/p2mr/gen_hybrid_secp256k1_vectors.py:61-67` (`main() invoking ShrincsKey(shrincs_seed, depth=8)`) — FND-091599
- `test/functional/test_framework/crypto/shrincs.py:6-10` (`Header declaring Python 3.11 or later requirement`) — FND-091599
- `test/functional/test_framework/crypto/shrincs.py:250-261` (`Address.pack int.to_bytes() calls omitting byteorder`) — FND-091599

## Suggested fix for FND-091599

Narrow the record's determinism claim from Python 3.7+/3.8+ to Python 3.11 and later, or pass explicit `'big'` byte-order arguments to all `int.to_bytes` calls in the imported reference module.
