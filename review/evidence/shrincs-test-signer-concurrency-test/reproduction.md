# Reproduction — Test concurrent signing on one stateful SHRINCS key

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/test_framework/p2mr.py`
- `test/functional/test_framework/p2mr_shrincs_key_concurrency_test.py`

## Cited source locations

- `test/functional/test_framework/p2mr.py:77-95` (`ShrincsKey.sign`) — FND-369327
- `test/functional/test_framework/crypto/shrincs.py:1679-1722` (`shrincs_sf_leaf_select`) — FND-369327
- `test/functional/feature_p2mr.py:270-290` (`make_cases signing helpers`) — FND-369327

## Suggested fix for FND-369327

Add a small test that hooks the gap between the read and the increment with a barrier, signs two different messages from two threads, and asserts both the final count and that the two signatures use different leaf indices. This would fail on the current wrapper. A lock around the sequence would make it pass.
