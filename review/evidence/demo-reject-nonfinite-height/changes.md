# Changes and sources — Reject non-integer getblockcount replies in the P2MR demo script

json.loads accepts NaN and Infinity, so next_block either returns immediately (NaN never equals itself) or waits forever (Infinity equals itself). Validate that the reply is a real int, not a bool, and abort otherwise.

| File | Reason | Findings |
| --- | --- | --- |
| `contrib/p2mr/demo.py` | Added a block_count helper that exits with an error unless getblockcount returns a real integer (not a float such as NaN or Infinity, and not a bool), and used it for both height reads in next_block. | [FND-336877](https://shrincs.review/findings/FND-336877/) |