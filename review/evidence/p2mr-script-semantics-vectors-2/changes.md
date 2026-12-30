# Changes and sources — Add P2MR vectors for unbalanced conditionals, 0x50-leading stack items, small-integer keys and large CHECKSIGADD counters

Each of these interpreter behaviours can be broken for 0xc2/0xc4 leaves without any pinned test failing. Add one targeted case per behaviour in both the functional test and the vectors.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p2mr_tests.cpp` | Adds a unit test building P2MR spends directly to cover unbalanced conditionals, a 0x50-leading stack element, small-integer opcodes as keys and a 0x7fffffff OP_CHECKSIGADD counter in both leaf versions. | [FND-331634](https://shrincs.review/findings/FND-331634/) · [FND-332029](https://shrincs.review/findings/FND-332029/) · [FND-332178](https://shrincs.review/findings/FND-332178/) · [FND-332410](https://shrincs.review/findings/FND-332410/) |