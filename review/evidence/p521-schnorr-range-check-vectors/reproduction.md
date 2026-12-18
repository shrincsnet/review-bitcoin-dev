# Reproduction — Add P-521 Schnorr vectors that isolate the s < n and r < p range checks

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/data/p521_schnorr_vectors.json`
- `src/test/p521_tests.cpp`

## Cited source locations

- `src/crypto/p521.cpp:459-494` (`VerifySchnorr strict r < p and s < n checks and R = s*G - e*P loop`) — FND-086247
- `src/test/data/p521_schnorr_vectors.json:338-358` (`p521_schnorr_vectors 's = n' and 'r = p' rows`) — FND-086247
- `src/test/p521_tests.cpp:19-45` (`p521_tests reference_vectors boolean flag check`) — FND-086247

## Suggested fix for FND-086247

Correct the coverage claim and add negative vectors where s = n (and r = p) would otherwise satisfy even-Y R and x(R) == r mod p if the range check were relaxed.
