# Changes and sources — Harden contrib/p2mr/demo.py checks and block waiting

Replace the confirmation assert with an explicit non-zero exit so it survives python -O. Query the chain from getblockchaininfo and refuse to run outside regtest or signet, since the script uses public fixed keys. Record the block height before broadcasting and wait for the tip to exceed it, so a block mined in between does not cause an extra wait.

| File | Reason | Findings |
| --- | --- | --- |
| `contrib/p2mr/demo.py` | Exit unless the chain is regtest or signet, use an explicit exit instead of assert for the confirmation check, and wait for a block relative to a height saved before broadcasting. | [FND-329719](https://shrincs.review/findings/FND-329719/) · [FND-330047](https://shrincs.review/findings/FND-330047/) · [FND-330084](https://shrincs.review/findings/FND-330084/) |
| `doc/p2mr-pqc.md` | Document that the demo script only runs on regtest or signet. | [FND-330084](https://shrincs.review/findings/FND-330084/) |