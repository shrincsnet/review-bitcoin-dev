# Reproduction — Skip --mine-cmd in the P2MR demo when a block has already arrived

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `contrib/p2mr/demo.py`

## Cited source locations

- `contrib/p2mr/demo.py:76-81` — FND-333369
- `contrib/p2mr/demo.py:15-16` — FND-333369
- `contrib/p2mr/demo.py:117-124` — FND-333369
- `contrib/p2mr/demo.py:129-142` — FND-333369
- `doc/p2mr-pqc.md:251-256` — FND-333369

## Suggested fix for FND-333369

Save the height before each step's broadcasts and run --mine-cmd only when the height still equals that saved value, or check the broadcast transactions' confirmations before running the mine command.
