# Recorded evidence — Add input validation to SHRINCS and P2MR signing helpers in the functional test framework

Question: Should the functional test framework's SHRINCS tree helpers and P2MR signing helpers reject out-of-range or wrongly typed arguments instead of recursing forever or silently coercing them?

## FND-388545 — bitcoin-dev shrincs.py fxmss_node/fxmss_sign lack tree_depth and leaf_index bounds, causing RecursionError

- Severity: **low** · Reviews: 3
- Full record: [FND-388545](https://shrincs.review/findings/FND-388545/)

In bitcoin-dev shrincs.py:1162-1310, fxmss_node lacks node_depth <= tree_depth guard (RecursionError), fxmss_sign omits depth/index bounds emitting 514B and out-of-tree sigs, and fxmss_pubkey_from_sig uses bare asserts stripped under -O.

### What is happening

First, `fxmss_node` lacks a `node_depth <= tree_depth` guard, so any `node_depth > tree_depth` skips the base case and crashes with `RecursionError`. Second, `fxmss_sign` omits `1 <= leaf_depth <= tree_depth` and valid `leaf_index` bounds, allowing UXMSS `leaf_depth=5 > 3` to hit `RecursionError`, `leaf_depth=0` to emit a 514-byte signature below `FXMSS_SIGNATURE_SIZE_MIN` (530 B), and out-of-range `leaf_index` values to emit bogus unverified signatures. Third, under `python3 -O`, `fxmss_pubkey_from_sig`'s bare `assert`s vanish, accepting truncated 514-byte signatures with out-of-range `leaf_index=4`.

### Why it matters

Yes, at low severity. `bitcoin-dev` bundles an outdated pre-R1 copy of `shrincs.py` that diverges from the canonical R4 BIP reference implementation and silently emits malformed signatures or crashes instead of rejecting invalid FXMSS tree parameters.

## FND-388551 — p2mr.py sign_ecc and sign_ecc_hybrid_secp256k1 use truthiness on hash_type, silently coercing None/str/bool

- Severity: **low** · Reviews: 3
- Full record: [FND-388551](https://shrincs.review/findings/FND-388551/)

In bitcoin-dev test/functional/test_framework/p2mr.py:162-176, sign_ecc and sign_ecc_hybrid_secp256k1 append the sighash byte via (bytes([hash_type]) if hash_type else b""), silently coercing None, empty strings/bytes/lists, 0.0, and False to SIGHASH_DEFAULT and True to SIGHASH_ALL.

### What is happening

Because Python treats `None`, `b""`, `""`, `[]`, `0.0`, and `False` as falsy, passing any of those invalid values to `sign_ecc` or `sign_ecc_hybrid_secp256k1` bypasses `bytes([hash_type])` and silently emits a 132-byte or 196-byte `SIGHASH_DEFAULT` signature. By contrast, sibling PQC signers (`sign_pqc_shrincs`) in the same file immediately raise `TypeError` on `None`, `b""`, `""`, `[]`, and `0.0`. Conversely, `hash_type=True` is truthy and subclasses `int`, so `bytes([True])` silently appends `0x01` (`SIGHASH_ALL`).

### Why it matters

Yes, at low severity. Silent type coercion in test signing helpers masks buggy call sites (for example, passing `None` or a boolean flag in place of a sighash constant) by emitting seemingly valid `SIGHASH_DEFAULT` or `SIGHASH_ALL` signatures.
