# Recorded evidence — Reject compact scripts whose decompression fails

Question: Should the compact script deserializer fail loading when DecompressScript reports an invalid payload, instead of producing an empty spendable script?

## FND-128036 — Unser discards DecompressScript's failure result; off-curve 0x04/0x05 becomes an empty, spendable script

- Severity: **low** · Reviews: 3
- Full record: [FND-128036](https://shrincs.review/findings/FND-128036/)

The compact script deserializer ignores the decompressor's false return, so a 0x04/0x05 payload with an off-curve x-coordinate loads as an empty, anyone-can-spend scriptPubKey instead of throwing. The unchecked fixed-size copy never leaves the 33-byte prevector object.

### What is happening

The deserializer discards that boolean. A 0x04/0x05 payload with an off-curve x-coordinate therefore deserializes "successfully" while leaving the output script exactly as the caller supplied it. Every in-tree caller supplies a fresh output, so the coin or undo entry gets an empty scriptPubKey. An empty scriptPubKey is not flagged unspendable and passes verification for any scriptSig leaving a truthy stack item, so anyone can spend it. The oversized-script branch substitutes OP_RETURN instead, which is unspendable.

### Why it matters

The node never writes such a payload: compressing an uncompressed-key script requires a fully valid key. Reaching the path needs crafted or corrupted on-disk chainstate or undo data, and the snapshot loader rejects it through its content hash. It is fail-open deserialization of malformed data, not a remote path. The separate bounds concern is not real: the fixed-size buffer holds 20 or 32 bytes inside its own 33-byte object, so a short input reads indeterminate bytes but never leaves the object.
