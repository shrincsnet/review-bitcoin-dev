# Changes and sources — Sync Python SHRINCS test reference with spec v0.2.0 and C++ behavior

The Python reference accepts depth-0 trees, lacks len(ctx)>255 guards that raise OverflowError, and shrincs_vectors.json contains three depth-0 vectors. This diverges from spec v0.2.0 and the C++ implementation. This PR aligns the reference and replaces the vectors.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/test_framework/p2mr.py` | Reject depth-zero FXMSS structures in the test key wrapper so tests cannot create keys that the C++ verifier and the specification forbid. | [FND-242509](https://shrincs.review/findings/FND-242509/) |