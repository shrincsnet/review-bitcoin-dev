# Reproduction — Reject non-ranged addr() descriptors during external signer setup

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/wallet/wallet.cpp`

## Cited source locations

- `src/script/descriptor.cpp:2549-2556` (`addr() accepted only at TOP context and returns AddressDescriptor`) — FND-304813
- `src/script/descriptor.cpp:1171-1177` (`AddressDescriptor::GetOutputType delegates to OutputTypeFromDestination`) — FND-304813

## Suggested fix for FND-304813

Test `IsRange()` in the external-signer loop before activating a descriptor, or reject
an `AddressDescriptor` for an active BECH32M slot when a ranged manager exists.
