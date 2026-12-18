# Changes and sources — Add a P-521 Schnorr test vector that rejects a zero-padded 133-byte signature

VerifySchnorr requires exactly 132 bytes, but the current 133-byte row is a valid signature plus 0x01, which the math rejects anyway. A check loosened to accept 133 or more bytes would therefore still pass the tests. Adding a row built from r, a zero byte and s of a valid signature, expected invalid, makes the length check observable.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p521_tests.cpp` | For each valid vector, verify that the 133-byte signature r \|\| 0x00 \|\| s is rejected, so a loosened signature length check in VerifySchnorr makes the test fail. | [FND-084722](https://shrincs.review/findings/FND-084722/) |