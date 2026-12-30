# Changes and sources — Add Merkle high-bit mutation and two-distinct-P-521-key hybrid test cases

Today's tests flip only the first Merkle node, and every hybrid leaf reuses one P-521 key. Add a branch-index-4 mutation case and a two-key hybrid leaf with a valid spend and a swapped-signature spend.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr.py` | Adds a case that changes the 0x10 bit of control byte 134 (a later Merkle branch node) and expects a witness program hash mismatch, alongside the existing first-node mutation. | [FND-329909](https://shrincs.review/findings/FND-329909/) |
| `test/functional/feature_p2mr.py` | Adds a 0xc2 leaf with two hybrid keys carrying distinct P-521 keys, with one valid spend, one that reuses the first P-521 key for the second key, and one with the second P-521 signature altered. | [FND-331073](https://shrincs.review/findings/FND-331073/) |