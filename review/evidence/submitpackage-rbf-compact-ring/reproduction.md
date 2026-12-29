# Reproduction — Keep RBF-replaced transactions in the compact-block ring on submitpackage

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `doc/p2mr-pqc.md:109-140` — FND-322036
- `src/rpc/mempool.cpp:1477-1481` — FND-322036
- `src/rpc/mempool.cpp:1512-1527` — FND-322036
- `src/rpc/mempool.cpp:1579-1590` — FND-322036
- `src/validation.cpp:1013-1016` — FND-322036
- `src/validation.cpp:1130-1143` — FND-322036
- `src/validation.cpp:1200-1243` — FND-322036
- `src/validation.cpp:1300-1310` — FND-322036
- `src/validation.cpp:1434-1435` — FND-322036
- `src/validation.cpp:1602-1617` — FND-322036
- `src/validation.cpp:537-547` — FND-322036
- `src/validation.cpp:1693-1702` — FND-322036
- `src/validation.cpp:1812-1829` — FND-322036
- `src/txmempool.cpp:206-212` — FND-322036
- `src/policy/policy.h:37-38` — FND-322036
- `src/policy/policy.h:134-143` — FND-322036
- `src/policy/policy.cpp:321-341` — FND-322036
- `src/script/interpreter.cpp:2278-2283` — FND-322036
- `src/script/interpreter.h:286-295` — FND-322036

## Suggested fix for FND-322036

Forward the replaced transactions from RPC acceptance results to the peer manager's ring insertion, as the peer handlers do, or populate the ring from a shared mempool removal notification so both acceptance paths retain them.
