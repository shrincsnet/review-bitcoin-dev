# Recorded evidence — Count the persistent ConnectBlock overlay in dbcache accounting

Question: Should the memory retained by ConnectBlock's persistent coins overlay be counted against dbcache when deciding whether to flush?

## FND-140924 — Persistent ConnectBlock overlay memory escapes dbcache accounting

- Severity: **low** · Reviews: 2
- Full record: [FND-140924](https://shrincs.review/findings/FND-140924/)

ConnectBlock's persistent CoinsViewOverlay retains ~14.42 MiB of PoolResource chunks plus its bucket array after Flush(false); FlushStateToDisk counts only CoinsTip().DynamicMemoryUsage(), undercounting chainstate heap by at least 15.31 MB after a 111k-output block.

### What is happening

For one cache the formula counts those structures: `DynamicMemoryUsage()` adds `DynamicUsage(cacheCoins)` and `cachedCoinsUsage`, and the `PoolAllocator` overload counts full `PoolResource` chunks, chunk-list nodes, and live buckets. However, `ConnectBlock` writes into the persistent `CoinsViewOverlay` `m_connect_block_view`; `ConnectTip` calls `Flush(false)`, which copies entries into `CoinsTip` and clears only the overlay map, retaining its chunks and buckets. `GetCoinsCacheSizeState` and `FlushStateToDisk` inspect only `CoinsTip().DynamicMemoryUsage()`, omitting the overlay.

### Why it matters

After a 111,000-output block the overlay holds 55 chunks of 262,144 bytes (14,417,920 usable; 14,418,800 with glibc headers) plus at least 888,000 bytes of bucket pointers, while `CoinsTip` allocates its own copy. Reported usage is about one cache (~15.31 MB minimum); actual heap is about double, so the dbcache threshold can be exceeded by at least 15.31 MB per chainstate before flushing. The effect is bounded and has no consensus or cryptographic impact.
