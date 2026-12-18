# Reproduction — Restrict the P-521 batch soundness claim to strictly parsed inputs and add s >= n alias vectors

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:433-494` (`TaggedChallenge, VerifySchnorr`) — FND-090021
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-090021
- `src/test/data/p521_schnorr_vectors.json:331-337` (`Row 47 (s + n consensus-invalid vector)`) — FND-090021

## Suggested fix for FND-090021

Restrict the batch soundness claim to batches whose items first pass exact byte lengths, public-key and nonce lifting, and strict s < n.
