# Reproduction — Count the persistent ConnectBlock overlay in dbcache accounting

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/validation.cpp`
- `src/validation.h`

## Cited source locations

- `src/validation.cpp:1863-1869` (`CoinsViews::InitCache creates m_cacheview and one persistent m_connect_block_view`) — FND-140924
- `src/validation.cpp:2730-2746` (`GetCoinsCacheSizeState reads only CoinsTip().DynamicMemoryUsage()`) — FND-140924
- `src/validation.cpp:3091-3119` (`ConnectTip reuses persistent CoinsViewOverlay, calls view.Flush(false) L3110, then FlushStateToDisk`) — FND-140924
- `src/validation.h:488-494` (`CoinsViews persistent m_cacheview and m_connect_block_view members`) — FND-140924

## Suggested fix for FND-140924

Charge the persistent overlay to dbcache accounting in `GetCoinsCacheSizeState`/`FlushStateToDisk` by adding its `DynamicMemoryUsage()`, or release its chunks and buckets after each block via `Flush(true)` / a reset that recreates the map and resource. Add a test comparing reported usage with retained overlay chunks and buckets after a large-output block.
