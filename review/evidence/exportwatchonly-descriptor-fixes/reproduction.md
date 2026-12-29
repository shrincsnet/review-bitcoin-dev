# Reproduction — Fix exportwatchonlywallet handling of unused() and internal descriptors

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `doc/p2mr-pqc.md:306-308` (`Limits: what the node wallet does`) — FND-128163

## Suggested fix for FND-128163

Skip descriptors without scripts when exporting, or apply the import rule to them; and pass the descriptor's own internal flag to `AddWalletDescriptor` for non-active descriptors too, instead of a fixed `false`.
