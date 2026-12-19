# Changes and sources — Correct isomorphism and torsion notes for the a = 0 curve family

The notes apply the a = -3 condition (u^4 = 1, j = -6912/(b^2-4)) to a = 0 curves and so wrongly reject valid isomorphisms such as (x,y) -> (4x,8y). For a = 0 the six sextic-residue cosets are exactly the F_p-isomorphism classes. A sixth-power b with p = 1 mod 3 also forces 12 | #E_1458, which the notes miss.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Documents the a = 0 scaling law, the (4x, 8y) isomorphism for the three b pairs, and the order-12 torsion argument for b = u^6, and states that P-521 itself remains an a = -3 curve. | [FND-105226](https://shrincs.review/findings/FND-105226/) · [FND-105243](https://shrincs.review/findings/FND-105243/) · [FND-105246](https://shrincs.review/findings/FND-105246/) |