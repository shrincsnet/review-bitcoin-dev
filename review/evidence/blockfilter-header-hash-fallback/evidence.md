# Recorded evidence — Fall back to hash-key lookup in BlockFilterIndex::ReadFilterHeader

Question: Should BlockFilterIndex::ReadFilterHeader use the shared height-then-hash lookup so startup and rewind survive a reorg followed by an unclean shutdown?

## FND-031201 — bitcoin-dev BlockFilterIndex::ReadFilterHeader omits DBHashKey fallback, breaking startup and crashing rewind

- Severity: **low** · Reviews: 2
- Full record: [FND-031201](https://shrincs.review/findings/FND-031201/)

In shrincsnet/bitcoin-dev, BlockFilterIndex::ReadFilterHeader queries only index_util::DBHeightKey without falling back to DBHashKey, so after a reorg and unclean shutdown before DB_BEST_BLOCK advances, CustomInit fails startup or CustomRemove crashes on *Assert(ReadFilterHeader(...)).

### What is happening

`BlockFilterIndex::ReadFilterHeader` reads only `DBHeightKey(height)` and immediately returns `std::nullopt` when the block hash stored at that height differs from `expected_block_hash`, never falling back to `DBHashKey(expected_block_hash)`.

### Why it matters

Yes. Because `BlockFilterIndex::Write` overwrites `DBHeightKey(height)` immediately per block while `BaseIndex::Commit` defers advancing `DB_BEST_BLOCK` until chainstate flushes, an unclean shutdown during or after a reorganization leaves `DB_BEST_BLOCK` on the old branch while `DBHeightKey` holds the new branch. On restart, either `CustomInit` permanently refuses node startup or `CustomRemove` hits `*Assert(std::nullopt)` and crashes `bitcoind`.
