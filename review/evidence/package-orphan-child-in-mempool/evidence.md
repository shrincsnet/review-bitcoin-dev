# Recorded evidence — Avoid Assume(false) when a 1p1c package child is already in the mempool

Question: Should orphan 1p1c package selection and ProcessPackageResult handle a child that is already in the mempool without asserting?

## FND-134901 — ProcessPackageResult reaches Assume(false) when an orphanage child is already in the mempool

- Severity: **low** · Reviews: 2
- Full record: [FND-134901](https://shrincs.review/findings/FND-134901/)

Confirmed: an orphan child that enters the mempool through a non-P2P path stays in TxOrphanage, and a peer re-sending a reconsiderable-rejected witness variant of its parent then selects it for 1p1c package evaluation, which returns MEMPOOL_ENTRY and executes Assume(false) in ProcessPackageResult.

### What is happening

This finding is about the node's package-relay path, used by P2MR spends for fee bumping; the code is inherited node code. `AlreadyHaveTx` is consulted only for the transaction received - the parent. The child is chosen by `Find1P1CPackage` from TxOrphanage, with no mempool check on it. The stores diverge because an orphanage entry is erased on mempool admission only by `MempoolAcceptedTx`, called only from the P2P path (`ProcessValidTx`); RPC submission, wallet broadcast and reorg re-admission never reach it. So: a child is orphaned, enters the mempool through a non-P2P path, and stays in the orphanage; a peer re-sends a reconsiderable-rejected witness variant of its parent; the child is packaged, evaluation reports MEMPOOL_ENTRY for it, and the assertion executes.

### Why it matters

With `ABORT_ON_FAILED_ASSUME` (debug and fuzzing builds) the failed `Assume` aborts the node, and a peer can trigger it once that state exists. On release builds it is a no-op, but the child gets no orphanage cleanup and the stale entry lingers until expiry. Evaluation itself stays correct; no consensus, policy or funds impact. Severity is low.
