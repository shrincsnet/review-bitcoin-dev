# Changes and sources — Zero-initialize Jacobian/Fe limbs so infinity copies are well-defined

VerifySchnorr starts with a default-initialized Jacobian accumulator, and Double(acc) returns it by value, copying 27 indeterminate uint64_t limbs. Zero-initializing the limbs or returning a value-initialized point for infinity removes the undefined behavior without changing results.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | Value-initialize the VerifySchnorr accumulator so Double(acc) on the infinity point copies zeroed limbs instead of indeterminate ones. | [FND-090746](https://shrincs.review/findings/FND-090746/) · [FND-090675](https://shrincs.review/findings/FND-090675/) · [FND-091042](https://shrincs.review/findings/FND-091042/) |