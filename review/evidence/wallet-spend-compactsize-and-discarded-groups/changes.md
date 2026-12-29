# Changes and sources — Fix wallet transaction sizing and discarded-group accounting in spend.cpp

With 252 recipients plus change, the output-count CompactSize grows from 1 to 3 bytes after the fee is computed, which triggers an internal-bug error. Under m_avoid_partial_spends, rejected positive-effective-value groups are added to the discarded list twice, so coin selection spuriously reports insufficient funds. Both bugs are in wallet/spend.cpp and are fixed together.

| File | Reason | Findings |
| --- | --- | --- |
| `src/wallet/spend.cpp` | Add the extra CompactSize bytes of the output count to the change output size so the change fee is not underestimated at 252 recipients plus change. | [FND-123469](https://shrincs.review/findings/FND-123469/) |
| `src/wallet/spend.cpp` | Only append rejected groups to the discarded list when processing the full group map, so positive-only groups are not recorded twice. | [FND-123471](https://shrincs.review/findings/FND-123471/) |
| `src/wallet/test/spend_tests.cpp` | Add a test creating a transaction with 252 recipients plus change and checking the paid fee covers the final virtual size. | [FND-123469](https://shrincs.review/findings/FND-123469/) |