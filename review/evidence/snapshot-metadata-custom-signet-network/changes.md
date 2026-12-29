# Changes and sources — Handle unknown network magic when unserializing snapshot metadata

On a custom signet, GetNetworkForMagic returns nullopt for the node's own magic, and the code then calls value() on it when reading a snapshot header with a built-in magic. Check has_value() and fall back to a label such as "custom signet" or the hex magic, so the mismatch throws a normal std::ios_base::failure.

| File | Reason | Findings |
| --- | --- | --- |
| `src/node/utxo_snapshot.h` | Check that the node's network is known before reading it, and use "custom signet" in the error message otherwise. | [FND-159171](https://shrincs.review/findings/FND-159171/) |
| `src/test/validation_chainstatemanager_tests.cpp` | Add a test that reads a snapshot header with a built-in magic using an unrecognized node magic and expects std::ios_base::failure. | [FND-159171](https://shrincs.review/findings/FND-159171/) |