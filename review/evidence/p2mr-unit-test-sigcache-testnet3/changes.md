# Changes and sources — Close two unit-test gaps in p2mr_tests: signature-cache message size and testnet3 Tripwire

Removing the message-size commitment from the cache entry passes every current unit test, and the Tripwire-on-every-network test skips ChainType::TESTNET. Add both tests so regressions in either area fail.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p2mr_tests.cpp` | New test splits identical bytes differently between message and signature and requires the SHRINCS and P-521 cache entries to differ, which fails if the message size is no longer hashed. | [FND-330192](https://shrincs.review/findings/FND-330192/) |
| `src/test/p2mr_tests.cpp` | The Tripwire test now also checks the testnet3 chain parameters against the default Tripwire script. | [FND-332537](https://shrincs.review/findings/FND-332537/) |