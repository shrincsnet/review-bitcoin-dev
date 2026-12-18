# Changes and sources — Add P-521 Schnorr tests that exercise r field-element decoding

VerifySchnorr discards the result of FeFromBytes(r_bytes) after its boolean guard, and later steps use the raw r_bytes. Clearing any r value bit still passes all 64 vectors and all 132 mutations, so the vectors do not cover r decoding. Add targeted vectors or tests, and narrow the coverage claim to the fields whose decoded values are consumed.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | The equality check now uses the decoded r instead of the raw bytes, so r decoding errors are caught by valid signatures. | [FND-094171](https://shrincs.review/findings/FND-094171/) |
| `src/test/p521_tests.cpp` | Adds a test that flips every bit of r in a valid signature and checks values around p are rejected. | [FND-094171](https://shrincs.review/findings/FND-094171/) |