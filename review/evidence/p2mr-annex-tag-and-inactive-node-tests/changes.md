# Changes and sources — Test trailing 0x51 control block and mempool rejection on non-activating node

A mask on bit 0 in the annex tag check would reject the valid [script, 0x51] spend at leaf version 0x50, and no test catches it. Separately, node 2 never activates P2MR but is never asked to accept or reject a witness v2 spend into its mempool. This PR adds both cases.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Document that only a last element starting with 0x50 is an annex, so a trailing 0x51 control byte is not mistaken for one. | [FND-330020](https://shrincs.review/findings/FND-330020/) |