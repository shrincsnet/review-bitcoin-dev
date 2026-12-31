# Changes and sources — Clear gArgs at the start of BasicTestingSetup so a constructor throw cannot poison later tests

When test_bitcoin is given a chain-parameter option the readers refuse, the fixture constructor throws before it clears gArgs. The next case then aborts on a duplicate-registration assertion while holding cs_args, and the case after that deadlocks. Clearing the manager first, or using a scope guard whose destructor runs on the throw, makes every case fail cleanly on the bad option.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/util/setup_common.cpp` | Clear gArgs at the start of the BasicTestingSetup constructor so a throw cannot leave stale argument registrations for later cases. | [FND-345201](https://shrincs.review/findings/FND-345201/) |
| `src/test/p2mr_tests.cpp` | Add a regression case that makes the fixture constructor throw twice in a row on a malformed tripwire key option. | [FND-345201](https://shrincs.review/findings/FND-345201/) |