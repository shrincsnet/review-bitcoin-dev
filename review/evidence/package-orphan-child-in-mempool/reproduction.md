# Reproduction — Avoid Assume(false) when a 1p1c package child is already in the mempool

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/validation.h`

## Cited source locations

- `src/validation.cpp:1667-1681` (`MemPoolAccept::AcceptMultipleTransactionsInternal (already-in-mempool branch)`) — FND-134901
- `src/validation.h:225-232` (`MempoolAcceptResult::MempoolTx (MEMPOOL_ENTRY result type)`) — FND-134901

## Suggested fix for FND-134901

Skip in-mempool children in `Find1P1CPackage`; erase the orphanage entry on every mempool admission path; or make `ProcessPackageResult` erase the child on MEMPOOL_ENTRY instead of asserting.
