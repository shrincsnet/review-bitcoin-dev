# Recorded evidence — Reject malformed GCS filters and surface failed filter lookups in scanblocks

Question: Should GCS filter decoding reject non-zero padding and out-of-range codes, and should scanblocks fail loudly instead of skipping chunks when filter lookups fail?

## FND-128069 — GCS filter decode accepts non-zero padding and out-of-range codes

- Severity: **low** · Reviews: 3
- Full record: [FND-128069](https://shrincs.review/findings/FND-128069/)

Basic-filter decoding accepts the byte strings 01 00 00 00 and 01 00 00 0f as one zero element, so membership matches while the filter hash differs. Codes at or above N times M are accepted too. Only a fully unread extra byte is rejected.

### What is happening

The decoder reads N codes and rejects the input only when a whole unread byte remains. It does not require unused bits in the last byte to be zero, and it does not compare the running sum with N times M. The strings 01 00 00 00 and 01 00 00 0f both decode as the single value zero, so membership tests agree, but the filter hash and header differ. A value of N times M or one past it is accepted too, and neither matches any query inside the range.

### Why it matters

A padding change fails a check against the original header, because that header hashes the raw bytes. This node writes zero padding when it builds filters, serves those bytes, and does not decode an inbound filter message. The loose check matters for a caller that trusts membership of untrusted bytes without comparing hashes.

## FND-160002 — scanblocks silently skips failed LookupFilterRange chunks and returns completed: true

- Severity: **low** · Reviews: 3
- Full record: [FND-160002](https://shrincs.review/findings/FND-160002/)

In shrincsnet/bitcoin-dev src/rpc/blockchain.cpp, scanblocks never calls BlockUntilSyncedToCurrentChain() and ignores false returns from BlockFilterIndex::LookupFilterRange, silently skipping up to 10,001 blocks per failed chunk while returning completed: true and to_height equal to stop_height.

### What is happening

Unlike `getblockfilter` and every other index-backed RPC and REST endpoint in the node, `scanblocks` never synchronizes with `blockfilterindex` before querying, and its chunk loop wraps `LookupFilterRange` in an `if` statement with no `else` branch. When a chunk lookup returns `false` because any height in the chunk is unindexed or any filter file entry fails to read, `scanblocks` silently discards the entire chunk of up to `10,001` blocks, advances the cursor to the chunk end, and still returns `completed: true` with `to_height` equal to `stop_height`.

### Why it matters

Yes. Because `blockfilterindex` updates asynchronously on a background thread, even a one-block lag after a new block connects causes `scanblocks` to silently skip the entire trailing chunk — including thousands of already-indexed blocks — and report a clean completed scan with missing transactions and funds.
