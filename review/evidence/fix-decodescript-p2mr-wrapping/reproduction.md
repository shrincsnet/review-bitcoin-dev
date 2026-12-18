# Reproduction — Stop decodescript from emitting unspendable wrapper addresses for P2MR leaf scripts

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/rpc/rawtransaction.cpp`
- `test/functional/rpc_decodescript.py`

## Cited source locations

- `src/rpc/rawtransaction.cpp:521-606` (`decodescript can_wrap and can_wrap_P2WSH`) — FND-096108

## Suggested fix for FND-096108

In `decodescript`, detect P2MR leaf-script public-key pushes paired with `OP_CHECKSIG` or `OP_CHECKSIGVERIFY` (or refuse wrapping `NONSTANDARD` scripts with non-ECDSA key pushes) inside `can_wrap`.
