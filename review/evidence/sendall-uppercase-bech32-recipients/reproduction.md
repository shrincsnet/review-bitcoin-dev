# Reproduction — Make sendall accept uppercase Bech32/Bech32m recipients without an amount

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/wallet/rpc/spend.cpp`
- `test/functional/wallet_sendall.py`

## Cited source locations

- `src/script/solver.cpp:170-173` (`WITNESS_V2_P2MR`) — FND-123473
- `src/addresstype.cpp:94-99` (`WITNESS_V2_P2MR`) — FND-123473
- `src/policy/policy.cpp:27-69` (`GetDustThreshold`) — FND-123473

## Suggested fix for FND-123473

Change `addresses_without_amount` to `std::set<CTxDestination>` and look up `dest` instead of `EncodeDestination(dest)`, matching upstream commit `df2994b14a4ba26c4ccebd6df4c24d8aaf22d851`.
