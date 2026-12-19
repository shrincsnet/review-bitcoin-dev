# Changes and sources — Add P-521 key, nonce-point and boundary tests and fix Jacobian initialization

The current tests would still pass if the code accepted off-curve keys 3, 5 and 7, narrowed the top-bit guard to 0x02, or masked non-canonical r. This PR adds isolating tests and vectors for those cases, adds p-1 and carry-cascade boundary tests, and value-initializes the Fe/Jacobian limbs so doubling an infinite accumulator has no indeterminate reads under C++20.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p521_tests.cpp` | Require rejection of x = 3, 5 and 7 and of every unused top bit (0x02 to 0x80) in public keys and in the r part of signatures. | [FND-117631](https://shrincs.review/findings/FND-117631/) · [FND-075274](https://shrincs.review/findings/FND-075274/) · [FND-091332](https://shrincs.review/findings/FND-091332/) |
| `src/crypto/p521.cpp` | Value-initialize the Jacobian coordinates so that Double on the starting point at infinity does not copy indeterminate limbs. | [FND-091626](https://shrincs.review/findings/FND-091626/) |