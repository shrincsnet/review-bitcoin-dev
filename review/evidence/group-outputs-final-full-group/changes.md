# Changes and sources — Only skip the last output group under avoid-partial-spends when it is actually partial

With avoid-partial-spends, a script whose UTXO count is an exact multiple of 100 loses its full final group, which can leave only the first group selectable. Check that the last group is partial before skipping it, and add a wallet unit test for the exact-multiple case.

| File | Reason | Findings |
| --- | --- | --- |
| `src/wallet/spend.cpp` | Skip the last output group under avoid-partial-spends only when it holds fewer than the maximum number of entries, so full final groups stay selectable. | [FND-332391](https://shrincs.review/findings/FND-332391/) |
| `src/wallet/test/spend_tests.cpp` | Add a test that 100 and 200 coins to one script keep all full groups, while 101 coins still drops the partial group. | [FND-332391](https://shrincs.review/findings/FND-332391/) |