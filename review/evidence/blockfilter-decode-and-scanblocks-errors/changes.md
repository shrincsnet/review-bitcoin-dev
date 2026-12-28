# Changes and sources — Reject malformed GCS filters and surface failed filter lookups in scanblocks

Filter decoding currently accepts filters with non-zero padding bits and with codes at or above N times M, so different byte strings decode the same way. scanblocks also never waits for the filter index to sync and ignores LookupFilterRange failures, returning completed: true after skipping up to 10,001 blocks. Tighten decoding and raise RPC errors on lookup failure.

| File | Reason | Findings |
| --- | --- | --- |
| `src/blockfilter.cpp` | Decoding now throws on any value at or above N*M and on non-zero bits in the unused tail of the last byte, so only the canonical encoding is accepted. | [FND-128069](https://shrincs.review/findings/FND-128069/) |
| `src/test/blockfilter_tests.cpp` | Adds tests for the 01 00 00 00 / 01 00 00 0f pair and for an out-of-range code. | [FND-128069](https://shrincs.review/findings/FND-128069/) |