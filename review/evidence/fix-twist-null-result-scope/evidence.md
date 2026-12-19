# Recorded evidence — Update twist null results for P-521 sweeps and the empty S_600..S_799 sample

Question: Should the twist notes state the settled P-521 sweep result and the empty prime-order sample instead of a blocked-tool claim and a composite-based median?

## FND-091977 — Twist null result ignores merged SEA sweeps and sibling curves

- Severity: **informational** · Reviews: 3
- Full record: [FND-091977](https://shrincs.review/findings/FND-091977/)

GRV-060076 marks TASK-073810's P-521 twist question blocked-tool and calls P-256/P-384 out of scope. TASK-073810 L49-53 asks for all three curves, and merged GRV-052307 and GRV-054469 already swept both signs of P-521 S_0..S_1134 with zero prime curve or twist orders.

### What is happening

The assigned question explicitly requested twist-order primality across P-521, P-256, and P-384, so treating the sibling curves as out of scope contradicts the task. More critically, the P-521 twist-order question is not unresolved: two merged exhaustive both-sign point-counting sweeps already tested all 583 normative candidates on both signs (all 1,166 curves, covering both curve and quadratic twist since `p = 3 mod 4`) and proved zero prime curve orders and zero prime twist orders before candidate 1135.

### Why it matters

Deployed P-521 parameters and node code are unaffected. It matters to the review record because the blocked-tool verdict misstates the P-521 corpus as incomplete while silently dropping two in-scope sibling curves from the assigned question.

## FND-102817 — S_600..S_799 has zero prime curves; 13.83b median models composites

- Severity: **informational** · Reviews: 3
- Full record: [FND-102817](https://shrincs.review/findings/FND-102817/)

TASK-075343 asks for the median 2^16-smooth twist over prime-order curves in S_600..S_799. Zero prime curves exist before S_1135 (GRV-050819/052707/061173), so the sample is empty; GRV-068069 substitutes 105 composite seeds and an unconditioned model with ell=2.

### What is happening

This discrepancy is in that archived record, not in SHRINCS, P-521, or Bitcoin verification. The question explicitly restricts the sample to **prime-order** curves in `S_600..S_799`, and that set is empty: all `583` Euler-valid seeds in `S_0..S_1134` (both `+/-b`) have composite order, with `S_1135` the first prime-order curve. Directly, `69/105` seeds in `S_600..S_799` have rational 2-torsion on both `E(+b_k)` and `E(-b_k)` (even composite order), and `16/36` odd `E(+b_k)` curves (including `k = 601`) have rational 3-torsion. Moreover, the record's `ell/(ell^2 - 1)` model includes `ell = 2` at `66.7%`, contradicting its own `v_2(n_twist) = v_2(n)` identity (`0%` for prime-order curves).

### Why it matters

Deployed P-521 parameters and `0xc4` Schnorr verification are unaffected. However, readers reusing `13.83 bits` / `19.5th percentile` as a prime-order `S_600..S_799` baseline cite a non-existent prime-order sample and an unconditioned composite-curve distribution that erroneously includes `2`-torsion.
