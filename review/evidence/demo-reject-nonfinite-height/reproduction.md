# Reproduction — Reject non-integer getblockcount replies in the P2MR demo script

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `contrib/p2mr/demo.py`

## Cited source locations

- `contrib/p2mr/demo.py:67-74` (`cli: json.loads of command output, text fallback`) — FND-336877
- `contrib/p2mr/demo.py:76-81` (`next_block: waits while getblockcount equals the stored height`) — FND-336877

## Suggested fix for FND-336877

Check that the getblockcount reply is an integer, for example with
isinstance(value, int) and not isinstance(value, bool), and stop with an
error otherwise.
