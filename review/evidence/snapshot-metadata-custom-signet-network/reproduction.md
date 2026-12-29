# Reproduction — Handle unknown network magic when unserializing snapshot metadata

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/node/utxo_snapshot.h`
- `src/test/validation_chainstatemanager_tests.cpp`

## Cited source locations

- `src/kernel/chainparams.cpp:477-542` (`SigNetParams (signet challenge and pchMessageStart derivation)`) — FND-159171
- `src/kernel/chainparams.cpp:732-752` (`GetNetworkForMagic`) — FND-159171
- `src/rpc/blockchain.cpp:3606-3611` (`loadtxoutset (SnapshotMetadata catch block)`) — FND-159171
- `src/crypto/p521.cpp:419-494` (`LiftX, IsValidPubKey, and VerifySchnorr`) — FND-159171

## Suggested fix for FND-159171

Check `node_network.has_value()` in `SnapshotMetadata::Unserialize` before calling `.value()`, falling back to `"custom signet"` (or hex magic) when empty so the mismatch throws `std::ios_base::failure`.
