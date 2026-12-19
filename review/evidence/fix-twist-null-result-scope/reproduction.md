# Reproduction — Update twist null results for P-521 sweeps and the empty S_600..S_799 sample

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N`) — FND-091977
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N (NIST P-521 parameters over p = 2^521 - 1)`) — FND-102817
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-102817

## Suggested fix for FND-091977

Retain the verified 583/568 candidate census, replace the P-521 blocked-tool claim with the settled zero-prime-twist result from the merged both-sign sweeps, and stop claiming P-256 and P-384 are out of scope (tracking their twist sweeps explicitly as open work).

## Suggested fix for FND-102817

State an empty-set null result (`0` prime-order curves in `S_600..S_799`) instead of the `13.83`-bit median and `19.5th`-percentile headline, and note that any generic prime-order twist model conditions on `ell \nmid n` (excluding `ell = 2`).
