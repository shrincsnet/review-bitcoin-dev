# Recorded evidence — Validate serialized xpub length before decoding in LoadDescriptorWalletRecords

Question: Should LoadDescriptorWalletRecords check that the stored xpub is exactly 74 bytes before calling CExtPubKey::Decode?

## FND-021755 — bitcoin-dev LoadDescriptorWalletRecords calls CExtPubKey::Decode without checking ser_xpub.size()

- Severity: **low** · Reviews: 3
- Full record: [FND-021755](https://shrincs.review/findings/FND-021755/)

In shrincsnet/bitcoin-dev, LoadDescriptorWalletRecords deserializes ser_xpub via value >> ser_xpub (which resizes it to the CompactSize prefix) and passes ser_xpub.data() directly to CExtPubKey::Decode without checking size == 74, causing OOB reads and silent DescriptorCache corruption.

### What is happening

The loader pre-allocates a 74-byte vector and then deserializes the database value into it using the stream extraction operator. In this codebase, vector deserialization clears and resizes the vector to whatever length prefix appears in the stream. The loader never checks that the resulting vector actually has 74 bytes before passing its raw data pointer to the fixed-size extended-key decoder.

### Why it matters

Yes. If a cached descriptor key record is empty or shorter than 74 bytes due to corruption or tampering, the decoder unconditionally reads 74 bytes past the logical end of the vector, triggering undefined behavior and an out-of-bounds container read crash under AddressSanitizer. Without sanitizer checks, it reads stale or zeroed memory and silently installs a corrupted extended public key into the descriptor cache while reporting a clean wallet load.
