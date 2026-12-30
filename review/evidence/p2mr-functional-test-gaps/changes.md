# Changes and sources — Extend P2MR functional tests: leaf-length boundary, post-Tripwire funding, malformed key, ephemeral anchors

Several P2MR behaviors have no coverage in the functional test, so off-by-one or policy regressions would pass. Add focused cases for each.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr.py` | Adds leaf scripts of 252 to 256 bytes to make_tree, with a passing spend case for each, so both widths of the length prefix are checked against the leaf commitment. | [FND-336485](https://shrincs.review/findings/FND-336485/) |