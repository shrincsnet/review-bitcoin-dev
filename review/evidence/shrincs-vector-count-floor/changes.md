# Changes and sources — Add a unit-test count floor for successful SHRINCS spend vectors

Removing all 16 successful SHRINCS vectors still passes the three existing count checks. A fourth counter for successful rows whose witness script pushes a SHRINCS key type, with a floor near 16, would catch deletion of that coverage.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p2mr_tests.cpp` | Count valid PQC-leaf rows with a non-empty signature for a SHRINCS-containing key type and require at least 16, so removing the SHRINCS spend vectors fails the test. | [FND-349270](https://shrincs.review/findings/FND-349270/) |