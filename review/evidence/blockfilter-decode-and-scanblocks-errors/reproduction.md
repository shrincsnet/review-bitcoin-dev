# Reproduction — Reject malformed GCS filters and surface failed filter lookups in scanblocks

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/blockfilter.cpp`
- `src/test/blockfilter_tests.cpp`

## Cited source locations

- `src/rpc/blockchain.cpp:3040-3112` (`getblockfilter`) — FND-128069
- `src/rpc/blockchain.cpp:2630-2795` (`scanblocks (missing BlockUntilSyncedToCurrentChain and ignored LookupFilterRange failure)`) — FND-160002
- `src/rpc/blockchain.cpp:3086-3107` (`getblockfilter (contrast: syncs index and throws RPC error on lookup failure)`) — FND-160002
- `src/crypto/p521.cpp:123-254` (`Fe, Carry, Normalize, Add, Sub, Reduce, Mul, Sqr (loose-limb paths)`) — FND-160002
- `src/test/p521_tests.cpp:1-72` (`reference_vectors and pubkey_validity (all 4,825 P-521 unit-test calls)`) — FND-160002

## Suggested fix for FND-128069

Require leftover bits to be zero and every reconstructed value to stay below N times M. Test both four-byte strings and one out-of-range code.

## Suggested fix for FND-160002

Call `index->BlockUntilSyncedToCurrentChain()` before scanning and handle `LookupFilterRange(...) == false` by throwing an RPC error (distinguishing an unsynced index from disk/index corruption, matching `getblockfilter`) rather than silently advancing `start_index` and returning `completed: true`.
