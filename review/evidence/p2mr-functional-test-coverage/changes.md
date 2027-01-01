# Changes and sources — Extend feature_p2mr.py with Tripwire rebuild and non-32-byte decodescript checks

The functional test checks Tripwire height only after a same-datadir restart and a reorg. It never checks a node that syncs from scratch or reindexes. It also never checks decodescript on non-32-byte witness v2 scriptPubKeys after activation. Adding both closes two coverage gaps in the same test file.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p2mr_tests.cpp` | Check that 20-, 31- and 33-byte witness v2 programs are classified as witness_unknown (and not P2MR), and that the type prints as witness_unknown. | [FND-375081](https://shrincs.review/findings/FND-375081/) |