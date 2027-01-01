# Changes and sources — Add missing negative-context and empty-witness cases to Wayscript test vector requirements

The required test vector list in bip-wayscript.md has no case for SHRINCS signatures made under a context other than bitcoin0. It also has no case for a P2MR input with an empty witness contributing 0x00 to sha_annexes. Implementations with an unguarded stack.back() or a loose context check could pass every listed case.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/data/shrincs_vectors.json` | Added two negative vectors that reuse a valid signature under the wrong contexts bitcoin1 and BITCOIN0, which must fail verification. | [FND-359323](https://shrincs.review/findings/FND-359323/) |