# Reproduction — Correct the cyclic-shift incrementer qubit count in the P-521 resource estimate

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/p521.cpp`

## Cited source locations

- `src/crypto/p521.cpp:138-163` (`Carry; Normalize`) — FND-097829

## Suggested fix for FND-097829

Price the ripple-carry cyclic-shift point at 2,085 qubits when using that incrementer, or state a zero-ancilla ripple incrementer and how the leftover carry is cleared between the 521 adds.
