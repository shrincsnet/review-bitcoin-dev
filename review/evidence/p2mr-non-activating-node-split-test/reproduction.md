# Reproduction — Test that a non-activating node mines a garbage witness-v2 spend that activated nodes reject

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/feature_p2mr.py`

## Cited source locations

- `test/functional/feature_p2mr.py:146-155` (`set_test_params extra_args per node`) — FND-335810
- `test/functional/feature_p2mr.py:188-199` (`mine and confirm helpers always on nodes[0]`) — FND-335810
- `test/functional/feature_p2mr.py:484-498` (`test_before_activation garbage spend mined on node 0`) — FND-335810
- `test/functional/feature_p2mr.py:657-671` (`run_test block creation on node 0 only`) — FND-335810

## Suggested fix for FND-335810

Add a scenario where the non-activating node mines a garbage-witness
witness-v2 spend after activation and the activated nodes are shown
refusing that block while the non-activating node keeps it.
