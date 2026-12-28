# Reproduction — Fix P2MR input handling in ProduceSignature, ProcessPSBT and signrawtransactionwithkey

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/rpc/rawtransaction.cpp`

## Cited source locations

- `src/rpc/rawtransaction.cpp:173-236` (`ProcessPSBT`) — FND-147390
- `src/script/sign.cpp:655-660` (`SignStep`) — FND-147390
- `src/script/sign.cpp:800-808` (`ProduceSignature`) — FND-147390
- `src/rpc/rawtransaction.cpp:214-238` (`ProcessPSBT`) — FND-148441
- `src/rpc/rawtransaction.cpp:2124-2167` (`descriptorprocesspsbt`) — FND-148441
- `src/script/sign.cpp:655-660` (`SignStep`) — FND-148441
- `src/rpc/rawtransaction.cpp:734-743` — FND-268767
- `src/rpc/rawtransaction.cpp:784-820` — FND-268767
- `src/script/sign.cpp:644-660` — FND-268767
- `src/script/sign.cpp:747-819` — FND-268767
- `src/script/sign.cpp:1008-1012` — FND-268767
- `src/script/sign.cpp:1027-1093` — FND-268767
- `doc/p2mr-pqc.md:30-39` — FND-268767
- `doc/p2mr-pqc.md:300-308` — FND-268767
- `src/script/solver.cpp:155-183` — FND-268767

## Suggested fix for FND-147390

In ProduceSignature (src/script/sign.cpp, lines 800-805), handle non-P2SH P2MR alongside Taproot so sigdata.witness is set to true even when unsigned, allowing SignPSBTInput to populate witness_utxo and RemoveUnnecessaryTransactions to drop non_witness_utxo consistently.

## Suggested fix for FND-148441

In `RemoveUnnecessaryTransactions`, keep `non_witness_utxo` whenever a finalized witness version 1 or 2 input lacks `sighash_type` unless witness verification confirms no signature sets `SIGHASH_ANYONECANPAY`, and check explicit `sighashtype` arguments against finalized inputs in `ProcessPSBT`.

## Suggested fix for FND-268767

Reject amount == MAX_MONEY for a SegWit prevtxs input before signing, or extend the check at src/script/sign.cpp lines 1071-1074 to witness-program inputs rather than only non-empty scriptWitness. Keep the Missing amount RPC error on this path.
