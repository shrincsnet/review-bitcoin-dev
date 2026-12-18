# Recorded evidence — Correct P-521 candidate seed survivor and cofactor tables

Question: Should the P-521 provenance notes use canonical E(-b) roots (b = principal root, negated as p - b) and report the verified small-cofactor candidates S_261 and S_906?

## FND-089096 — Three-torsion in S_930..S_935 lies on +b, not -b, leaving three P-521 twist candidates open

- Severity: **informational** · Reviews: 3
- Full record: [FND-089096](https://shrincs.review/findings/FND-089096/)

GRV-058634 eliminates E(-b_933) and E(-b_935) via 3-torsion and marks E(-b_930) as 6|#E, leaving E(-b_931) alone. For S_930, S_932, S_933, and S_935, the F_p-root of psi_3(x; -b) has non-square RHS, so 3-torsion lies on E(+b) and 3 does not divide #E(-b), leaving three survivors: 931, 933, and 935.

### What is happening

This finding is about a mathematical error in that P-521 seed-screening record, not about SHRINCS or the deployed P-521 verifier. A root x_0 in F_p of the three-division polynomial psi_3(x) gives a rational order-3 point on E(-b) only when x_0^3 - 3*x_0 - b is a square in F_p. For S_930, S_932, S_933, and S_935, the unique F_p-root yields a non-square right-hand side, so the order-3 point lies on E(+b) and forces #E(-b) = 1 (mod 3). Therefore 3 does not divide #E(-b_930), #E(-b_933), or #E(-b_935), leaving three surviving curves: E(-b_931), E(-b_933), and E(-b_935).

### Why it matters

Dropping E(-b_933) and E(-b_935) means point counting on E(-b_931) alone cannot decide the S_930..S_935 window. NIST P-521 parameters and deployed node code are unaffected.

## FND-089179 — Magnitude canonicalization in S_980..S_989 flips four P-521 roots and three 3-torsion results

- Severity: **informational** · Reviews: 3
- Full record: [FND-089179](https://shrincs.review/findings/FND-089179/)

GRV-059165 normalizes b_k < p/2 before negating to -b_k = p - b_k, which evaluates E(+b_k) whenever the principal QR root satisfies b_k > p/2 (S_984, S_985, S_986, S_989). True E(-b_k) has 3-torsion on {981, 984, 989}, 6|#E on {981, 984}, and sole {2,3}-coprime survivor {985}.

### What is happening

This finding is about a root-sign error in that P-521 seed-screening record, not about SHRINCS or the deployed P-521 verifier. The positive P-521 root is the principal quadratic-residue root b_k = (-27/c_k)^((p+1)/4) mod p, not min(b_k, p - b_k). Whenever b_k > p/2, taking p - min(b_k, p - b_k) returns +b_k and tests E(+b_k) instead of E(-b_k). This flip hits S_984, S_985, S_986, and S_989 and corrupts three 3-torsion results: true E(-b_k) has 3-torsion on S_981, S_984, and S_989 (not S_986), leaving S_985 alone as {2,3}-coprime.

### Why it matters

Three of seven valid curves get wrong 3-torsion labels and S_989 is wrongly kept as a survivor. NIST P-521 parameters and deployed code are unaffected.

## FND-089661 — S_120..S_239 has 14 canonical {2,3}-coprime E(-r) survivors, not 16

- Severity: **informational** · Reviews: 3
- Full record: [FND-089661](https://shrincs.review/findings/FND-089661/)

GRV-059063 inherits GRV-058796's min(r, p-r) root-sign flip on 33 QR seeds in S_120..S_239, reporting 16 {2,3}-coprime E(-b_k) survivors. Canonical E(-r) has 10 odd 3-torsion seeds and 14 survivors, dropping 6 false survivors (each certified [3]P=O) and restoring 4 missed ones.

### What is happening

The adopted screen replaces the canonical principal square root r with min(r, p - r), which flips the curve sign on 33 of the 64 quadratic-residue seeds in blocks 120 through 239 and therefore tests the principal curve instead of the negative twist on those seeds. Evaluating the canonical negative-root family directly produces 56 Euler failures, 40 even-order curves, 10 odd-order curves with rational 3-torsion, and 14 coprime survivors. Six indices in the reported 16-curve worklist (129, 130, 171, 191, 214, and 231) carry verified rational points of exact order 3 on the canonical negative twist, while four true survivors (133, 140, 197, and 206) were wrongly excluded.

### Why it matters

For the record's point-counting hand-off, yes: 10 of the 16 entries in its diff against the true survivor set are wrong (6 false inclusions and 4 missed true survivors). The heuristic prime expectation (~0.089) is unchanged, and no pinned node defect follows.

## FND-089249 — Discarded P-521 candidates S_261 and S_906 have exact cofactor 16, refuting none-demonstrated claim

- Severity: **informational** · Reviews: 3
- Full record: [FND-089249](https://shrincs.review/findings/FND-089249/)

GRV-058377 claims no discarded P-521 +b candidate in S_0..S_1134 has cofactor h <= 16 and cites 619 as smallest recorded. Merged GRV-054695 already proved S_261 and S_906 have exact order 16 * q_518 (518-bit prime), verified here via Hasse-unique EC order checks.

### What is happening

An earlier merged record already established two discarded positive-root candidates with exact cofactor `h = 16` (`S_261` and `S_906`), each having order `16` times a 518-bit prime. Independent elliptic-curve scalar multiplication confirms `[16 * q]P = O` and `[16]P != O` on both curves; because `q > 4 * sqrt(p)`, `16 * q` is the unique multiple of `q` in the Hasse interval, certifying `#E = 16 * q` unconditionally.

### Why it matters

Only for record accuracy and the historical stopping-rule question. Because cofactor-16 near-prime curves did occur before `S_1135` and were rejected, the answer is yes (consistent with a strict `h = 1` stopping rule), and the smallest recorded cofactor is at most `16`, not `619`. Pinned node code is unaffected.
