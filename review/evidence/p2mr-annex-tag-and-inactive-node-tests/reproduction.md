# Reproduction — Test trailing 0x51 control block and mempool rejection on non-activating node

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `test/functional/feature_p2mr.py:168-185` — FND-330020
- `test/functional/feature_p2mr.py:313` — FND-330020
- `test/functional/feature_p2mr.py:468-479` — FND-330020
- `test/functional/feature_p2mr.py:552-558` — FND-330020
- `src/script/interpreter.cpp:2242-2267` — FND-330020
- `doc/p2mr-pqc.md:48-66` — FND-330020
- `src/test/data/p2mr_script_vectors.json:1-1218` — FND-330020
- `src/test/p2mr_tests.cpp:61-105` — FND-330020
- `src/test/p2mr_tests.cpp:289-309` — FND-330020
- `test/functional/feature_p2mr.py:484-498` — FND-330078

## Suggested fix for FND-330020

Add a two-element case with a single-leaf tree at leaf version 0x50 and control block 0x51, expecting block acceptance and policy non-standardness, pinning that a trailing 0x51 is the control block.

## Suggested fix for FND-330078

Submit a witness version 2 spend to node 2's mempool via sendrawtransaction or testmempoolaccept both before and after activation on nodes 0 and 1, asserting that node 2 rejects it with the reserved witness version error while still syncing the confirming block.
