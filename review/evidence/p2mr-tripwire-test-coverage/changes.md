# Changes and sources — Cover hash type and annex tripwire spends and add missing mempool checks in test_tripwire

test_tripwire only trips the Tripwire with a SIGHASH_DEFAULT signature and no annex. Three spends are mined without the mempool check that the file header promises. Add the missing variants and checks.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr.py` | Adds a P-521 ECC-leaf spend with an annex, which no test covered. | [FND-294302](https://shrincs.review/findings/FND-294302/) |
| `test/functional/feature_p2mr.py` | Header now says only test_cases spends get both the mempool and block checks, while test_tripwire mines its spends directly. | [FND-299299](https://shrincs.review/findings/FND-299299/) |