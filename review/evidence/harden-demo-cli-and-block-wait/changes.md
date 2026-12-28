# Changes and sources — Harden P2MR demo RPC wrapper and block-wait loop

Four small defects in the demo's RPC helper and next_block loop. A reorg or a type change in the getblockcount reply can end the wait early. An all-decimal txid crashes the int(txid, 16) call. An empty --cli value runs the RPC method name from PATH. All four are fixed together in one file.

| File | Reason | Findings |
| --- | --- | --- |
| `contrib/p2mr/demo.py` | Reject an empty or blank --cli value before any call and point operators to a config file or cookie for credentials. | [FND-274970](https://shrincs.review/findings/FND-274970/) |
| `contrib/p2mr/demo.py` | Only parse JSON objects and arrays; return other output as text so an all-digit txid is not turned into an integer. | [FND-274825](https://shrincs.review/findings/FND-274825/) |
| `contrib/p2mr/demo.py` | Convert the block height to an int with a clear error, and wait until it is strictly above the starting height, which also covers a lowered tip. | [FND-270811](https://shrincs.review/findings/FND-270811/) · [FND-287823](https://shrincs.review/findings/FND-287823/) |
| `contrib/p2mr/test_demo.py` | Add unit tests for an empty --cli, an all-digit txid, a string-typed height and a lowered tip. | [FND-270811](https://shrincs.review/findings/FND-270811/) · [FND-287823](https://shrincs.review/findings/FND-287823/) · [FND-274825](https://shrincs.review/findings/FND-274825/) · [FND-274970](https://shrincs.review/findings/FND-274970/) |