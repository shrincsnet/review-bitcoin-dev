# Reproduction — Apply the dust check when importing mempool fee deltas

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/node/mempool_persist.cpp`
- `test/functional/mempool_ephemeral_dust.py`

## Cited source locations

- `src/rpc/mempool.cpp:1176-1229` (`importmempool, apply_fee_delta_priority option`) — FND-134880
- `src/node/miner.cpp:295-355` (`BlockAssembler::addChunks`) — FND-134880
- `src/validation.cpp:821-823` (`PreChecks txn-already-in-mempool early return`) — FND-134880
- `src/policy/policy.cpp:71-78` (`GetDust`) — FND-134880

## Suggested fix for FND-134880

Have `node::LoadMempool` apply `GetDust` under `require_standard`, as `prioritisetransaction` does, before any `PrioritiseTransaction` call, for both the per-transaction delta and the trailing delta map.
