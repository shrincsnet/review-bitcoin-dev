# Changes and sources — Use the standard 40-bit head and correct seed counts in P-521 null-result notes

Several notes keep 41 bits of the first hash where the standard keeps 40, so their counts differ from the standard ones: 1,888 vs 1,898 curves, 57 vs 64 valid seeds, and a timestamp-based count of 5,183,957. The fix recomputes the counts, the 13-torsion census and the bit-520 bound with w=40. It also makes later records cite sources that cover the full standard set.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | Comment-only note recording that the standard seed expansion uses a 40-bit head (bit 520 discarded), so seed counts and censuses must be computed with that width. | [FND-100358](https://shrincs.review/findings/FND-100358/) · [FND-102272](https://shrincs.review/findings/FND-102272/) · [FND-102328](https://shrincs.review/findings/FND-102328/) |