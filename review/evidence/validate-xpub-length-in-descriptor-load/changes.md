# Changes and sources — Validate serialized xpub length before decoding in LoadDescriptorWalletRecords

The stored byte vector is resized to its CompactSize prefix and then passed to CExtPubKey::Decode without a size check. A short record can cause out-of-bounds reads and silently corrupt the DescriptorCache. The loader should reject records of the wrong length or with an invalid decoded key as database corruption.

| File | Reason | Findings |
| --- | --- | --- |
| `src/wallet/walletdb.cpp` | Reject descriptor cache xpub records that are not exactly 74 bytes or decode to an invalid public key, instead of decoding from a short buffer. | [FND-021755](https://shrincs.review/findings/FND-021755/) |