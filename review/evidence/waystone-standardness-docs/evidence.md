# Recorded evidence — Document release bounds and annex relay policy in Waystone

Question: Should bip-waystone.md name the Bitcoin Core release that first relays witness v2 payments and recommend that relay nodes reject P2MR annexes?

## FND-373167 — Payments to witness version 2 outputs became standard only in Bitcoin Core 0.19.0

- Severity: **informational** · Reviews: 3
- Full record: [FND-373167](https://shrincs.review/findings/FND-373167/)

bip-waystone.md L172 says un-upgraded Core nodes can relay payments to witness v2 outputs, naming no release. Paying a 32-byte v2 program fails output standardness in 0.13.1-0.18.1 and is standard from 0.19.0; spends stay non-standard in all tags. The relay half needs a release bound.

### What is happening

This finding concerns the Waystone proposal's compatibility section, not SHRINCS itself. The relay half of that sentence is not true of every Bitcoin Core release that enforces BIP 141. A transaction whose output is a 32-byte witness version 2 program fails output standardness in 0.13.1 through 0.18.1 and is not relayed; it becomes standard in 0.19.0, when the output-side check stopped rejecting unknown witness versions. The spend half holds in every one of those releases, so only the relay half needs a release bound.

### Why it matters

The sentence is the document's only statement about un-upgraded node behaviour, and its own rationale is that uneven relay would make deposits to migrated wallets propagate unevenly. Read as written, an implementer or wallet author may assume that any node enforcing BIP 141 relays a payment to a new address. A payer running 0.18.1 or earlier cannot relay that payment at all, so the sentence overstates the promised compatibility.

## FND-364479 — Wayscript SIGHASH_ANYONECANPAY leaves unsigned P2MR input annexes malleable without policy guidance

- Severity: **low** · Reviews: 2
- Full record: [FND-364479](https://shrincs.review/findings/FND-364479/)

Under bip-wayscript.md (L104, L248-271), SIGHASH_ANYONECANPAY omits sha_annexes, letting third parties attach or mutate an annex on an unsigned P2MR co-input; unlike bitcoin-dev IsWitnessStandard (policy.cpp L324-330), Wayscript/Waystone omit a mempool annex ban recommendation.

### What is happening

When every signed input in a transaction uses `SIGHASH_ANYONECANPAY` alongside an unsigned P2MR input (such as a hashlock leaf), no signature covers the unsigned input's annex. Neither Wayscript nor Waystone states that relay nodes should keep rejecting P2MR annexes as non-standard to prevent third-party annex insertion or mutation.

### Why it matters

Without a mempool annex ban, a relay peer or miner can stuff arbitrary annex bytes onto the unsigned input without breaking any signature, changing the transaction weight, effective feerate, and witness transaction ID (`wtxid`). That enables third-party pinning or fee dilution in relay pools.
