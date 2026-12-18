# Reproduction — Add vectors rejecting SEC1-encoded P-521 public keys

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/data/p521_schnorr_vectors.json`
- `src/test/p521_tests.cpp`

## Cited source locations

- `doc/p2mr-pqc.md:147-178` (`66-byte x-only P-521 public key specification`) — FND-089458
- `src/crypto/p521.cpp:454-463` (`p521::IsValidPubKey and p521::VerifySchnorr PUBKEY_SIZE == 66 check`) — FND-089458
- `src/test/data/p521_schnorr_vectors.json:401-407` (`64 rows (62x 66B, 1x 65B, 1x 67B); row 57 ('public key extended') starts with 0x00`) — FND-089458
- `src/test/p521_tests.cpp:48-70` (`pubkey_validity only tests IsValidPubKey lengths 66, 65, and 0`) — FND-089458

## Suggested fix for FND-089458

Add three invalid rows to `p521_schnorr_vectors.json` using row 6's curve point encoded as `0x02 || X`, `0x03 || X`, and `0x04 || X || Y`, and assert `!IsValidPubKey` on all three in `p521_tests.cpp`.
