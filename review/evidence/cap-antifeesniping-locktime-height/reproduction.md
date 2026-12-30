# Reproduction — Cap anti-fee-sniping height below the 500,000,000 locktime threshold

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/wallet/spend.cpp`

## Cited source locations

- `src/wallet/spend.cpp:980-1037` (`IsCurrentForAntiFeeSniping and DiscourageFeeSniping`) — FND-337910
- `src/wallet/spend.cpp:1294-1328` (`CreateTransactionInternal anti-fee-sniping call path`) — FND-337910
- `src/chainparams.cpp:123-133` (`ReadSigNetArgs -signetblocktime validation`) — FND-337910
- `src/kernel/chainparams.cpp:521-522` (`SigNetParams spacing assignment`) — FND-337910

## Suggested fix for FND-337910

Cap the automatically assigned height at 499,999,999, or skip height-based anti-fee-sniping above that value. Add boundary tests for the exact threshold, the random rollback, higher heights, and the lagging-tip and explicit-locktime controls.
