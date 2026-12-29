# Reproduction — Fill P-521 Schnorr vector gaps: order bytes, lenient key parsing and LiftX parity

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/p521.cpp`
- `src/test/p521_tests.cpp`

## Cited source locations

- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-166351
- `src/crypto/p521.cpp:459-468` (`VerifySchnorr, s < n lexicographical_compare at L468`) — FND-166351
- `src/test/p521_tests.cpp:21-45` (`reference_vectors and the single-bit edit loop`) — FND-166351
- `src/test/data/p521_schnorr_vectors.json:331-344` (`rows 's + n, truncated to 66 bytes' and 's = n'`) — FND-166351
- `test/functional/test_framework/crypto/p521.py:93-156` (`verify_schnorr range test and TestFrameworkP521 unit test`) — FND-166351
- `src/test/p2mr_tests.cpp:197-203` (`direct p521::VerifySchnorr on the hybrid vectors`) — FND-166351
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:15-269` (`8 vectors with p521_sig`) — FND-166351
- `src/test/data/p2mr_script_vectors.json:1-1217` (`152 dumped feature_p2mr.py spends`) — FND-166351
- `src/crypto/shrincs.h:24-31` (`PUBKEY_SIZE and SHRINCS signature size constants`) — FND-166351
- `src/script/interpreter.cpp:1900-1976` (`CheckP2MRSignature: key kinds, size gates and p521_sig slice`) — FND-166351
- `src/test/data/p521_schnorr_vectors.json:401-421` (`rows 57-59: public key extended, public key = p, public key + 2^521 (same msg and sig)`) — FND-156353
- `src/test/p521_tests.cpp:21-70` (`reference_vectors (VerifySchnorr per row) and pubkey_validity (IsValidPubKey on p and first byte 0x0`) — FND-156353
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521: BIP 340 with p = 2^521 - 1, fail if P is not on the curve`) — FND-156353
- `src/crypto/p521.cpp:318-332` (`FeFromBytes: first byte at most 1 and not all ones (x < p)`) — FND-156353
- `src/test/p521_tests.cpp:17-70` (`reference_vectors, pubkey_validity`) — FND-163367
- `src/crypto/p521.h:28-43` (`PUBKEY_SIZE, IsValidPubKey, VerifySchnorr`) — FND-163367
- `src/test/data/p521_schnorr_vectors.json:1-8` (`row layout: pubkey/msg/sig/valid/comment, no Y`) — FND-163367
- `src/crypto/p521.cpp:419-431` (`LiftX with even-y normalisation at L429`) — FND-163367
- `test/functional/test_framework/crypto/p521.py:64-72` (`lift_x: even-Y reference`) — FND-163367
- `test/functional/feature_p2mr.py:85-240` (`functional P-521 key generation and signing`) — FND-163367

## Suggested fix for FND-166351

Add order-byte vectors: for each non-final byte, one scalar just below and one just above, with the earlier prefix equal. Multiplying the generator by the order would also check the constant directly.

## Suggested fix for FND-156353

Sign each out-of-range row for the key it parses to under a lenient reading, with the challenge over the given key
bytes, as the rows in the evidence do. For x = p, which reduces to a point with no known private key, add a
key-validity row (public key, valid) instead.

## Suggested fix for FND-163367

One assertion in the unit test, which can call the internal lift: pin the even 132-hex Y for x = 0 and compare it with the reference's lift_x output for the same input. Either half alone catches a wrong parity choice at that boundary.
