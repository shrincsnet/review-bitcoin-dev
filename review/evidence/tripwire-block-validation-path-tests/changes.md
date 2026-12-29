# Changes and sources — Test Tripwire and ECC-disabled handling through ProcessNewBlock, assumevalid and multiple chainstates

Add tests that reach ConnectTip and ConnectBlock directly. They reject an ECC-leaf block via submitblock after the trip, using the marker both in the cache and only in the database after a restart. They also check that a block connected below the assumed-valid point still records the trip, and that two chainstates track the marker independently.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p2mr_tests.cpp` | Adds a unit test showing the Tripwire marker coin is tracked per coin view, so one tripped view does not affect an untripped one, while a child view inherits its parent's marker. | [FND-239085](https://shrincs.review/findings/FND-239085/) |