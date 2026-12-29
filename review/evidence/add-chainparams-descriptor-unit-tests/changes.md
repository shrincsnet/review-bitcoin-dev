# Changes and sources — Add unit tests for p2mr activation height parsing and addr() inference inside sh()

No unit test builds chain parameters with p2mr@N or checks rejection of bad names and heights. Deleting the ctx != TOP guard in descriptor inference makes InferDescriptor emit sh(addr(...)), which Parse() rejects, and all existing tests still pass. Add focused tests for both.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/descriptor_tests.cpp` | Add a test that -testactivationheight=p2mr@N sets P2MRHeight and that the upper bound, negative values, bad numbers and misspelled or uppercase names are rejected. | [FND-270849](https://shrincs.review/findings/FND-270849/) |
| `src/test/descriptor_tests.cpp` | Add a test that inferring a P2SH-wrapped OP_2 plus 32-byte program yields a top-level addr() (not sh(addr())) that Parse() accepts. | [FND-310966](https://shrincs.review/findings/FND-310966/) |