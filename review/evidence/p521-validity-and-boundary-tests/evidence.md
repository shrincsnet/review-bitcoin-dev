# Recorded evidence — Add P-521 key, nonce-point and boundary tests and fix Jacobian initialization

Question: Should the P-521 tests pin every rejection path (off-curve keys, unused top bits, non-canonical r, p-1 and carry boundaries) and should the Jacobian code avoid copying uninitialized limbs?

## FND-117631 — No P-521 test requires keys 3, 5, and 7, which are not on the curve, to be refused

- Severity: **informational** · Reviews: 3
- Full record: [FND-117631](https://shrincs.review/findings/FND-117631/)

The P-521 public-key test never requires keys 3, 5, and 7 to be refused. Those vector rows fail signature checks even if the square comparison is skipped. 111 of 200 trial keys are on the curve, so accepting those three, or 28 other keys that are not on the curve, stays inside the count.

### What is happening

This is about those node tests, not about SHRINCS itself. For x equal to 3, 5, and 7 the power squares to the negation of x cubed minus 3x plus b. The rows only require VerifySchnorr to be false, and they stay false when the square comparison is skipped, because the signatures belong to another key. No trial equals 3, 5, or 7. Exactly 111 of 200 trials are on the curve, so accepting these three keys, or 28 trials that are not, still passes. The Tripwire search at src/test/p2mr_tests.cpp lines 257-265 keeps its first candidate, which is on the curve.

### Why it matters

A reader of the three comments can think those keys are refused. A lift that accepts only them still passes. The square comparison itself still refuses an input that is not a square. No assertion names these three keys.

## FND-075274 — pubkey_validity tests only 0x02 of the seven unused top bits in byte 0

- Severity: **informational** · Reviews: 3
- Full record: [FND-075274](https://shrincs.review/findings/FND-075274/)

FeFromBytes rejects any first byte above 1, so all seven unused bits are refused today. But the test and vectors exercise only 0x02; a guard narrowed to that value, bit 1 alone, or a signed comparison passes while 0x04..0x80 alias to x = 0.

### What is happening

This finding is about test coverage, not the shipped check. No test sets 0x04 through 0x80, and the vector file has the same single 0x02 case. A guard narrowed to that value, to that one bit, or to a signed comparison would pass everything while accepting the other unused bits as aliases of x = 0.

### Why it matters

Not today: the parser refuses every first byte above 1 with one unsigned comparison. It matters as regression protection for a consensus-adjacent encoding rule, where a non-canonical alias of a valid key is exactly the failure the comment says must not happen.

## FND-091332 — P-521 vectors fail to isolate canonical-r or unused top-bit masking

- Severity: **informational** · Reviews: 3
- Full record: [FND-091332](https://shrincs.review/findings/FND-091332/)

GRV-051158 claims named invalid vectors in p521_schnorr_vectors.json pin top-bit masking and canonical-r checks. Clean-room verification proves strict, mod-p, and mask-521 verifiers all pass 64/64 vectors because the r>=p rows reuse stale s and fail the curve equation.

### What is happening

This finding is about an archived test-coverage analysis of bitcoin-dev's P-521 suite rather than the SHRINCS scheme itself. The named invalid rows r = p and r = 2^528 - 1 in src/test/data/p521_schnorr_vectors.json, lines 352-365, modify r without recomputing s, so they fail the curve equation x(R) == r even if the canonical r < p check is replaced by r mod p or 521-bit masking. Meanwhile, the loop at src/test/p521_tests.cpp, lines 35-38, flips only bit pos % 8, so at pos = 0 it flips only bit 0 (2^520) and never touches the seven unused top bits (2^521..2^527). Both mod-p and mask-521 verifier mutants pass 64 of 64 stored vectors.

### Why it matters

The production verifier in src/crypto/p521.cpp, lines 318-332, enforces r < p strictly today, but claiming the vector suite pins top-bit masking hides a real regression gap where a masking or reduction bug on r could ship undetected.

## FND-091626 — P-521 boundary audit misses p-1, UBSan, and C++20 Jacobian UB

- Severity: **informational** · Reviews: 3
- Full record: [FND-091626](https://shrincs.review/findings/FND-091626/)

GRV-055833 claims P-521 vectors cover TASK-058679's boundary inputs and have no C++ UB. Scanning all 64 vectors and p521_tests.cpp finds zero p-1 cases, only 1 bit/byte flipped, no UBSan run, and VerifySchnorr's Double(acc) copies 27 indeterminate uint64_t limbs under C++20.

### What is happening

This finding is about an archived P-521 test-boundary analysis rather than the SHRINCS scheme itself. First, scanning all 64 rows of src/test/data/p521_schnorr_vectors.json and inspecting src/test/p521_tests.cpp, lines 19-70, shows that the maximum valid field element p - 1 = 2^521 - 2 is never tested as a public key or r value, the bit-flip loop at lines 35-38 flips only one rotating bit per byte, and neither all-limb carry-cascade tests nor GCC/Clang -O3 UBSan runs exist. Second, the blanket no-UB verdict is false: src/crypto/p521.cpp, lines 130-132, 360-372, and 475-477, default-construct Jacobian acc with 27 indeterminate uint64_t limbs and unconditionally copy them by value inside Double(acc) on iteration i = 520, which is undefined behavior under C++20 (mandated in CMakeLists.txt, lines 84-86).

### Why it matters

Declaring boundary tests complete and UB-free masks missing Mersenne-boundary regression coverage (p - 1 and carry cascades) and overlooks unconditional C++20 undefined behavior on every VerifySchnorr call.
