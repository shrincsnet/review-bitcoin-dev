# Changes and sources — Fall back to hash-key lookup in BlockFilterIndex::ReadFilterHeader

ReadFilterHeader only queries the height key. After a reorg and an unclean shutdown before the best-block marker advances, startup can fail or the rewind assertion can crash. Route the read through the shared lookup helper that already falls back to the hash key, and add a regression test.

| File | Reason | Findings |
| --- | --- | --- |
| `src/index/blockfilterindex.cpp` | ReadFilterHeader now uses the shared height-then-hash lookup so headers of blocks reorganized out of the height index are still found during init and rewind. | [FND-031201](https://shrincs.review/findings/FND-031201/) |