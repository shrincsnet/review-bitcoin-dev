# Changes and sources — Qualify the block CPU worst-case figures in the P2MR PQC doc

The doc's 28x-377x bound assumes every signature check uses a distinct signature. Under the 50-unit tapscript debit, one signature can be reused for about 80,000 checks per block, and the record's own timings then give roughly 47 s of block CPU. The 65-unit figure should also be relabelled as the distinct 64-byte-signature case.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Label the existing block CPU estimate as the distinct-signature case and add the repeated-check worst case at 50 weight units per check (about 80,000 checks per block). | [FND-094809](https://shrincs.review/findings/FND-094809/) · [FND-096033](https://shrincs.review/findings/FND-096033/) |