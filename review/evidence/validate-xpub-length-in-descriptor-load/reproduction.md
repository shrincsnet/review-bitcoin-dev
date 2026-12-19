# Reproduction — Validate serialized xpub length before decoding in LoadDescriptorWalletRecords

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/wallet/walletdb.cpp`

## Cited source locations

- `src/script/interpreter.cpp:1-30` (`SHRINCSNET node context in bitcoin-dev`) — FND-021755

## Suggested fix for FND-021755

Verify that the deserialized byte vector has exact length 74 before calling the decoder, and validate that the decoded public key is valid, returning a database corruption error otherwise.
