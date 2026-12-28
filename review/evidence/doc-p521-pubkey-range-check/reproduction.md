# Reproduction — Document x(P) < p requirement for P-521 public keys

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `doc/p2mr-pqc.md:167-182` (`Schnorr signatures over P-521`) — FND-154138
- `src/crypto/p521.cpp:315-327` (`FeFromBytes`) — FND-154138
- `src/crypto/p521.cpp:416-427` (`LiftX`) — FND-154138
- `test/functional/test_framework/crypto/p521.py:67-75` (`lift_x`) — FND-154138
- `src/test/data/p521_schnorr_vectors.json:399-417` (`vectors 58-59 (public key = p; public key + 2^521)`) — FND-154138

## Suggested fix for FND-154138

Update `doc/p2mr-pqc.md` line 174 to require failing if `x(P) >= p` alongside `r >= p` and `s >= n`, or state explicitly that every 66-byte field element (`P` and `r`) must be encoded strictly below `p` with the top seven bits of byte 0 equal to zero.
