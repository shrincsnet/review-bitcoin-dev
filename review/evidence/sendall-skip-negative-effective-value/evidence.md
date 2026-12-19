# Recorded evidence — Skip outputs in sendall send_max whose ancestor bump fee exceeds their value

Question: Should sendall with send_max leave out unconfirmed outputs whose value does not cover their own input fee plus the ancestor bump fee?

## FND-117031 — sendall send_max keeps an unconfirmed output whose ancestor bump fee is larger than its value

- Severity: **low** · Reviews: 2
- Full record: [FND-117031](https://shrincs.review/findings/FND-117031/)

The send_max check of sendall compares an output only with the fee of its own input and ignores the ancestor bump fee the wallet charges for it. A 2,000 sat unconfirmed output under a low-fee parent is swept and the recipient gets less: 29,399 sat less under one stateless SHRINCS parent.

### What is happening

This is about the wallet of the SHRINCSNET node, not about SHRINCS itself. When an output's parent transaction is unconfirmed and pays a low feerate, the wallet adds a bump fee so that parent and sweep together reach the chosen feerate. The `send_max` check does not count that bump fee. An output worth 2,000 sat that costs 30,000 sat or more in bump fee is still swept, and the bump fee is taken from the amount sent.

### Why it matters

A little. The recipient of the sweep gets less than if the output had been left behind, which is the opposite of what the option is for. If the confirmed funds are smaller than the bump fee, the sweep is refused. Transactions with SHRINCS signatures are large, so such bump fees are larger there. No rule of the network is affected.
