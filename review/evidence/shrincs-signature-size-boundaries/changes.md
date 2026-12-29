# Changes and sources — Add SHRINCS signature size boundary cases for hybrid key types

No case sits on the 4619/4620-byte stateful upper bound, and no type 0x03 hybrid case tests a 5776- or 5778-byte signature. An off-by-one at these limits passes all 152 current cases. This PR adds the missing boundary cases and matching script vectors.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr.py` | Add cases at the 4619/4620-byte SHRINCS signature boundary for key types 0x01, 0x03 and 0x07, and the type 0x03 one-byte-too-long and one-byte-too-short stateless cases. | [FND-273253](https://shrincs.review/findings/FND-273253/) · [FND-273564](https://shrincs.review/findings/FND-273564/) |