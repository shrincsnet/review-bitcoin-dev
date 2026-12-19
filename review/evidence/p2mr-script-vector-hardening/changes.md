# Changes and sources — Add P-521 s>=n script vectors and make p2mr_tests fail cleanly on malformed rows

No script vector has a correctly sliced P-521 signature with r=p or s=n, or s>=n with r<p, so the script-level s-bound error path has no regression row. The test harness also uses non-fatal checks before hard asserts, so a malformed fixture row aborts the binary.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p2mr_tests.cpp` | Decode all fixture hex with TryParseHex through a small helper, and make the input-count, control-block, key-version and message/signature size checks fatal (BOOST_REQUIRE) so a bad row fails the test instead of tripping an assert and aborting. | [FND-082505](https://shrincs.review/findings/FND-082505/) |