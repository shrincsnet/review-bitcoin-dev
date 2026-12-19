# Recorded evidence — Use recorded exact orders and fix seed validity notes for P-521 seeds

Question: Should notes claiming that an exact order is missing, or that a seed yields valid curves, be replaced by the merged order table and the Euler-gate result?

## FND-091279 — S_1013 exact orders already give primes below 200,000 on both signs

- Severity: **informational** · Reviews: 3
- Full record: [FND-091279](https://shrincs.review/findings/FND-091279/)

GRV-059980 claims primes 17..199,999 are undetermined for S_1013 without SEA and leaves +b_1013 open as possibly prime-order. Earlier GRV-052369:205 and GRV-050819:193 already give exact #E(+b_1013), where 10651 and 32029 divide #E(+b_1013) and 3^2, 13, 131591 divide #E(-b_1013).

### What is happening

This finding is about an archived S_1013 null-result record rather than the SHRINCS scheme or P-521 itself. Two earlier merged records already published the exact order n_+ of E(+b_1013) (fixing n_- = 2^522 - n_+ for E(-b_1013)). Replaying POSIX srand48(871002724) anchored to CURVE_B in src/crypto/p521.cpp, lines 94-112, and verifying via Jacobian point multiplication confirms n_+ * P = O on E(+b_1013) and n_- * Q = O on E(-b_1013). Exhaustive trial division across all 17,984 primes below 200,000 resolves the entire requested range: E(+b_1013) is divisible by 10651 and 32029 (disqualifying prime order), and E(-b_1013) is divisible by 3^2, 13, and 131591.

### Why it matters

Leaving E(+b_1013) open as a possible prime-order candidate before S_1135 and reporting primes 17 through 199,999 as undetermined contradicts established exact-order data showing S_1013 is composite on both signs.

## FND-091796 — Recorded orders already fix this window's traces

- Severity: **informational** · Reviews: 3
- Full record: [FND-091796](https://shrincs.review/findings/FND-091796/)

The blocked note says this window has no point count, so no discriminant can be decided. A merged record already lists both orders for each of the seventeen curves. The trace is fixed by that order.

### What is happening

This is not about SHRINCS. A merged record of the same seventeen curves already gives an order for each curve and for the other sign. A later record checks that the two orders in a pair add to twice the field size plus two. The trace is the field size plus one minus the order. The blocked note never cites that table, and it still says the window cannot be decided.

### Why it matters

A reader who trusts the note will treat the point count as missing and skip orders that are already written down. The signature rules of the published curve are not in dispute. This check does not recompute the orders, the traces, or the discriminants.

## FND-091882 — This seed already has both orders on record

- Severity: **informational** · Reviews: 3
- Full record: [FND-091882](https://shrincs.review/findings/FND-091882/)

The null result says this seed has no deposited exact order, so the trace and the discriminant cannot be formed. A merged table already prints both orders for that seed and marks both composite.

### What is happening

This is not about SHRINCS. A merged table for the same seed already prints an order for each sign and marks both composite. The trace is the field size plus one minus the order. The null result says this seed is absent from the deposited orders, and it does not cite that row.

### Why it matters

A reader who trusts the note will treat the exact order as missing and will not use the row already written down. The signature rules of the published curve are not in dispute. This check does not recompute the order, the trace, or the discriminant.

## FND-102893 — Seed S_509 fails the Euler QR gate over P-521, so neither E(+b_509) nor E(-b_509) exists

- Severity: **informational** · Reviews: 3
- Full record: [FND-102893](https://shrincs.review/findings/FND-102893/)

GRV-068422 claims seed S_509 yields an Euler-valid P-521 candidate and reports even parity, no 11-torsion, and twist 13-torsion on E(+/-b_509). Exact LCG replay and Jacobi/Euler checks prove (-27/c_509) is a non-residue mod (2^521-1) at both w=40 and w=41 (and at S_508); no curves exist.

### What is happening

This discrepancy is in the merged note, not in SHRINCS or P-521. Replaying the `srand48(871002724)` stream anchored at published P-521 block 1135 shows that block 509 fails the Euler quadratic-residue gate: `-27/c` is a quadratic non-residue modulo `2^521 - 1` under both 40-bit and 41-bit head widths (and block 508 also fails). Because no curve coefficient `b` exists in the prime field, neither the curve nor its twist exists, and the reported torsion table describes nonexistent curves.

### Why it matters

Pinned P-521 parameters (`src/crypto/p521.cpp` lines 94-112) and Schnorr verification (`doc/p2mr-pqc.md` lines 167-178) are unaffected. However, a reader relying on the note would wrongly treat seed 509 as an admissible P-521 candidate with verified 2-, 11-, and 13-torsion behavior instead of an Euler-rejected seed.
