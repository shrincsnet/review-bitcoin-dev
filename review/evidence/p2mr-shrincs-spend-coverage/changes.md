# Changes and sources — Add SHRINCS tests for signature form, high leaf index, and keygen bounds

Existing SHRINCS tests never assert the signature indicator/length of stateful cases, never use a leaf index with a nonzero high byte, and never exercise invalid shape or depth bounds in key generation. Adding these checks makes silent stateless fallback, low-byte-only index parsing, and wrong depth bounds fail tests.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/test_framework/p2mr.py` | ShrincsKey.sign now asserts the indicator byte and length of each signature, so a stateful-named case cannot silently use a stateless signature. | [FND-333380](https://shrincs.review/findings/FND-333380/) |
| `test/functional/feature_p2mr.py` | Added direct keygen checks that unknown shapes (2, 255) and balanced depths 65 and 255 return InvalidFxmssStructure. | [FND-334185](https://shrincs.review/findings/FND-334185/) |