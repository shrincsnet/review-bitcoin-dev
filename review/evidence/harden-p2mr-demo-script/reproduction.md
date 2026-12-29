# Reproduction — Harden contrib/p2mr/demo.py checks and block waiting

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `contrib/p2mr/demo.py`
- `doc/p2mr-pqc.md`

## Cited source locations

- `contrib/p2mr/demo.py:141-146` — FND-329719
- `contrib/p2mr/demo.py:67-85` — FND-329719
- `doc/p2mr-pqc.md:251-256` — FND-329719
- `contrib/p2mr/demo.py:15-16` — FND-330047
- `contrib/p2mr/demo.py:76-81` — FND-330047
- `contrib/p2mr/demo.py:117-124` — FND-330047
- `contrib/p2mr/demo.py:129-142` — FND-330047
- `doc/p2mr-pqc.md:251-256` — FND-330047
- `contrib/p2mr/demo.py:83-92` — FND-330084
- `contrib/p2mr/demo.py:18-19` — FND-330084

## Suggested fix for FND-329719

Replace the assert at line 145 with an explicit conditional that exits non-zero when confirmations is less than 1, as the script already does with sys.exit for a failed bitcoin-cli call at lines 69-70 and for an inactive P2MR deployment at lines 84-85.

## Suggested fix for FND-330047

Read the height before broadcasting the step's transactions and wait for the tip to exceed that saved height, or check the broadcast transactions' confirmations before waiting for another block.

## Suggested fix for FND-330084

Query getblockchaininfo before generating keys or sending transactions and exit with an error unless the chain is a test network such as regtest or signet.
