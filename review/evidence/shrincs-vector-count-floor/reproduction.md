# Reproduction — Add a unit-test count floor for successful SHRINCS spend vectors

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/p2mr_tests.cpp`

## Cited source locations

- `src/test/data/p2mr_script_vectors.json:1-1217` (`p2mr_script_vectors`) — FND-349270
- `src/test/p2mr_tests.cpp:60-105` (`script_vectors`) — FND-349270
- `test/functional/feature_p2mr.py:224-231` (`make_tree`) — FND-349270

## Suggested fix for FND-349270

Count one more category in the same loop, as the ECC flag already does: successful rows whose witness script pushes a SHRINCS key type, floored near the current 16. Removing every successful SHRINCS spend would then fail the unit test while the data file stays free to grow.
