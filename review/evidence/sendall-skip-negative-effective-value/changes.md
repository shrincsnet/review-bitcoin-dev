# Changes and sources — Skip outputs in sendall send_max whose ancestor bump fee exceeds their value

Today sendall compares an output only to its own input fee. It sweeps a 2,000 sat output under a low-fee parent and the recipient ends up with less (29,399 sat less under one stateless SHRINCS parent). The wallet already computes the effective value of each output in `AvailableCoins`, so sendall should use that value and drop outputs where it is not positive.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Documents the sendall send_max behaviour with low-fee unconfirmed parents, since the wallet code was not available to fix. | [FND-117031](https://shrincs.review/findings/FND-117031/) |