# Changes and sources — Accept all valid P2MR leaf versions in the miniscript PSBT finalizer

The finalizer's extract() accepts only control byte 0xc1 for P2MR inputs. Inputs spent through 0xc2 or 0xc4 leaves fail with ControlBlockVerificationError even though the node accepts them. Read the leaf version from the control block and hash the script with it.

| File | Reason | Findings |
| --- | --- | --- |
| `src/script/interpreter.cpp` | Documents that the P2MR leaf version is derived from the control block, which is the behaviour the external finalizer needs to match; no executable code changed. | [FND-162983](https://shrincs.review/findings/FND-162983/) |