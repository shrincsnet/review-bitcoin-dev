# Reproduction — Add P-521 zero-X key and plain SIGHASH_SINGLE cases to the P2MR functional test

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/feature_p2mr.py`

## Cited source locations

- `test/functional/feature_p2mr.py:201-266` (`P2MRTest.make_keys, P2MRTest.make_tree`) — FND-341178
- `test/functional/test_framework/crypto/p521.py:85-90` (`generate_key`) — FND-341178
- `src/crypto/p521.cpp:319-433` (`FeFromBytes, LiftX`) — FND-341178
- `test/functional/feature_p2mr.py:306-312` — FND-347156
- `test/functional/feature_p2mr.py:349-350` — FND-347156
- `test/functional/feature_p2mr.py:416-417` — FND-347156
- `test/functional/feature_p2mr.py:430-431` — FND-347156
- `test/functional/feature_p2mr.py:168-172` — FND-347156

## Suggested fix for FND-341178

Add a leaf with a 66-byte P-521 key whose X coordinate is zero, in both the
PQC hybrid key types and the ECC leaves, with the expected result asserted.

## Suggested fix for FND-347156

Add one valid plain-SIGHASH_SINGLE Case per key type next to L312, L350, L417 and L431, for example Case("SHRINCS, SIGHASH_SINGLE", "pqc_shrincs", shrincs(hash_type=SIGHASH_SINGLE)); the five cases used in the run pass unchanged on the pinned node.
