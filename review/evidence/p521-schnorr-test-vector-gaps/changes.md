# Changes and sources — Fill P-521 Schnorr vector gaps: order bytes, lenient key parsing and LiftX parity

Add vectors with scalars just below and above each byte of the group order. Re-sign the out-of-range public key rows so lenient parsers cannot pass them by accident, and add a key-validity row for x = p. Pin the even Y returned for x = 0 in a unit test.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | Add two small test-only hooks that expose the Y coordinate LiftX computes and the group order constant. | [FND-163367](https://shrincs.review/findings/FND-163367/) · [FND-166351](https://shrincs.review/findings/FND-166351/) |
| `src/test/p521_tests.cpp` | Add tests that LiftX always returns an even Y (including at x = 0), rejects non-field-element X values, and that the group order matches the SEC 2 constant. | [FND-163367](https://shrincs.review/findings/FND-163367/) · [FND-166351](https://shrincs.review/findings/FND-166351/) · [FND-156353](https://shrincs.review/findings/FND-156353/) |