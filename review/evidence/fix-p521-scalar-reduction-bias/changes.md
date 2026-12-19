# Changes and sources — Correct bias, uniformity and rejection-probability statements for P-521 scalar derivation

Several statements about scalar derivation mix up different statistical measures. The maximum relative bias is r/2^1024 (2^-503.148), not (n-r)/2^1024. The exact total variation is about 2^-506.504. The HKDF-Expand uniformity claim contradicts its own 512-bit support bound. The 521-bit mask has rejection probability d/2^521, and three 522-bit trials occur with probability about 1/8.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | States the exact maximum relative bias (r/2^1024, about 2^-503.148) and total variation distance (about 2^-506.5) of the 1024-bit reduction instead of calling it negligible. | [FND-105083](https://shrincs.review/findings/FND-105083/) · [FND-105429](https://shrincs.review/findings/FND-105429/) |
| `test/functional/test_framework/crypto/p521.py` | Makes the nonce-derivation comment give both statistical quantities and say which metric each one is. | [FND-105083](https://shrincs.review/findings/FND-105083/) · [FND-105429](https://shrincs.review/findings/FND-105429/) |