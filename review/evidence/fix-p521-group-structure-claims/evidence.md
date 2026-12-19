# Recorded evidence — Correct P-521 group-order, twist and torsion statements in docs

Question: Should the P-521 group-order, twist and torsion statements be corrected to match exact arithmetic on p = 2^521 - 1 and CURVE_N?

## FND-103082 — P-521 Frobenius trace is 1 mod 11, not 2; merged note conflates #E(F_11)=11 with CURVE_N

- Severity: **informational** · Reviews: 2
- Full record: [FND-103082](https://shrincs.review/findings/FND-103082/)

GRV-068341 claims P-521 trace t is 2 mod 11 (not 1) by substituting #E(F_11) = 11 for the 521-bit group order CURVE_N. Exact arithmetic on pinned p = 2^521 - 1 and CURVE_N gives p == 1 and n == 1 (mod 11), so t = p + 1 - n == 1 (mod 11), inverting its verdict.

### What is happening

This error is in the merged note, not in SHRINCS or P-521. It substitutes `#E(F_11) = 11` (the point count of the unrelated curve `y^2 = x^3 - 3x + 2` over `F_11`) for the 521-bit group order `n = #E(F_p) = CURVE_N` over `F_p` (`p = 2^521 - 1`). Using pinned P-521 parameters gives `p == 1 (mod 11)` and `n == 1 (mod 11)`, so `t = p + 1 - n == 1 (mod 11)`, not `2`.

### Why it matters

Pinned P-521 parameters (`src/crypto/p521.cpp` lines 94-112) and `0xc4` Schnorr verification (`doc/p2mr-pqc.md` lines 167-178) are unaffected, and `t == 1 (mod 11)` is an ordinary 1-in-11 residue coincidence. However, a reader relying on the merged note gets the wrong residue (`2` instead of `1`) and the inverted yes/no conclusion on `t == 1 (mod 11)`.

## FND-103776 — Negating b does not preserve prime order on P-521

- Severity: **informational** · Reviews: 3
- Full record: [FND-103776](https://shrincs.review/findings/FND-103776/)

GRV-068748 claims the prime-order criterion is invariant under b -> -b. Over p = 2^521 - 1 (3 mod 4), b -> -b maps E_b to its quadratic twist E_{-b} of order 2(p+1) - CURVE_N, which is composite and divisible by 35 (5 * 7), refuting the invariance claim.

### What is happening

That prime-order claim is false. Because the prime field modulus leaves remainder three when divided by four, minus one is not a square in the field, so negating the curve constant transforms the curve into its nontrivial quadratic twist and flips the sign of its Frobenius trace. For the pinned prime-order curve itself, the negated curve has a composite group order divisible by five and seven, hence by thirty-five.

### Why it matters

This is an informational discrepancy in a recorded research note. While the quadratic-residue check depends only on the square of the constant, prime order depends on the chosen sign and must be tested separately for the curve and its twist. Pinned curve parameters and signature verification are unaffected.

## FND-104108 — P-521 twist full 5-torsion lives over F_{p^5}, not F_p

- Severity: **informational** · Reviews: 3
- Full record: [FND-104108](https://shrincs.review/findings/FND-104108/)

For the NIST P-521 twist E', p = 1 mod 5 and v_5(#E') = 1 make Frobenius nontrivial unipotent on E'[5], so full 5-torsion first appears over F_{p^5} (k_5 = 5), not F_p; only a cyclic order-5 subgroup is rational. k_7 = 6 and E'(F_p)[35] = Z/35.

### What is happening

This is not about SHRINCS itself; it concerns archived review notes about the NIST P-521 twist. The order of p modulo 5 being 1 shows only that the 5th roots of unity lie in F_p, not that full 5-torsion is rational. Because the twist order is divisible by 5 exactly once, only a cyclic subgroup of order 5 is rational. Frobenius on E'[5] has polynomial (X - 1)^2 modulo 5 and is a nontrivial unipotent operator of order 5, so full 5-torsion first appears over F_{p^5}: k_5 = 5. For 7, eigenvalues 1 and 3 modulo 7 give k_7 = 6. E'(F_p)[35] is cyclic of order 35.

### Why it matters

A reader finding the field where all 5-torsion points become rational would use F_p instead of F_{p^5} and could treat the 25-point 5-torsion group as rational over F_p. The rational 35-torsion is still cyclic of order 35, and no SHRINCS or node-verification property changes.

## FND-104608 — A merged P-521 record puts rational 3-torsion on both signs of the same 438 curves

- Severity: **informational** · Reviews: 2
- Full record: [FND-104608](https://shrincs.review/findings/FND-104608/)

A merged null result says the same 438 of 584 QR candidates have an F_p-rational 3-torsion point on both +b and -b. The psi_3 root counts match on both signs, but each root gives a point on one sign only: 204 candidates have 3 | #E(+b), 234 have 3 | #E(-b), none has both.

### What is happening

This is about the record's reading of its own count, not about SHRINCS. The root counts are right, but each root of
psi_3 gives a point of order 3 on one sign only: 204 candidates have it on +b, 234 on -b, none on both. Half of the
876 signed curves the sentence names have no rational point of order 3.

### Why it matters

Read as written, the sentence makes "psi_3 has a root" a test for 3 | #E on each sign. Used as a gate on E(+b), that
test wrongly discards the 234 candidates whose 3-torsion is on the twist. The sentence also contradicts the standard twist
pairing over this field: the two orders add up to 2^522, which is 1 mod 3. P-521 itself is unaffected.

## FND-103885 — Weil restriction of base-changed P-521 over F_{p^m} is not F_p-isogenous to E^m

- Severity: **informational** · Reviews: 3
- Full record: [FND-103885](https://shrincs.review/findings/FND-103885/)

An archived descent note claims the Weil restriction of base-changed P-521 from F_{p^m} to F_p is isogenous to E^m. That splitting holds only geometrically over F_p-bar; over F_p the Frobenius polynomial is T^(2m) - t_m*T^m + p^m != (T^2 - t*T + p)^m for every m >= 2.

### What is happening

This discrepancy is an algebraic-geometry error in an archived record and does not affect SHRINCS or node verification. The Weil restriction `A_m = Res_{F_{p^m}/F_p}(E_{F_{p^m}})` splits as `E^m` only over an algebraic closure, not over `F_p`. Over `F_p`, Frobenius permutes the factors cyclically, giving characteristic polynomial `T^(2m) - t_m*T^m + p^m` (zero `T^(2m-1)` coefficient), whereas `E^m` has `(T^2 - t*T + p)^m` (coefficient `-m*t != 0`). By Tate's isogeny theorem, `A_m` is never `F_p`-isogenous to `E^m` for `m >= 2`: `A_2` splits as `E x E'` (including the quadratic twist), and `A_3`, `A_4`, `A_6` contain `F_p`-simple two-dimensional factors.

### Why it matters

Prime-field verification and GHS inapplicability stand. However, a reader analyzing lifted-curve covers who relies on this claim will misidentify `Res_{F_{p^m}/F_p}(E_{F_{p^m}})` as `E^m` over `F_p`, missing both the quadratic twist `E'` and higher-dimensional `F_p`-simple factors.

## FND-103389 — S_940..S_949 is settled (only 940/944/949 Euler-valid, all v_2<=1) and 4|#E does not imply order-4 point

- Severity: **informational** · Reviews: 3
- Full record: [FND-103389](https://shrincs.review/findings/FND-103389/)

A merged note leaves S_940..S_949 open and falsely states that 4 | #E iff a rational order-4 point exists. Direct F_{2^521-1} checks show only S_940 (v_2=0), S_944 (v_2=1), and S_949 (v_2=1) are Euler-valid; none has 4 | #E or 4-torsion, and Z/2 x Z/2 refutes the equivalence.

### What is happening

Both mathematical statements are false, and the ten-seed range is already settled. First, a curve whose two-Sylow subgroup is the Klein four-group has group order divisible by four yet no rational point of order four. Second, the reduced four-division polynomial has degree six, not four. Third, direct evaluation over the five-hundred-twenty-one-bit field shows seven seeds fail the quadratic-residue gate and the three valid seeds (nine hundred forty, nine hundred forty-four, and nine hundred forty-nine) all have two-adic valuation at most one on both signs, giving zero four-torsion curves.

### Why it matters

This is an informational discrepancy in a recorded note. Readers would accept a false group-theory equivalence and think the range remains open when it is closed. Pinned curve parameters and signature verification are unaffected.

## FND-103659 — First-ten P-521 early-abort table misclassifies S_4, S_8, and S_14 torsion and has wrong totals

- Severity: **informational** · Reviews: 3
- Full record: [FND-103659](https://shrincs.review/findings/FND-103659/)

A null-result table of the first ten Euler-valid P-521 seed candidates misclassifies S_4 (claims 5, actual none), S_8 (claims none, actual 2), and S_14 (claims 5, actual 2) due to a discriminant-only 2-torsion shortcut, malformed 5-division polynomial, and missing y-rationality check.

### What is happening

This is a calculation error in a P-521 seed-selection record, not a defect in SHRINCS itself or in P-521 parameters. Under the principal square-root sign matching the published curve, S_8 and S_14 each have full rational 2-torsion (smallest divisor 2), while S_4 has no rational 2-, 3-, or 5-torsion (none). A square discriminant allows zero or three roots, so it cannot clear 2-torsion, and the 5-torsion step omits the y-coordinate square check while citing a malformed sparse polynomial. The prose also states one or three survivors and six plus two plus three equals eleven outcomes for ten curves.

### Why it matters

P-521 parameters, node code, and consensus rules are unaffected. However, reusing the table or its follow-up prompt skips S_4 and tests S_8 for 7-torsion even though 4 already divides S_8's order.
