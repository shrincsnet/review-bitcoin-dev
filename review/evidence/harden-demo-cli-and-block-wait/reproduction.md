# Reproduction — Harden P2MR demo RPC wrapper and block-wait loop

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `contrib/p2mr/demo.py`
- `contrib/p2mr/test_demo.py`

## Cited source locations

- `contrib/p2mr/demo.py:76-82` — FND-270811
- `contrib/p2mr/demo.py:15-16` — FND-270811
- `contrib/p2mr/demo.py:141-145` — FND-270811
- `contrib/p2mr/demo.py:67-81` (`cli reply parsing and next_block equality wait`) — FND-287823
- `contrib/p2mr/demo.py:15-16` (`docstring promise to wait for a block between steps`) — FND-287823
- `contrib/p2mr/demo.py:141-146` (`second wait and confirmation check`) — FND-287823
- `contrib/p2mr/demo.py:67-74` — FND-274825
- `contrib/p2mr/demo.py:115-122` — FND-274825
- `contrib/p2mr/demo.py:128-145` — FND-274825
- `contrib/p2mr/demo.py:61-74` (`main argument parsing and cli helper`) — FND-274970
- `contrib/p2mr/demo.py:83-85` (`first cli call getp2mrtripwireinfo`) — FND-274970

## Suggested fix for FND-270811

Wait while getblockcount <= height instead of == height, so a lower tip keeps the loop waiting until the height first exceeds the height read on entry.

## Suggested fix for FND-287823

Check that each height reply is a whole number before comparing, and fail with a clear message otherwise. Comparing only after that check keeps the wait honest whatever form a wrapper returns.

## Suggested fix for FND-274825

Pass the result through str() before int(txid, 16), or return text for string results and parse only objects and arrays.

## Suggested fix for FND-274970

Reject an empty or blank --cli value after splitting, before any call,
and tell the operator to pass credentials through a configuration file or
cookie instead of a password option inside --cli.
