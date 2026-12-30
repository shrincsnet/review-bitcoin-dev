# Changes and sources — Harden P2MR demo script: strict block-count parsing and mine-cmd cleanup

The demo's next_block() treats JSON true as equal to height 1 and leaves the --mine-cmd shell running if only the Python process is terminated. Validate that replies are plain ints (rejecting bools) and run the mining command in its own process group, forwarding termination to it.

| File | Reason | Findings |
| --- | --- | --- |
| `contrib/p2mr/demo.py` | Require getblockcount replies to be exactly int (not bool) and exit with a clear message otherwise. | [FND-340539](https://shrincs.review/findings/FND-340539/) |
| `contrib/p2mr/demo.py` | Start --mine-cmd in its own process group and kill that group on SIGTERM/SIGINT or any exit path. | [FND-340561](https://shrincs.review/findings/FND-340561/) |
| `contrib/p2mr/test_demo.py` | Add unit tests for the strict height check and the process-group cleanup helpers. | [FND-340539](https://shrincs.review/findings/FND-340539/) · [FND-340561](https://shrincs.review/findings/FND-340561/) |