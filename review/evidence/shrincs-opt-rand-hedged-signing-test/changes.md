# Changes and sources — Add a stateless SHRINCS test that signs with 16-byte opt_rand

ShrincsKey.sign hardcodes opt_rand=None, so nothing tests hedged signing. A signer that ignores opt_rand would pass every existing test. The fix adds an opt_rand parameter and a test that verifies hedged signatures and checks they differ.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/test_framework/p2mr.py` | ShrincsKey.sign can now pass an optional opt_rand to the signer instead of always using None. | [FND-339772](https://shrincs.review/findings/FND-339772/) |
| `test/functional/feature_p2mr.py` | Adds a stateless case that checks deterministic and two hedged signatures all differ, and spends with a hedged one so the node verifies it. | [FND-339772](https://shrincs.review/findings/FND-339772/) |