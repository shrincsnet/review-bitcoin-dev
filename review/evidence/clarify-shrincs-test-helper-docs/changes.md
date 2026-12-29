# Changes and sources — Correct leaf-count and counter descriptions in the SHRINCS test helpers

The HashCover test calls a depth-24 unbalanced tree one with 24 leaves, but it has 25 stateful leaves, and counter 25 is the first with no position. ShrincsKey says its counter counts stateful signatures, but it advances on every default call, including calls that fall back to stateless signing. Only comments and docstrings change, plus a direct check of the final leaf positions.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/test_framework/p2mr.py` | Document that the counter advances on every non-stateless sign() call, before the signing path is chosen, so it is not a count of stateful signatures. | [FND-169195](https://shrincs.review/findings/FND-169195/) |