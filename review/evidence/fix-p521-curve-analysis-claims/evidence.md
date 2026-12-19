# Recorded evidence — Correct theoretical claims in the P-521 curve analysis notes

Question: Should the P-521 notes correct their CM-discriminant statistics, Galbraith-McKee weights, j=1728 and canonical-lift statements, and the P-521 vs Decaf448 qubit comparison?

## FND-090219 — P-521 CM-discriminant minimum omits all-584 SEA records, halves Sato-Tate tails, and double-counts twists

- Severity: **informational** · Reviews: 3
- Full record: [FND-090219](https://shrincs.review/findings/FND-090219/)

A null-result record leaves P-521's exact CM-core minimum unresolved while claiming only 62 full orders exist (missing all-584 SEA runs). It also drops a factor of 2 in the Sato-Tate CDF (halving all four tails) and treats twists E(+-b) as distinct discriminants (N=1166) despite identical |D|.

### What is happening

This finding is about three defects in that CM-discriminant record, not about SHRINCS or NIST P-521. First, it leaves the exact squarefree CM-core minimum unresolved while overlooking two earlier merged records that ran SEA across all 584 valid P-521 seeds, and raw discriminant size cannot rule out a large square factor hiding a small core. Second, its Sato-Tate formula integrates only one end of [0, pi] instead of both symmetric tails (t > 0 and t < 0); the true CDF is (4/(3*pi)) u^(3/2), doubling all four tail probabilities and shifting the N = 583 minimum to 2^517.70. Third, twists E(+b) and E(-b) have traces +t and -t and identical discriminants 4p - t^2, so N = 1166 is invalid.

### Why it matters

The exact CM-core question stays unanswered, heuristic tails are halved, and the twist-doubling row is wrong. NIST P-521 and node code are unaffected.

## FND-102057 — Galbraith-McKee near-prime weights give 4.29, not 4.854

- Severity: **informational** · Reviews: 2
- Full record: [FND-102057](https://shrincs.review/findings/FND-102057/)

GRV-068070 uses naive 2-/3-adic weights (1, 2/5, 1/2, 2/5, 1/4; sum 2.55) instead of exact GL_2(Z/l^k Z) Haar weights (3/4, 16/45, 1/2, 4/15, 3/8; sum 809/360) for p = 2^521 - 1. True Galbraith-McKee total over 1,166 curves is 4.292 (4.277 with ln p), not 4.854.

### What is happening

This discrepancy is in that archived note, not in SHRINCS, P-521, or Bitcoin verification. It applies naive uniform-integer geometric conditional weights `(1, 2/5, 1/2, 2/5, 1/4)` (sum `2.55`) to the prime-order rate `1.904`. Under the exact `GL_2(Z/l^k Z)` distribution for `p = 2^521 - 1` (`p == -1 mod 2^521`, `p == 4 mod 9`), the true valuation densities are `P(v_2 = 0..3) = (1/3, 1/4, 1/6, 1/8)` and `P(v_3 = 0,1) = (5/8, 2/9)`, giving weights `(3/4, 16/45, 1/2, 4/15, 3/8)` (sum `809/360 = 2.2472`) and total `4.292` with `ln(p/h)` (`4.277` with `ln p`), not `4.854`.

### Why it matters

Deployed P-521 parameters and verification are unaffected. However, a reader or analyst calibrating the planned 607-curve SEA benchmark against this table inherits per-cofactor expectations off by up to `+50%` (`h = 6`), `+33%` (`h = 2`), and `-33%` (`h = 8`), plus a `+13%` inflated total.

## FND-102252 — Fixing a = -3 does not exclude j = 1728 (b = 0 gives y^2 = x^3 - 3x)

- Severity: **informational** · Reviews: 2
- Full record: [FND-102252](https://shrincs.review/findings/FND-102252/)

GRV-068261 claims a = -3 curves cannot have j = 1728 and exclude special automorphism curves. Over p = 2^521 - 1, b = 0 gives the smooth curve y^2 = x^3 - 3x with Delta = 1728 != 0, j = 1728, |Aut| = 4, and supersingular order p + 1 = 2^521. Only b != 0 (not a = -3) excludes j = 1728.

### What is happening

This discrepancy is in that archived note, not in SHRINCS, P-521, or Bitcoin verification. Over `p = 2^521 - 1` (`p > 3`), fixing `a = -3` rules out `j = 0` because `4 * a^3 = -108 != 0 (mod p)`, but it does **not** rule out `j = 1728`. Setting `b = 0` produces the smooth elliptic curve `y^2 = x^3 - 3x`, which has nonzero discriminant `Delta = -16 * (-108) = 1728`, `j = 1728`, order-4 automorphism `(x, y) -> (-x, i*y)` over `F_{p^2}`, and supersingular order `p + 1 = 2^521`. For P-521, `j = 1728` is excluded by `b != 0` (enforced by `c * b^2 = -27 (mod p)` and the nonzero deployed `b`), not by `a = -3`.

### Why it matters

Deployed P-521 parameters and verification are unaffected because P-521 has nonzero `b` and `j not in {0, 1728}`. However, a reader or implementer relying on `a = -3` alone to exclude `j = 1728` or supersingular curves overlooks the valid `b = 0` curve `y^2 = x^3 - 3x`.

## FND-102335 — Canonical lift and Frobenius are non-trivial over prime field F_p

- Severity: **informational** · Reviews: 3
- Full record: [FND-102335](https://shrincs.review/findings/FND-102335/)

A merged record claims Satoh's canonical lift does not exist over prime fields (d=1) because Frobenius is the identity. That conflates field Frobenius with the degree-p curve Frobenius: every ordinary E/F_p (including secp521r1) has a unique non-trivial canonical lift over Z_p.

### What is happening

This discrepancy concerns that record, not SHRINCS or Bitcoin consensus. The claim confuses the field automorphism x -> x^p with the curve's geometric Frobenius endomorphism (x, y) -> (x^p, y^p), which has degree p and satisfies pi^2 - t*pi + p = 0. By Deuring and Lubin-Serre-Tate theory, every ordinary curve over F_p — including P-521 (t != 0 mod p) — has a unique non-trivial canonical lift over Z_p whose lifted Frobenius has degree p and eigenvalue alpha == t != 1 (mod p). Computations over F_3, F_5, and F_7 verify non-trivial canonical lifts and the exact precision-p^2 SSSA obstruction. Satoh's algorithm is impractical on P-521 because Phi_p has degree p + 1 = 2^521, not because d = 1 trivializes the lift.

### Why it matters

Pinned P-521 constants in src/crypto/p521.cpp lines 94-112, Schnorr verification in doc/p2mr-pqc.md lines 167-178, and SSSA's failure for t != 1 are unaffected. A reader relying on the record would falsely conclude that prime-field curves lack canonical lifts and precision-p^2 lifting behavior.

## FND-089507 — P-521 vs Decaf448 matrix mixes qubit models, rating 448-bit Decaf448 higher than 521-bit P-521

- Severity: **informational** · Reviews: 3
- Full record: [FND-089507](https://shrincs.review/findings/FND-089507/)

Row 'Quantum / CRQC Reality' of the P-521 vs Decaf448 matrix (line 81) pairs Chevignard 2026's 1,895 logical qubits (1.588x secp256k1) for 521-bit P-521 with '~1.7x secp256k1' (linear/Roetteler ratio) for 448-bit Decaf448, falsely making 448-bit Decaf448 look larger (~2,028) than 521-bit P-521.

### What is happening

This finding is about the P-521 vs. Decaf448 comparison matrix, not the SHRINCS signature scheme. Line 81 mixes two incompatible quantum circuit models across the same comparison row and inverts the ordering between a 448-bit curve and a 521-bit curve. The `~1.7x` figure comes from older linear-width circuits such as Roetteler et al. 2017, where Decaf448 requires `4,060` logical qubits (`1.74x` `secp256k1`'s `2,330`) and P-521 requires `4,719` (`2.03x`). Placing `~1.7x` next to Chevignard et al. 2026's `1,895` (`1.59x`) makes 448-bit Decaf448 appear to need more logical qubits (`~2,028`) than 521-bit P-521.

### Why it matters

Readers comparing the two candidate curves against `secp256k1` get an inverted quantum-width ranking (`Decaf448 > P-521`) from mismatched circuit baselines. Both curves remain broken by a cryptographically relevant quantum computer, so this is an informational documentation discrepancy.
