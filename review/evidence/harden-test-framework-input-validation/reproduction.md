# Reproduction — Add input validation to SHRINCS and P2MR signing helpers in the functional test framework

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/test_framework/p2mr.py`

## Cited source locations

- `test/functional/test_framework/crypto/shrincs.py:1162-1257` (`fxmss_node, fxmss_sign`) — FND-388545
- `test/functional/test_framework/crypto/shrincs.py:1259-1310` (`fxmss_pubkey_from_sig`) — FND-388545
- `test/functional/test_framework/p2mr.py:162-176` (`sign_ecc, sign_ecc_hybrid_secp256k1`) — FND-388551

## Suggested fix for FND-388545

Sync `test/functional/test_framework/crypto/shrincs.py` with the canonical R4 BIP reference implementation: enforce `0 <= node_depth <= tree_depth` in `fxmss_node`, enforce `1 <= leaf_depth <= tree_depth` and valid `leaf_index` bounds in `fxmss_sign`, and replace bare `assert`s in `fxmss_pubkey_from_sig` with explicit `if ...: raise ValueError(...)` checks.

## Suggested fix for FND-388551

Validate `if not isinstance(hash_type, int) or isinstance(hash_type, bool): raise TypeError("hash_type must be int")` in `sign_ecc` and `sign_ecc_hybrid_secp256k1` (and across sibling signers), then compare `hash_type != 0` explicitly.
