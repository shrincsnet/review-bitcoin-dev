# Changes and sources — Add vectors for unknown, wrong-length and dropped keys in P2MR leaves

No test puts an unknown-type key under OP_NOT, an unknown or wrong-length key in a threshold slot, or a malformed key that is pushed and then dropped without a signature check. A parser that validates keys at push time, or that mishandles empty versus non-empty signatures, would pass the current suite. This PR adds those functional cases and vectors.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr.py` | Adds leaves and cases for unknown keys under OP_NOT, unknown and wrong-length keys in OP_CHECKSIGADD thresholds, and dropped or untaken malformed keys. | [FND-273153](https://shrincs.review/findings/FND-273153/) · [FND-275581](https://shrincs.review/findings/FND-275581/) · [FND-275644](https://shrincs.review/findings/FND-275644/) |