# Changes and sources — Add near-miss witness-program vectors for P2MR root check

All current P2MR vectors behave identically if the root check compares only 31 bytes. Adding near-miss cases built from the existing no-signature OP_TRUE ECC leaf, flipping one bit per program byte, closes that gap.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p2mr_tests.cpp` | Add a test that flips each bit of the witness program of a valid OP_TRUE ECC leaf spend and expects a root mismatch, so a truncated root comparison fails. | [FND-362809](https://shrincs.review/findings/FND-362809/) |