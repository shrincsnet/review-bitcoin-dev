# Changes and sources — Make sendall accept uppercase Bech32/Bech32m recipients without an amount

sendall stores raw address strings in a set and later looks up the lowercase re-encoded address. An uppercase recipient (including P2MR BC1Z/TB1Z) therefore misses and fails with a spurious dust error. Keying the set on CTxDestination fixes it and matches the upstream fix.

| File | Reason | Findings |
| --- | --- | --- |
| `src/wallet/rpc/spend.cpp` | Track sendall recipients without an amount as decoded destinations so uppercase Bech32/Bech32m addresses match the lowercase-encoded outputs. | [FND-123473](https://shrincs.review/findings/FND-123473/) |
| `test/functional/wallet_sendall.py` | Add a functional test that sweeps funds to uppercase bech32 and uppercase P2MR recipients without an amount. | [FND-123473](https://shrincs.review/findings/FND-123473/) |