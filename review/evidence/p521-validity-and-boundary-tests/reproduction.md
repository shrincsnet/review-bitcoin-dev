# Reproduction — Add P-521 key, nonce-point and boundary tests and fix Jacobian initialization

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/p521.cpp`
- `src/test/p521_tests.cpp`

## Cited source locations

- `src/crypto/p521.h:34-35` (`IsValidPubKey`) — FND-117631
- `src/crypto/p521.cpp:310-316` (`Sqrt`) — FND-117631
- `src/crypto/p521.cpp:419-431` (`LiftX`) — FND-117631
- `src/test/p521_tests.cpp:47-70` (`pubkey_validity`) — FND-117631
- `src/test/data/p521_schnorr_vectors.json:422-442` (`public keys 3, 5, and 7`) — FND-117631
- `src/test/p2mr_tests.cpp:255-265` (`tripwire key search`) — FND-117631
- `src/test/p521_tests.cpp:47-59` (`pubkey_validity`) — FND-075274
- `src/crypto/p521.cpp:318-332` (`FeFromBytes`) — FND-075274
- `src/test/data/p521_schnorr_vectors.json` (`public key + 2^521 row`) — FND-075274
- `src/test/p521_tests.cpp:34-39` (`rotating bit-flip loop`) — FND-091332
- `src/test/data/p521_schnorr_vectors.json:352-365` (`r = p and r = 2^528 - 1 invalid rows`) — FND-091332
- `src/crypto/p521.cpp:318-332` (`FeFromBytes`) — FND-091332
- `src/test/p521_tests.cpp:19-70` (`reference_vectors and pubkey_validity`) — FND-091626
- `src/test/data/p521_schnorr_vectors.json:352-420` (`boundary rows (missing p-1)`) — FND-091626
- `src/crypto/p521.cpp:130-132` (`struct Fe (uninitialized limbs)`) — FND-091626
- `src/crypto/p521.cpp:360-372` (`struct Jacobian, Double`) — FND-091626

## Suggested fix for FND-117631

Assert that IsValidPubKey is false for the 66-byte forms of 3, 5, and 7. Leave the trial count and the square comparison unchanged.

## Suggested fix for FND-075274

Loop the seven unused bits in the validity test, setting each of 0x02, 0x04, 0x08, 0x10, 0x20, 0x40 and 0x80 over a zero tail and checking rejection, and add one high-bit row such as 0x80 to the vectors.

## Suggested fix for FND-091332

Withdraw the claim that existing vectors pin canonical-r and top-bit masking, add isolating invalid vectors with recomputed s for r = GX + 2^521 and r = GX + p, and test all seven unused top bits on both r and public keys.

## Suggested fix for FND-091626

Value-initialize Fe/Jacobian limbs (or avoid copying infinite acc), add explicit p - 1 = 2^521 - 2 and all-limb carry-cascade tests, run GCC/Clang -O3 UBSan checks, and withdraw the blanket completeness and no-UB verdict.
