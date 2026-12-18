# Reproduction — Add a P-521 Schnorr test vector that rejects a zero-padded 133-byte signature

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/p521_tests.cpp`

## Cited source locations

- `src/crypto/p521.cpp:459-470` (`VerifySchnorr size check (L461), r/s split and s < n comparison`) — FND-084722
- `src/crypto/p521.cpp:115-120` (`GetBit reads bit i counted from the end of the span`) — FND-084722
- `src/crypto/p521.h:14-45` (`signature format and VerifySchnorr contract`) — FND-084722
- `src/test/p521_tests.cpp:21-45` (`reference_vectors`) — FND-084722
- `src/test/data/p521_schnorr_vectors.json:373-393` (`signature truncated, signature extended and empty signature rows`) — FND-084722
- `src/script/interpreter.cpp:1899-1913` (`CheckP2MRSignature ECC leaf size check (132 or 133 bytes, hash type popped)`) — FND-084722

## Suggested fix for FND-084722

Add a row whose 133 bytes are r, a zero byte, then s of a valid signature, expected invalid.
