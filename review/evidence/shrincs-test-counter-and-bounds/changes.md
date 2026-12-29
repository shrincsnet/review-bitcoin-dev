# Changes and sources — Cover SHRINCS grinding counter range and guard empty signatures in shrincs_tests

Add valid stateful vectors with counters 0, 255, 256, 32768 and 65535, plus a mutation that sets the counter's top bit. Make signature_size check for empty or invalid hex before indexing, so a bad vector fails cleanly instead of crashing.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/shrincs_tests.cpp` | Flip the top bit and every bit of the grinding counter on each valid stateful vector and expect rejection, so verifiers that mask or mishandle the high counter byte are caught. | [FND-056047](https://shrincs.review/findings/FND-056047/) |
| `src/test/shrincs_tests.cpp` | Require a non-empty signature for valid vectors before it is indexed or trimmed, and check that empty or undecodable signature hex is rejected without crashing. | [FND-087520](https://shrincs.review/findings/FND-087520/) |