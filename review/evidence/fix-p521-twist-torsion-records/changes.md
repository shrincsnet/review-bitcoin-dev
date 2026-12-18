# Changes and sources — Correct twist torsion census and curve-order records for the a=-3 family

Several records use j=0 order tables for the a=-3 curve family, miscount 3-torsion in the twist census, or apply a flawed residue weighting. Others give the wrong normalized trace or miss torsion on the seed-1087 curve. This PR rewrites each record with the corrected values and states the population behind every percentage.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Records that the P-521 curve has a = -3 and is not j = 0, so j = 0 order tables cannot be applied to it or its twists. | [FND-099001](https://shrincs.review/findings/FND-099001/) · [FND-099226](https://shrincs.review/findings/FND-099226/) |