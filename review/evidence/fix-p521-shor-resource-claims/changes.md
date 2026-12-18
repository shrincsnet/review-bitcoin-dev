# Changes and sources — Correct P-521 Shor qubit-ratio and Toffoli-count statements

Three resource statements contradict their own numbers. The RNS design gives a qubit ratio of 1.588x, not about 2x. The 2,082 and 4,164 Toffoli counts do not hold for classical constants. The Mersenne rotation saving is about 24.9%, not under 1%.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Adds a Limits note that restricts the qubit-ratio claim to the linear formulas and adds the RNS circuit at 1.588x. | [FND-098280](https://shrincs.review/findings/FND-098280/) |
| `doc/p2mr-pqc.md` | Scopes the 2,082 and 4,164 Toffoli counts to quantum addends and lists the classical-constant counts for c = 0, 1 and 2^520. | [FND-098298](https://shrincs.review/findings/FND-098298/) |
| `doc/p2mr-pqc.md` | Replaces the sub-1% finalization cap with the computed 24.9043% / 12.3803% rotation saving and reports the p-r NOT term at 0.0240% separately. | [FND-098411](https://shrincs.review/findings/FND-098411/) |