# Reproduction — Skip outputs in sendall send_max whose ancestor bump fee exceeds their value

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `doc/p2mr-pqc.md:306-308` (`Limits: no signing in the node`) — FND-117031
- `test/functional/test_framework/p2mr.py:77-96` (`ShrincsKey (test-only signer, stateful and stateless)`) — FND-117031
- `src/policy/policy.h:70` (`DEFAULT_MIN_RELAY_TX_FEE`) — FND-117031

## Suggested fix for FND-117031

Leave an output out when its value does not cover its own input fee plus its ancestor bump fee. `AvailableCoins` has already computed that as the effective value of each output. A test with an unconfirmed low-fee parent would keep it that way.
