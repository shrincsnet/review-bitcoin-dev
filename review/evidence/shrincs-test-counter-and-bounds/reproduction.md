# Reproduction — Cover SHRINCS grinding counter range and guard empty signatures in shrincs_tests

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/shrincs_tests.cpp`

## Cited source locations

- `src/test/shrincs_tests.cpp:44-48` (`the byte-flip mutation loop over every valid vector signature`) — FND-056047
- `src/crypto/shrincs.cpp:296-300` (`the stateful verifier reads the two-byte big-endian grinding counter`) — FND-056047
- `src/test/shrincs_tests.cpp:17-94` (`shrincs_tests suite; malformed_input`) — FND-087520
- `src/test/data/shrincs_vectors.json:1-329` (`committed shrincs vectors (41 rows, 29 valid)`) — FND-087520

## Suggested fix for FND-056047

Add valid vectors whose counters are 0, 255, 256, 32768 and 65535, and a mutation that sets the counter's top bit on a valid signature and expects the correct derivation's verdict.

## Suggested fix for FND-087520

Decode with `TryParseHex` or check `sig.empty()` before reading `sig[0]`, report a clean boost failure on empty or invalid hex, and add a negative vector or unit case with an empty or malformed signature string.
