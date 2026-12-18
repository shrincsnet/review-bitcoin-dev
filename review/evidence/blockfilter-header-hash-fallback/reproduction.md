# Reproduction — Fall back to hash-key lookup in BlockFilterIndex::ReadFilterHeader

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/index/blockfilterindex.cpp`

## Cited source locations

- `src/rpc/blockchain.cpp:3069-3073` (`getblockfilter (queries GetBlockFilterIndex backed by BlockFilterIndex::ReadFilterHeader in src/inde`) — FND-031201

## Suggested fix for FND-031201

Replace `ReadFilterHeader`'s direct `DBHeightKey` lookup with `index_util::LookUpOne(*m_db, {expected_block_hash, height}, entry)` and return `entry.header`.
