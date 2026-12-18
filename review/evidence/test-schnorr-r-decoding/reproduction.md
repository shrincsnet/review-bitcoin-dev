# Reproduction — Add P-521 Schnorr tests that exercise r field-element decoding

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/p521.cpp`
- `src/test/p521_tests.cpp`

## Cited source locations

- `src/crypto/p521.cpp:464-494` (`VerifySchnorr`) — FND-094171
- `src/test/p521_tests.cpp:25-44` (`reference_vectors`) — FND-094171
- `src/test/data/p521_schnorr_vectors.json:1-66` (`p521_schnorr_vectors (64 rows, 34 valid, row 50 r=p)`) — FND-094171

## Suggested fix for FND-094171

Restrict the positive-vector coverage argument to fields whose decoded values are consumed (public key and s), and test r field-element decoding directly.
