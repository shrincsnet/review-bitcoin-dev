# Changes and sources — Count the persistent ConnectBlock overlay in dbcache accounting

The overlay keeps about 14 MiB of pool chunks plus its bucket array after Flush(false). FlushStateToDisk and GetCoinsCacheSizeState count only CoinsTip().DynamicMemoryUsage(), so real chainstate heap use is undercounted. The change adds the overlay's usage to the accounting and adds a test.

| File | Reason | Findings |
| --- | --- | --- |
| `src/validation.h` | Add an accessor on CoinsViews that reports the memory retained by the persistent ConnectBlock overlay. | [FND-140924](https://shrincs.review/findings/FND-140924/) |
| `src/validation.cpp` | Add the overlay's retained memory to the cache usage figure used to decide when to flush, so dbcache accounting no longer undercounts. | [FND-140924](https://shrincs.review/findings/FND-140924/) |