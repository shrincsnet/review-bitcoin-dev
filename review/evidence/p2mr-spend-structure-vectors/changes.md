# Changes and sources — Add vectors for control-block, leaf-version and mixed-input P2MR spends

Add negative vectors for a 40-leaf control block presented to the depth-zero output and for control-byte mutation toward an undefined version. Add a positive transaction that mixes a P2MR input with a BIP 341 input to pin sighash dispatch.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p2mr_tests.cpp` | Adds a test that presents the control block of a deeper tree to a single-leaf output holding the same leaf, and expects a witness program mismatch in both directions. | [FND-275535](https://shrincs.review/findings/FND-275535/) |
| `src/test/p2mr_tests.cpp` | Adds a test that changes the control byte between the PQC, ECC and undefined leaf versions (with a large item on the stack) and expects a root mismatch each time. | [FND-273890](https://shrincs.review/findings/FND-273890/) |
| `src/test/p2mr_tests.cpp` | Adds a test of a transaction that spends one P2MR input and one tapscript (0xc0) taproot input with shared precomputed data, in both input orders, and checks that a bad P2MR control byte fails only the P2MR input. | [FND-171016](https://shrincs.review/findings/FND-171016/) |