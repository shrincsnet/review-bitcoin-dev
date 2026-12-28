# Recorded evidence — Reject non-ranged addr() descriptors during external signer setup

Question: Should SetupDescriptorScriptPubKeyMans skip non-ranged descriptors from an external signer, as importdescriptors already does?

## FND-304813 — External signer setup activates a non-ranged P2MR addr() descriptor and overwrites the BECH32M manager

- Severity: **low** · Reviews: 3
- Full record: [FND-304813](https://shrincs.review/findings/FND-304813/)

At bitcoin-dev d8b78453, SetupDescriptorScriptPubKeyMans imports a signer's top-level addr() descriptor without the IsRange check importdescriptors enforces; a P2MR addr() reports BECH32M and overwrites m_external_spk_managers[BECH32M], whose non-ranged manager cannot issue addresses.

### What is happening

In the external-signer branch of `SetupDescriptorScriptPubKeyMans` (`wallet.cpp`
L3685-3723), each `getdescriptors` string is parsed (L3705) and activated when
`GetOutputType()` is non-null (L3710-3717) with no `IsRange()` test. If the signer
lists `addr(<bech32m P2MR address>)` after `tr(...)`, the P2MR entry has type
`BECH32M` and `LoadActiveScriptPubKeyMan` sets `m_external_spk_managers[BECH32M] =
spk_man` (L3752-3767) with no check for the existing manager, replacing the Taproot
one; `CreateNew` accepts the non-ranged descriptor because `TopUpWithDB` sets
`new_range_end = 1` (`scriptpubkeyman.cpp` L1124-1127).

### Why it matters

The replacement is non-ranged, so `CanGetAddresses()` is false (`scriptpubkeyman.cpp`
L1238-1245) and `GetNewDestination` returns "No addresses available" (L934-939);
`getnewaddress("bech32m")` fails. No funds are lost and only an external signer
returning such a descriptor triggers it, so low.
