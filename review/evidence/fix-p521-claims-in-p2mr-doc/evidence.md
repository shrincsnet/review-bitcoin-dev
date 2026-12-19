# Recorded evidence — Correct P-521 parameter-selection and nonce-bias claims in doc/p2mr-pqc.md

Question: Should doc/p2mr-pqc.md stop claiming that fixing a=-3 rules out GLV endomorphisms, misstating the E-521 subgroup order, citing wrong a=0 tables, and asserting a zero-variance seed-window model?

## FND-105479 — Fixing a = -3 over F_{2^521-1} does not preclude a degree-3 GLV endomorphism (j = 54000)

- Severity: **informational** · Reviews: 3
- Full record: [FND-105479](https://shrincs.review/findings/FND-105479/)

A merged research note claims fixing a = -3 over F_{2^521-1} makes j generic (Aut = 2) so no GLV endomorphism can be forced by choosing b alone. Choosing b = 22*sqrt(5)/25 gives j = 54000 (CM discriminant -12) and an explicit F_p-rational degree-3 endomorphism phi with phi^2 = -[3].

### What is happening

This finding is about an algebraic error in a merged research note, not about SHRINCS or the deployed P-521 curve parameters. The note conflates curve automorphisms (degree-1 maps, which require j = 0 or 1728) with higher-degree GLV endomorphisms. Because p = 2^521 - 1 is 1 modulo 5 and 1 modulo 3, both sqrt(5) and sqrt(-3) lie in the field. Choosing b = 22*sqrt(5)/25 with a = -3 gives j = 54000 (complex multiplication by discriminant -12), where Aut = 2 yet an explicit rational degree-3 endomorphism phi satisfies phi^2(P) = -[3]P for every curve point.

### Why it matters

The deployed P-521 curve is unaffected (its j-invariant is not 54000), and finding a SHA-1 seed preimage for a chosen b remains a separate barrier. However, the note's universal claim that fixing a = -3 algebraically prevents any b-selected GLV endomorphism is false.

## FND-105796 — E-521 prime subgroup order is 519-bit, not 521-bit or 446-bit; exact TV is 2^-507.593

- Severity: **informational** · Reviews: 3
- Full record: [FND-105796](https://shrincs.review/findings/FND-105796/)

A merged P-521 nonce-bias null-result record misstates Curve E-521's prime subgroup order l as 521-bit, and its follow-up substitutes the 446-bit Decaf448 scalar order as l. E-521's l is 519-bit, with exact 1024-bit reduction TV r(l-r)/(l*2^1024) ≈ 2^-507.593 (upper bound 2^-505.339).

### What is happening

This discrepancy is in a P-521 arithmetic record, not in SHRINCS or node code. Curve E-521's prime subgroup order l is 519-bit (2^519 - 337554...5765), neither 521-bit nor 446-bit; the 2^446 - 13818... expression is the 446-bit Decaf448 scalar order. With 2^1024 = q*l + r, the exact total variation distance is r(l-r)/(l*2^1024), about 2^-507.593, whereas the upper bound r/2^1024 is about 2^-505.339.

### Why it matters

The qualitative below-2^-500 conclusion survives, and no P-521 parameter, curve constant, or consensus rule changes. However, the record states two conflicting wrong bit lengths for E-521 and routes follow-up work to the unrelated Decaf448 scalar order instead of E-521's exact distance.

## FND-105921 — Small-factor table computes a = -3 curves instead of the requested a = 0 curves for b = 2063 and 2111

- Severity: **informational** · Reviews: 3
- Full record: [FND-105921](https://shrincs.review/findings/FND-105921/)

A merged research note answering a wave-5 task on a = 0 curves y^2 = x^3 + b (b = 2063, 2111) over F_{2^521 - 1} instead computes a = -3 curves y^2 = x^3 - 3x + b, yielding completely different group orders, parities, and small-factor profiles for n - 1 and n + 1 below 200,000.

### What is happening

This finding is about a curve-family mismatch in a merged research note, not about SHRINCS or the deployed P-521 verifier. The task explicitly specifies y^2 = x^3 + b (a = 0, j = 0) and contains no a = -3 equation. For the requested a = 0 curves over F_{2^521 - 1}, b = 2111 has odd order 3 * 13 * C516 (with rational 3-torsion point (0, sqrt(2111))), n - 1 = 2^2 * 7 * C517, and n + 1 = 2 * 5 * 167 * 1181 * C501, while b = 2063 has odd order divisible by 5^2 * 7 * 40867 * 46471, n - 1 = 2 * 3 * 17 * C515, and n + 1 = 2^2 * 13 * 293 * C508.

### Why it matters

Deployed P-521 and node verification are unaffected. However, the note's orders and small-factor table answer the wrong curve family and cannot evaluate the requested a = 0 slice.

## FND-115960 — Post-P-521 seed-window null result falsely claims model, hit rate, and variance are absent

- Severity: **informational** · Reviews: 2
- Full record: [FND-115960](https://shrincs.review/findings/FND-115960/)

Confirms MIS-002460 on GRV-077698: TASK-083311 and prior merged records define the srand48/drand48 seed-window model and Galbraith-McKee rate q=0.00163242 (Var=374,652.30, SD=612.09). Exact hits at t=871002725 (k_QR=312) and t=871002726 (k_QR=628) refute its zero-variance claim.

### What is happening

This discrepancy affects only the archived record, not P-521 parameters or signature verification. The question text and thousands of earlier merged records define the POSIX seed-stream model, the 1,800-timestamp window, and the Galbraith-McKee per-quadratic-residue hit probability 0.00163242, yielding analytic geometric mean 612.59, variance 374,652.30, and standard deviation 612.09. Verified prime-order first hits on the window's first two timestamps occur at distinct quadratic-residue ranks 312 and 628 (raw blocks 654 and 1,296), refuting the zero-variance claim. Moreover, 1,800 is the count of timestamp streams, not a single-run censoring cap.

### Why it matters

Curve constants and node verification are unaffected. However, a reader relying on this record would falsely treat the post-window variance benchmark as undefined or zero-variance instead of a characterized distribution whose full 1,800-stream empirical measurement is blocked on elliptic-curve point counting.
