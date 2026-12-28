# Changes and sources — Apply the dust check when importing mempool fee deltas

importmempool with apply_fee_delta_priority calls PrioritiseTransaction without the dust check that prioritisetransaction applies. An in-mempool 0-fee ephemeral-dust parent can then get a positive modified fee and be mined without its dust-spending child. Apply the same GetDust check under require_standard.

| File | Reason | Findings |
| --- | --- | --- |
| `src/node/mempool_persist.cpp` | Skip fee deltas for dust-bearing transactions (per-transaction and trailing map) under require_standard, matching prioritisetransaction. | [FND-134880](https://shrincs.review/findings/FND-134880/) |
| `test/functional/mempool_ephemeral_dust.py` | Add a functional test showing importmempool leaves an in-mempool ephemeral-dust parent at zero modified fee. | [FND-134880](https://shrincs.review/findings/FND-134880/) |