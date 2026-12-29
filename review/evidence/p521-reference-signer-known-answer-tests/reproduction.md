# Reproduction — Add known-answer, invalid-vector and decoder tests for the Python P-521 Schnorr reference

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/test_framework/crypto/p521.py`

## Cited source locations

- `test/functional/test_framework/crypto/p521.py:112-135` (`sign_schnorr`) — FND-183910
- `test/functional/test_framework/crypto/p521.py:138-156` (`TestFrameworkP521.test_sign_verify`) — FND-183910
- `src/test/p521_tests.cpp:21-45` (`reference_vectors`) — FND-183910
- `src/test/data/p521_schnorr_vectors.json:1-8` (`first vector: secret key 1, 32-byte message`) — FND-183910
- `test/functional/test_framework/crypto/p521.py:93-109` (`verify_schnorr`) — FND-186637
- `test/functional/test_framework/crypto/p521.py:138-156` (`TestFrameworkP521.test_sign_verify`) — FND-186637
- `src/test/p521_tests.cpp:19-45` (`reference_vectors: the vector file goes only to p521::VerifySchnorr`) — FND-186637
- `src/test/data/p521_schnorr_vectors.json:1-449` (`64 P-521 Schnorr vectors, 34 valid and 30 invalid`) — FND-186637
- `src/crypto/p521.cpp:459-494` (`p521::VerifySchnorr: C++ counterparts of the guards`) — FND-186637
- `test/functional/test_framework/crypto/p521.py:112-135` (`sign_schnorr: nonce preimage at L127`) — FND-186974
- `test/functional/test_framework/crypto/p521.py:138-156` (`TestFrameworkP521.test_sign_verify: one message per key`) — FND-186974
- `test/functional/test_framework/p2mr.py:139-177` (`signing helpers call p521.sign_schnorr with one key e1 across messages`) — FND-186974
- `test/functional/feature_p2mr.py:333-338` (`hybrid cases and the aux=1 alternate-signature case`) — FND-186974
- `test/functional/feature_p2mr.py:363-366` (`hybrid secp256k1 cases and the aux=1 alternate-signature case`) — FND-186974
- `test/functional/test_framework/crypto/p521.py:64-72` (`lift_x, with the x >= P guard and the square-root re-check`) — FND-266006
- `src/test/data/p521_schnorr_vectors.json:1-1` (`the 64 vectors, five of them named for the cases lift_x rejects`) — FND-266006
- `test/functional/test_framework/crypto/p521.py:126-130` (`sign_schnorr nonce derivation`) — FND-266066
- `test/functional/test_framework/crypto/p521.py:138-148` (`TestFrameworkP521`) — FND-266066
- `doc/p2mr-pqc.md:180-182` (`the reference signer's nonce derivation`) — FND-266066
- `src/test/p521_tests.cpp:19-45` (`reference_vectors`) — FND-266066
- `src/test/data/p521_schnorr_vectors.json:1-1` (`the 64 committed P-521 Schnorr rows, 34 of them valid`) — FND-266066
- `src/test/p2mr_tests.cpp:107-110` (`hybrid_secp256k1_vectors`) — FND-266066
- `contrib/p2mr/gen_hybrid_secp256k1_vectors.py:140-143` (`chained, which signs with the reference P-521 signer`) — FND-266066
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:1-1` (`the 8 committed p521_sig fields`) — FND-266066
- `test/functional/feature_p2mr.py:1-40` (`the P2MR functional test, which signs with the reference signer`) — FND-266066
- `test/functional/test_framework/crypto/p521.py:85-90` (`generate_key`) — FND-287698
- `test/functional/test_framework/crypto/p521.py:138-156` (`TestFrameworkP521`) — FND-287698
- `src/test/data/p521_schnorr_vectors.json:1-1` (`the 64 Schnorr vectors, pubkey/msg/sig/valid only`) — FND-287698
- `src/crypto/p521.cpp:459-494` (`p521::VerifySchnorr`) — FND-287698

## Suggested fix for FND-183910

Add a known-answer test for sign_schnorr. The first vector supplies a compact fixture: secret key 1, a 32-byte message, and the default 32-byte auxiliary value. Recompute the signature and assert equality with the stored 132-byte signature, or assert the stored r and s directly. A one-hash signer fails this test because both halves change.

## Suggested fix for FND-186637

In the unit test, loop over the 64 rows and assert that verify_schnorr returns each row's valid flag, as the C++ test already does.

## Suggested fix for FND-186974

Sign two distinct messages with one key in the unit test and assert that the signatures, or at least their r values, differ; alternatively assert one stored expected signature.

## Suggested fix for FND-266006

Three assertions on the decoder itself, in the first unit case. They pass on the pin and
fail on each weakened copy.

## Suggested fix for FND-266066

One committed test that re-signs the stored valid rows with the reference signer and compares the bytes, or that runs the hybrid generator and compares its output with the stored file, would fail at once.

## Suggested fix for FND-287698

One assertion, in the module's own case, that the derived secret is near full
width. A bound a little under the order fails every narrowing shown here and
passes the pinned line.
