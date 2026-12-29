# Recorded evidence — Keep RBF-replaced transactions in the compact-block ring on submitpackage

Question: Should transactions replaced through submitpackage RBF be added to the compact-block extra-transactions ring, as the peer relay path already does?

## FND-322036 — submitpackage RBF replacements omit the old P2MR/SHRINCS transaction from compact-block ring

- Severity: **low** · Reviews: 2
- Full record: [FND-322036](https://shrincs.review/findings/FND-322036/)

Peer-path RBF adds a replaced 0xc2 P2MR/SHRINCS transaction to vExtraTxnForCompact intact, but submitpackage removes it without forwarding the replaced list to the ring. A later compact block requests the old large witness; a ~14 KB multi-input spend is standard.

### What is happening

This finding is about the node implementation, not the SHRINCS signature scheme itself. A replacement accepted through the RPC package submission path removes the old transaction and returns it in the per-transaction replaced list, but the RPC handler copies only its txid into the reply and never forwards the list to the peer manager. The old P2MR/SHRINCS transaction is absent from both the mempool and the ring, so reconstruction cannot fill its slot.

### Why it matters

A node that submitted a large P2MR/SHRINCS multi-input replacement locally will request the old witness with a block-transactions request whenever a miner that still holds the old version mines it, losing the round trip and bandwidth saving the ring provides. Consensus validity and security are unchanged.
