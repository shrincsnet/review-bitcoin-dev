# Changes and sources — Add direct unit tests for the P2MR SignStep contract

No test currently asserts that the P2MR SignStep leaves ret empty, reports WITNESS_V2_P2MR, and does not modify the missing_* fields. Add direct SignStep cases, plus ProduceSignature cases for bare and P2WSH wrapping with empty and one-item witness stacks. The existing Solver assertions stay as they are.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p2mr_tests.cpp` | Add ProduceSignature tests for bare and P2WSH-wrapped P2MR that pin the SignStep contract (nothing signed, nothing newly missing, reused fields untouched), since SignStep itself is file-local. | [FND-355056](https://shrincs.review/findings/FND-355056/) |