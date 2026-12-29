# Recorded evidence — Fix exportwatchonlywallet handling of unused() and internal descriptors

Question: Should exportwatchonlywallet skip script-less unused(KEY) descriptors and keep the internal flag of non-ranged change descriptors?

## FND-128163 — exportwatchonlywallet keeps an unused(KEY) descriptor and marks a non-ranged change address as receive

- Severity: **low** · Reviews: 3
- Full record: [FND-128163](https://shrincs.review/findings/FND-128163/)

The exported watch-only wallet contains the unused() descriptor made by addhdkey, which importdescriptors refuses for wallets without private keys. A non-ranged descriptor imported as internal is change in the source wallet and a receive address with an empty label in the export.

### What is happening

This is about the wallet of the SHRINCSNET node, not about SHRINCS itself. `exportwatchonlywallet` copies every descriptor of a wallet into a new wallet without private keys. It copies an `unused(KEY)` descriptor as well, so the new wallet holds something the import command would have refused. It also adds every non-ranged descriptor as if it were external, so a change address of the source wallet becomes a receive address with an empty label in the exported one.

### Why it matters

A little. The exported wallet is in a state the wallet's own import rule does not allow, and it reports change as received payments: `listreceivedbyaddress` and the `ischange` field differ between the two wallets for the same address. Balances and tracking are right. No rule of the network is affected.
