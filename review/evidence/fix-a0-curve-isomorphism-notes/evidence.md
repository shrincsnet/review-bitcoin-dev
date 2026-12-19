# Recorded evidence — Correct isomorphism and torsion notes for the a = 0 curve family

Question: Should the isomorphism and torsion analysis for y^2 = x^3 + b be redone with the a = 0 scaling law instead of the a = -3 constraints?

## FND-105226 — Sextic-residue cosets are F_p-isomorphism classes for TASK-079552's a = 0 family

- Severity: **informational** · Reviews: 3
- Full record: [FND-105226](https://shrincs.review/findings/FND-105226/)

GRV-069953 claims b^((p-1)/6) gives 6 sextic cosets but not 6 F_p-isomorphism classes, by analyzing a = -3. TASK-079552 specifies Koblitz a = 0 curves y^2 = x^3 + b, where (x,y)->(u^2 x, u^3 y) sends b -> u^6 b, making the 6 sextic cosets the exact F_p-isomorphism classes.

### What is happening

The note analyzed the wrong curve family. The underlying task explicitly specifies the Koblitz a = 0 family y^2 = x^3 + b (j = 0), not a = -3. When a = 0, any nonzero scaling u in F_p^* gives an F_p-isomorphism (x, y) -> (u^2 x, u^3 y) from E_b to E_{u^6 b}, with no u^4 = 1 restriction. Because p = 2^521 - 1 equals 1 modulo 6, the 6 sextic-residue cosets indexed by b^((p-1)/6) mod p are precisely the 6 F_p-isomorphism classes of y^2 = x^3 + b.

### Why it matters

This is an informational discrepancy in a recorded research note. Pinned curve parameters and verifier code are unaffected, but substituting a = -3 for a = 0 reverses the answer to the task's isomorphism classification.

## FND-105243 — Isomorphism note applies a=-3 constraint to a=0 curves and falsely rejects (x,y)->(4x,8y)

- Severity: **informational** · Reviews: 2
- Full record: [FND-105243](https://shrincs.review/findings/FND-105243/)

GRV-069819 imports the a=-3 condition u^4=1 and j=-6912/(b^2-4) into TASK-080192's a=0 curve family y^2=x^3+b, concluding that b in {37,38,39} are not F_p-isomorphic to {2368,2432,2496}. For a=0, (x,y)->(4x,8y) with inverse (X/4,Y/8) is an exact isomorphism for all three pairs and j=0.

### What is happening

This discrepancy is in the analysis note itself, not in SHRINCS, the P-521 curve parameters, or the node implementation (`doc/p2mr-pqc.md`, lines 167–178). The underlying question explicitly asks about the `a = 0` family `y^2 = x^3 + b` and the explicit map `(x, y) -> (4x, 8y)`. When `a = 0`, scaling sends `0` to `0` with no `u^4 = 1` restriction, the inverse map `(X/4, Y/8)` exists because `2` is invertible modulo `2^521 - 1`, and all six curves have j-invariant `0`. All three pairs are therefore isomorphic over `F_{2^521-1}`.

### Why it matters

The error reverses the mathematical answer recorded in that archived note. Neither P-521 nor Bitcoin verification is affected, but the note should not be cited to claim those `a = 0` curves are non-isomorphic.

## FND-105246 — Sixth-power coset note misses algebraic proof that 12 divides #E_1458 from b=u^6 and p=1 mod 3

- Severity: **informational** · Reviews: 3
- Full record: [FND-105246](https://shrincs.review/findings/FND-105246/)

GRV-069809 verifies 1458 == (2^87*3)^6 mod (2^521-1) but claims 12 | #E_1458 cannot be deduced from the sixth-power coset alone and requires the full group order. On y^2=x^3+u^6 with p=1 mod 3, Q=(0,u^3) has order 3 and x^3=-u^6 has 3 distinct F_p roots, giving a closed order-12 subgroup.

### What is happening

This discrepancy is in the analysis note itself, not in SHRINCS, P-521, or the node (`doc/p2mr-pqc.md`, lines 167–178). On `y^2 = x^3 + b` (`a = 0`) over `p = 2^521 - 1`, `p = 1 (mod 3)`, so a primitive cube root of unity `omega` exists. For any sixth power `b = u^6`, `(0, u^3)` has order `3` and `x^3 + u^6 = 0` splits into three rational roots `-u^2 * omega^i`, yielding full `2`-torsion of order `4`. Together they generate an order-`12` rational subgroup, forcing `12 | #E_1458` directly.

### Why it matters

The error leaves an elementary algebraic fact marked open in that archived note. Neither P-521 nor Bitcoin verification is affected.
