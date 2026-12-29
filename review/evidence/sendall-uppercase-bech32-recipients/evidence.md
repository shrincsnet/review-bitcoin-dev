# Recorded evidence — Make sendall accept uppercase Bech32/Bech32m recipients without an amount

Question: Should sendall compare recipients as decoded destinations instead of raw address strings so uppercase Bech32/Bech32m addresses work?

## FND-123473 — sendall rejects valid uppercase Bech32/Bech32m recipients without amount as dust

- Severity: **low** · Reviews: 2
- Full record: [FND-123473](https://shrincs.review/findings/FND-123473/)

In shrincsnet/bitcoin-dev, sendall stores raw uppercase Bech32/Bech32m strings (including P2MR TB1Z/BC1Z) in std::set<std::string> addresses_without_amount, then looks up lowercase EncodeDestination(dest) at line 1560, misses, leaves nValue=0, and throws a spurious dust RPC -8 error.

### What is happening

This is unmodified upstream Bitcoin Core v32.1 RPC code, affecting all valid all-uppercase Bech32 and Bech32m addresses (not only P2MR). Line `1399` stores the raw uppercase input string (e.g., `TB1Z...` or `BC1Z...`), while decoding accepts uppercase BIP-350 and produces `WitnessUnknown{2, 32B}` (`src/script/solver.cpp:170-173`, `src/addresstype.cpp:94-99`) with `nValue = 0`.

Line `1559` re-encodes each output with `EncodeDestination(dest)`, which always emits lowercase. `addresses_without_amount.contains(addr)` (line `1560`) therefore misses, leaving `nValue = 0`. `IsDust` (`src/policy/policy.cpp:27-69`) returns true and `src/wallet/rpc/spend.cpp` line `1573` throws `RPC_INVALID_PARAMETER` (`-8`): `"Specified output amount to <lowercase_addr> is below dust threshold."`

### Why it matters

Low severity: valid uppercase BIP-350 addresses fail closed with RPC `-8` (no fund loss or consensus impact). Uppercase recipients with explicit amounts succeed. Distinct `[UPPER_1, lower_2]` without amounts still leave `UPPER_1` at `0` and fail dust. Fixed upstream in `bitcoin/bitcoin` commit `df2994b14a4ba26c4ccebd6df4c24d8aaf22d851`.
