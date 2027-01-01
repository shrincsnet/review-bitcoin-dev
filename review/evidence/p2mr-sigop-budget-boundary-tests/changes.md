# Changes and sources — Add sigop validation weight budget boundary tests for P2MR 0xc2 leaves

The P2MR functional tests never exercise the sigop validation weight budget or the associated script error, even though the checksig evaluation debits the budget before dispatching on key type. Add two functional cases on a 0xc2 leaf that use unknown-prefix public keys: one that sits exactly at the budget limit and passes, and one with an extra signature-bearing checksig that exceeds the budget and fails with the validation-weight error.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr.py` | Adds a 30-checksig 0xc2 leaf with unknown-prefix keys and two cases, one exactly at the floor((witness size + 50) / 50) budget (accepted by consensus) and one a single signature check past it (rejected with the validation weight error). | [FND-375080](https://shrincs.review/findings/FND-375080/) |