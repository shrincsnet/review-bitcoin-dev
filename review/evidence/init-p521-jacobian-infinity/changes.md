# Changes and sources — Initialize P-521 Jacobian coordinates to avoid copying indeterminate limbs

In the VerifySchnorr loop the Jacobian accumulator starts at infinity with 27 uint64_t limbs left indeterminate. Double(acc) at i=520 copies them by value, which is undefined behavior in C++20. The fix value-initializes the coordinates or guards the doubling, with a regression test.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | Value-initialize the Jacobian x, y and z coordinates so copying the point at infinity (as Double() does on the first VerifySchnorr iteration) never reads indeterminate limbs. | [FND-091371](https://shrincs.review/findings/FND-091371/) |