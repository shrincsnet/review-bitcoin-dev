# Reproduction — Report failure when wallet dump import cannot commit its transaction

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/wallet/dump.cpp`

## Cited source locations

- `src/script/interpreter.cpp:1-30` (`SHRINCSNET node context in bitcoin-dev`) — FND-021736

## Suggested fix for FND-021736

Capture the boolean return value of the commit call, set the return flag to false and populate an error message whenever committing fails, and let the existing cleanup path remove the empty wallet files.
