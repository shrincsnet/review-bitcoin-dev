# Changes and sources — Keep RBF-replaced transactions in the compact-block ring on submitpackage

When submitpackage replaces a P2MR/SHRINCS transaction, the old transaction is removed without being forwarded to the ring. A later compact block then has to request the large witness again. Forward the replaced list to the peer manager, or populate the ring from a shared removal notification, so both acceptance paths behave the same.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Document that submitpackage RBF replacements are not forwarded to the compact-block extra-transactions pool, so large replaced P2MR/SHRINCS transactions need a getblocktxn round trip. | [FND-322036](https://shrincs.review/findings/FND-322036/) |