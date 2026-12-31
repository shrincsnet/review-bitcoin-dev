# Changes and sources — Extend P2MR tests: multi-input Tripwire, post-Tripwire flags, CHECKSIGADD counters, empty hybrid3 slot

Four related coverage gaps in the P2MR tests. The unit tests only use 1-input transactions and never run the post-Tripwire mempool flag set. The functional tests omit negative, non-minimal and five-byte CHECKSIGADD counters, and any valid 2-of-3 case with an empty hybrid3 slot. Add these cases to the two P2MR test files.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p2mr_tests.cpp` | Add multi-input cases (empty, non-P2MR, single-element and PQC first inputs before an ECC spend) so the loop over inputs and its continue branches are tested. | [FND-354071](https://shrincs.review/findings/FND-354071/) |
| `src/test/p2mr_tests.cpp` | Check every script and hybrid vector under the standard flags plus P2MR and ECC-disabled, with exact error expectations, to cover the post-Tripwire mempool flags. | [FND-354073](https://shrincs.review/findings/FND-354073/) |