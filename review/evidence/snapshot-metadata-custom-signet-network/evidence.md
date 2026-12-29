# Recorded evidence — Handle unknown network magic when unserializing snapshot metadata

Question: Should SnapshotMetadata::Unserialize avoid dereferencing an empty optional when the node runs on a custom signet?

## FND-159171 — SnapshotMetadata::Unserialize unwraps empty optional on custom signet

- Severity: **low** · Reviews: 3
- Full record: [FND-159171](https://shrincs.review/findings/FND-159171/)

On custom signets started with -signetchallenge, SigNetParams derives a custom pchMessageStart that GetNetworkForMagic maps to nullopt. Reading a snapshot header carrying any built-in network magic makes SnapshotMetadata::Unserialize call node_network.value() on nullopt, bypassing loadtxoutset.

### What is happening

`GetNetworkForMagic` recognizes only the five built-in default networks and returns an empty optional (`std::nullopt`) for custom signets. When a custom-signet node reads a snapshot header carrying any of those five built-in magics, `SnapshotMetadata::Unserialize` calls `node_network.value()` without checking whether `node_network` holds a value. That throws `std::bad_optional_access`, bypassing `loadtxoutset`'s `std::ios_base::failure` handler.

### Why it matters

Yes, at low severity. Consensus, signatures, and keys are unaffected, the node does not crash, and the mismatched snapshot is still rejected. However, on any custom signet, passing a mainnet, testnet, regtest, or default-signet snapshot to `loadtxoutset` returns `RPC_MISC_ERROR` (`-1`, `"bad optional access"`) instead of `RPC_DESERIALIZATION_ERROR` (`-22`) naming the mismatch, and C++ callers catching only `std::ios_base::failure` miss the exception.
