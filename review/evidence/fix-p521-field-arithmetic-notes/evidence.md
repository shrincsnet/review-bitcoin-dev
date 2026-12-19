# Recorded evidence — Correct field-arithmetic and circuit-cost statements in the P-521 notes

Question: Should the P-521 notes be corrected so the Brent-Kung adder cost, the Decaf448 exponent weight, the cube-root-of-unity role and the RNS attribution match the cited sources?

## FND-097685 — The Brent-Kung EAC row is two generic adders, not the wrap-around circuit

- Severity: **informational** · Reviews: 3
- Full record: [FND-097685](https://shrincs.review/findings/FND-097685/)

Merged write-up prices Brent-Kung end-around-carry as two generic out-of-place adders (~5,136 Toffolis, T-depth ~40). The 2004 paper's modulo 2^n-1 circuit is one wrap-around adder: 5n-6 out-of-place and 10n-11 in-place. Cited lines are classical limb carry. Kogge-Stone 10,420 / T-depth 11 holds.

### What is happening

This is not about the hash-based signature scheme. The paper's addition modulo 2^n-1 is one wrap-around carry-lookahead circuit, not two generic adders: extra propagate bits p[0, 2^t], overflow written into bit 0, and extra gates for the remaining wrap-around carries. Out-of-place that circuit is 5n-6 Toffolis and n-2 ancillas (2,599 and 519 at n=521). In-place it is 10n-11 Toffolis and 2n-2 ancillas (5,199 and 1,040). Two copies of the generic integer formula do equal 5,136 Toffolis and T-depth 40. The Kogge-Stone 10,420 / T-depth 11 integers hold independently and are not this defect.

### Why it matters

A reader who takes that Brent-Kung row as the paper's modulo 2^n-1 cost will overstate Toffolis twofold versus the dedicated out-of-place wrap-around circuit, and understate versus the in-place circuit. Named curve bytes and the classical limb carry are unchanged.

## FND-104629 — Decaf448 inverse-sqrt exponent 2^446-2^222-1 has Hamming weight 445, not 225; P-521's 2^519-1 is 519

- Severity: **informational** · Reviews: 2
- Full record: [FND-104629](https://shrincs.review/findings/FND-104629/)

TASK-078876 gives weights 519 (P-521) and 225 (Decaf448). 2^446-2^222-1 = bits 0..221 ones (222) + bit 222 zero + bits 223..445 ones (223) = 445 ones, 1 zero. 225 is 220 short: binary chain 446 sq + 444 mul, not 224 mul; P-521 side 519 ones/518 mul is right.

### What is happening

The P-521 count is right; the Decaf448 count is 445. Subtracting 2^222 from 2^446 sets bits 223..445
(223 ones); subtracting one more borrows down to bit 0, so bits 0..221 are ones (222) and bit 222 is
the single zero: 222 + 223 = 445 ones in a 446-bit number.

### Why it matters

Weight drives the binary method: 445 squarings plus 445 - 1 = 444 multiplies, so 889 ops, not the
669 implied by 225; and Decaf448 keeps 74 fewer multiplies than P-521's 518, not 294.

## FND-097985 — Cube roots of unity are consumed in F_p field arithmetic, not GLV scalar splitting

- Severity: **informational** · Reviews: 3
- Full record: [FND-097985](https://shrincs.review/findings/FND-097985/)

GRV-064600 gives exact cube roots 3^((p-1)/3) and its square mod p=2^521-1, but L36-38, L41-42, and L83-84 claim they live in scalar decomposition rather than field arithmetic (contradicting L4 and L7-8). Actually beta lives in F_p via phi(x,y)=(beta*x mod p,y), while splitting uses lambda mod q.

### What is happening

This is not about SHRINCS or the deployed curve itself, whose equation uses a = -3 and admits no such map. For j = 0 curves y^2 = x^3 + b over a prime field congruent to 1 modulo 3, the cube roots of unity modulo the prime p are field elements consumed directly in field arithmetic to evaluate (x, y) -> (beta * x mod p, y), costing one field multiplication per endomorphism evaluation. Scalar splitting divides scalars modulo the subgroup order q using a distinct eigenvalue lambda satisfying lambda^2 + lambda + 1 = 0 mod q, never beta.

### Why it matters

Conflating base-field constants modulo p with scalar-ring eigenvalues modulo q contradicts the text's own opening summary and misleads readers evaluating endomorphism runtime costs or implementing scalar splitting on curves with a = 0.

## FND-087422 — P-521 RNS note uses its own bound and the wrong coauthor names

- Severity: **informational** · Reviews: 2
- Full record: [FND-087422](https://shrincs.review/findings/FND-087422/)

The null result's modulus table matches ceil((521+k)/w) for its own headroom. ePrint 2026/280 names Chevignard, Fouque and Schrottenloher. The note's follow-up names Goubin and Martinelli. The abstract states no P-521 modulus count. The PDF returned HTTP 403.

### What is happening

ePrint 2026/280 lists Clémence Chevignard, Pierre-Alain Fouque and André Schrottenloher. Goubin and Martinelli are not on that page. The abstract gives a space of 3.12n plus a lower-order term. For a 256-bit curve it gives 1193 qubits, 22 runs and about 2^38.98 Toffoli gates each. It gives no modulus count for the 521-bit prime, and it does not give 1895. The note's table is its own ceiling.

### Why it matters

Recomputing the ceiling gives the same sixteen numbers. The prime is unchanged. A reader can still take the follow-up's coauthor names, and the table, as the paper's channel count. The abstract does not say that. The PDF request returned HTTP 403, so a headroom stated only in the body was not checked.
