# Changes and sources — Document option constraints and fix the CHECKSIGADD comment

-signetblocktime must be in 1..1209600 and divide 1209600, but neither the help text nor the doc example says so. -testp2mrtripwirekey changes consensus rules and leaves a persisted marker coin, but the help text has no warning. The OP_CHECKSIGADD comment says Tapscript only, while the guard also admits both P2MR leaf versions.

| File | Reason | Findings |
| --- | --- | --- |
| `src/chainparamsbase.cpp` | Help text now states the signetblocktime range and divisibility rule, and warns that the tripwire key changes consensus and must not change on an existing datadir after tripping. | [FND-276037](https://shrincs.review/findings/FND-276037/) · [FND-271539](https://shrincs.review/findings/FND-271539/) |
| `doc/p2mr-pqc.md` | The signet example now states the signetblocktime constraints, and the tripwire key section warns about the persisted marker coin. | [FND-291755](https://shrincs.review/findings/FND-291755/) · [FND-271539](https://shrincs.review/findings/FND-271539/) |
| `src/script/interpreter.cpp` | The OP_CHECKSIGADD comment now matches its guard, which rejects only BASE and WITNESS_V0. | [FND-163282](https://shrincs.review/findings/FND-163282/) |