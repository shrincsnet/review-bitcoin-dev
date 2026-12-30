# Recorded evidence — Document parent_descs for received outputs including watched coinbases

Question: Should the wallet RPC help for parent_descs describe it as present on all received outputs, including watched P2MR coinbases, rather than only receive entries?

## FND-334841 — Wallet RPC help excludes parent_descs on watched P2MR coinbases

- Severity: **informational** · Reviews: 2
- Full record: [FND-334841](https://shrincs.review/findings/FND-334841/)

The help limits parent_descs to receive. A watched P2MR coinbase returns its imported parent in listtransactions, listsinceblock and gettransaction details at both 1 confirmation (immature) and 101 confirmations (generate).

### What is happening

This concerns wallet RPC help in the Bitcoin node. For a coinbase paying a watched P2MR address, `listtransactions`, `listsinceblock` and the `details` array of `gettransaction` all include the parent descriptor while the category is `immature` and after it becomes `generate`.

### Why it matters

A wallet audit that checks only `receive` entries for parent descriptors can miss the link between a mining reward and its watch-only import.
