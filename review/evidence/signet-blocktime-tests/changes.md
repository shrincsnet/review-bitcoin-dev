# Changes and sources — Add tests for -signetblocktime acceptance, scoping and miner scheduling

Only rejections of -signetblocktime are tested, so removing the line that stores an accepted value passes all tests. Add tests for the accepted value, P2MR activation on a custom signet, non-signet behavior and miner interval scheduling.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/data/util/bitcoin-util-test.json` | Adds regtest getchainparams cases with a valid (150) and an invalid (11) -signetblocktime that must match the unchanged regtest output, proving the option is only read on custom signet. | [FND-336977](https://shrincs.review/findings/FND-336977/) |