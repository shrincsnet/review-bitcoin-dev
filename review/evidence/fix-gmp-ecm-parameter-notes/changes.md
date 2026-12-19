# Changes and sources — Fix GMP-ECM parametrization and replay commands in the factoring notes

-param 1 and -param 3 are batch Montgomery curves with guaranteed torsion divisibility of 4, not Z/12Z or Z/2xZ/8Z. -sigma with -c does not step s0+i, and omitting B2 silently selects a default B2. The notes need accurate constructions and replay commands that pin both bounds and each curve.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Documents the real meaning of GMP-ECM's -param 1/-param 3 and gives a replay loop that uses a distinct explicit curve per run and passes both B1 and B2. | [FND-105371](https://shrincs.review/findings/FND-105371/) · [FND-106503](https://shrincs.review/findings/FND-106503/) |