# Changes and sources — Add P2MR tests for oversized v2 programs and unknown leaf versions with edge-case scripts

The current tests pass even if Solver accepts v2 programs of 32 bytes or more as P2MR. They also pass if a size or opcode-parse check runs before the leaf-version check, rejecting a consensus-valid unknown-leaf spend. Adding these cases pins the intended behavior.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p2mr_tests.cpp` | Check that witness v2 programs of 33 and 40 bytes are classified as unknown witness programs, not P2MR. | [FND-336530](https://shrincs.review/findings/FND-336530/) |
| `src/test/p2mr_tests.cpp` | Add a unit test spending unknown leaf versions 0xc0 and 0xc6 with a 521-byte push and an OP_RETURN script, expecting consensus success and the standardness rejection. | [FND-341452](https://shrincs.review/findings/FND-341452/) |