# Recorded evidence — Add P-521 LiftX tests for x-coordinates shared with the twist

Question: Should the P-521 LiftX tests and documentation cover x-coordinates that are shared between E(+b) and E(-b), such as x = 4 and x = 8?

## FND-089675 — P-521 twist comparison omits x-only sign collisions (59.43b) and shared E(-b) coordinate x = 4

- Severity: **informational** · Reviews: 2
- Full record: [FND-089675](https://shrincs.review/findings/FND-089675/)

GRV-059073 quotes 60.43-bit P-521 and 2.00-bit Ed448 leakage for an x-only oracle and states LiftX rejects 100% of twist inputs. X-only +/-k collisions cut exact joint leakage to 59.428076 bits (P-521) and 1.50 bits (Ed448), and LiftX accepts x-coordinates shared with E(-b) such as x = 4 and x = 8.

### What is happening

This finding is about a merged P-521 vs. Ed448 twist comparison record, not the SHRINCS signature scheme. Both statements are inaccurate. First, an x-only oracle identifies `k*P` and `(-k)*P`: on P-521's odd subgroup `M = 5 * 7 * 69697531 * 635884237`, `±k` collisions reduce exact joint leakage from `log2(M) = 60.4281` bits to `log2(M/2) = 59.428076` bits (and on Ed448's order-4 subgroup, `{0}`, `{2}`, `{1, 3}` gives `1.50` bits of Shannon entropy, not `2.00` bits). Second, while `LiftX` rejects all x-coordinates of the same-x non-residue twist `d*y^2 = x^3 - 3x + b`, the isomorphic twist `E(-b): y^2 = x^3 - 3x - b` shares roughly 25% of x-coordinates with `E(+b)`—concretely `x = 4` and `x = 8` are quadratic residues on both curves and are accepted by `LiftX` (lifted onto `E(+b)`).

### Why it matters

The record overstates x-only twist leakage by 1 bit on P-521 (0.5 bit on Ed448) and blurs the distinction between same-x QNR twists and negated-`b` twists. Because `p521.cpp` is verification-only and always lifts onto `E(+b)`, severity is informational.
