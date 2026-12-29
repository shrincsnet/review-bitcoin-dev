# Reproduction — Correct leaf-count and counter descriptions in the SHRINCS test helpers

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/test_framework/p2mr.py`

## Cited source locations

- `test/functional/test_framework/crypto/shrincs.py:97-99` — FND-074057
- `test/functional/test_framework/crypto/shrincs.py:141-141` — FND-074057
- `test/functional/test_framework/crypto/shrincs.py:1706-1723` — FND-074057
- `test/functional/test_framework/crypto/shrincs.py:1786-1793` — FND-074057
- `impl/shrincs.py:106-108` — FND-074057
- `impl/shrincs.py:153-153` — FND-074057
- `impl/shrincs.py:1765-1785` — FND-074057
- `impl/shrincs.py:1878-1882` — FND-074057
- `crates/shrincs/src/lib.rs:199-210` — FND-074057
- `crates/shrincs/src/lib.rs:223-241` — FND-074057
- `test/functional/test_framework/p2mr.py:77-95` (`ShrincsKey, __init__ and sign`) — FND-169195
- `test/functional/test_framework/crypto/shrincs.py:1703-1723` (`shrincs_sf_leaf_select`) — FND-169195
- `test/functional/test_framework/crypto/shrincs.py:1786-1794` (`shrincs_sign`) — FND-169195

## Suggested fix for FND-074057

Describe the key as having an unbalanced tree of depth 24 with 25 stateful leaves. Keep the constructor unchanged. Check the two final positions and exhaustion directly with the leaf selector.

## Suggested fix for FND-169195

Describe which calls advance the counter. Keep the signing behavior unchanged.
