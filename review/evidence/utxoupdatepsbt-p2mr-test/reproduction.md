# Reproduction — Add utxoupdatepsbt test for confirmed P2MR input

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/rpc_utxoupdatepsbt_p2mr.py`

## Cited source locations

- `src/rpc/rawtransaction.cpp:194-205` (`ProcessPSBT: inputs not found in the txindex or mempool get witness_utxo from the UTXO set when IsSe`) — FND-338441
- `src/script/sign.cpp:1008-1025` (`IsSegWitOutput: true for a witness program of any version (L1012) and for P2SH of one the provider k`) — FND-338441

## Suggested fix for FND-338441

A test that confirms a P2MR output on a node without a transaction index and checks that utxoupdatepsbt
attaches it. The one written here passes on the pinned code and fails under every change tried.
