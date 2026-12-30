# Reproduction — Harden P2MR demo script: strict block-count parsing and mine-cmd cleanup

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `contrib/p2mr/demo.py`
- `contrib/p2mr/test_demo.py`

## Cited source locations

- `contrib/p2mr/demo.py:67-81` — FND-340539
- `contrib/p2mr/demo.py:15-16` — FND-340539
- `contrib/p2mr/demo.py:123-142` — FND-340539
- `src/rpc/blockchain.cpp:290-309` — FND-340539
- `contrib/p2mr/demo.py:76-81` — FND-340561
- `contrib/p2mr/demo.py:15-16` — FND-340561
- `contrib/p2mr/demo.py:63-64` — FND-340561
- `doc/p2mr-pqc.md:251-256` — FND-340561

## Suggested fix for FND-340539

Require each getblockcount reply to be an integer type and explicitly reject booleans before comparing, exiting with a clear message. In Python, check type(value) is int rather than isinstance(value, int), since True is an instance of int.

## Suggested fix for FND-340561

Run the command in a separate process group and forward termination to that group before the script exits, or otherwise arrange for the command to be stopped when the demo stops.
