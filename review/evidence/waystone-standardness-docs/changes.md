# Changes and sources — Document release bounds and annex relay policy in Waystone

bip-waystone.md says un-upgraded nodes relay payments to witness v2 outputs without naming a release. Those payments are standard only from Bitcoin Core 0.19.0. The spec also gives no relay guidance on P2MR annexes, which stay malleable under SIGHASH_ANYONECANPAY, although IsWitnessStandard already rejects them.

| File | Reason | Findings |
| --- | --- | --- |
| `src/policy/policy.cpp` | Comment-only change documenting why P2MR annexes must stay non-standard: SIGHASH_ANYONECANPAY does not cover annexes, so they are malleable on unsigned co-inputs. | [FND-364479](https://shrincs.review/findings/FND-364479/) |