# Recorded evidence — Correct P-521 group-order factorization and Cheon-bound notes

Question: Should the P-521 comments and PQC doc use the full certified factorizations of n-1 and n+1 when stating the primality proof and Cheon-attack bounds?

## FND-092088 — P-521 n has a Pocklington proof from the full n-1 factorization; ECPP not needed

- Severity: **informational** · Reviews: 3
- Full record: [FND-092088](https://shrincs.review/findings/FND-092088/)

Confirms MIS-001833 on GRV-061073: n-1 = 2^3*7*11*1283*1458105463*1647781915921980690468599*P391 with P391 391 bits > sqrt(n); P391 has a deterministic PARI certificate, and a=2 meets Pocklington for n. GRV-061073 L4-5, L25, L61, L67 say only 51 bits of n-1 are factored and ECPP is needed, stale

### What is happening

The 51-bit figure uses a partial factorization of `n - 1` whose 471-bit cofactor was treated as unfactored. That cofactor splits into an 81-bit prime and a 391-bit prime, and the 391-bit prime has been proved prime deterministically. Since it is larger than the square root of `n`, it alone is a large enough factored part for Pocklington's criterion, and the witness 2 satisfies both conditions. So `n` has a short deterministic proof that a reader can check with a few modular exponentiations, and ECPP is not required.

### Why it matters

The number `n` is prime either way, and the analysis's points about Miller-Rabin error bounds and missing witnesses from probabilistic tests still stand. What changes is the conclusion that ECPP is needed for a checkable proof of `n`. Anyone judging how the curve constants can be verified without trusting a prover would be misled about which proof routes exist.

## FND-091520 — Factor 22,193,543 of P-521 n+1 cuts Cheon n+1 bound to 2^243.89

- Severity: **informational** · Reviews: 2
- Full record: [FND-091520](https://shrincs.review/findings/FND-091520/)

GRV-060470 treats d=450 as bounding the Cheon n+1 speedup at 4.41 bits (256.09-bit floor). In fact the 25-bit prime 22,193,543 divides (n+1)/450, giving d=9,987,094,350 (33.22 bits) and lowering the Cheon n+1 cost by 12.20 bits to 243.89 bits (16.61-bit saving).

### What is happening

This finding is about an archived P-521 factorization analysis rather than the SHRINCS scheme itself. Using the exact group order n in src/crypto/p521.cpp, lines 94-112, d = 450 does not bound the known divisor of n + 1: the 25-bit prime 22,193,543 divides (n + 1)/450 cleanly, yielding d = 9,987,094,350 (33.22 bits) and leaving a 488-bit composite cofactor. Under Cheon's n + 1 algorithm, work sqrt((n + 1)/d) + d drops to 2^243.89 (a 16.61-bit saving from generic sqrt(n) at 2^260.5), 12.20 bits below the claimed 256.09-bit floor.

### Why it matters

The practical applicability caveat stands: doc/p2mr-pqc.md, lines 167-178, expose standard Schnorr verification only, with neither a static-DH oracle nor auxiliary powers of the secret key, and 2^243.89 remains intractable. Still, presenting 256.09 bits and 4.41 bits as the oracle-model floor and maximum saving misstates the known n + 1 Cheon bound by 12.20 bits.

## FND-092090 — Full n+1 factorization gives exact Cheon minimum 2^134.752

- Severity: **informational** · Reviews: 3
- Full record: [FND-092090](https://shrincs.review/findings/FND-092090/)

GRV-060695 leaves the full divisor minimum unresolved above 2^243.891, but the complete factorization was already public and certified. Exhausting all 288 divisors gives exact minimum 2^134.75241285880023. Standard Schnorr still exposes no auxiliary input.

### What is happening

This is about a numerical premise in a P-521 research record, not SHRINCS itself. The complete factorization was already published and certified. Enumerating all 288 divisors gives an exact minimum of about 2^134.752, far below the note's 2^243.891 upper bound. The unresolved-minimum discussion and its follow-up are therefore stale.

### Why it matters

The note understates the auxiliary-input bound by about 109 bits and proposes work already completed. This does not change ordinary P-521 security because the required oracle is absent, but it materially changes the mathematical answer and the next action for researchers.

## FND-092206 — Cheon storage metric inverted (max vs min) and 121-bit n-1 divisor already exists

- Severity: **informational** · Reviews: 3
- Full record: [FND-092206](https://shrincs.review/findings/FND-092206/)

GRV-061094 replaces TASK-075265's min(sqrt(n/d),sqrt(d)) storage metric with max, inverting storage from +69.5 bits (2^60.5->2^130.0) to -69.5 bits (2^200->2^130.5) and denying the trade-off. It also calls d~2^121 existence unknown despite merged 121.21-bit d0|(n-1).

### What is happening

Both claims are wrong. First, the assigned question explicitly defines storage
as the table size `min(sqrt(n/d), sqrt(d))`, not `max`. At `d = 2^121`,
`min(2^200, 2^60.5) = 2^60.5`; at `d = 2^260`, `min(2^130.5, 2^130.0) =
2^130.0`. Storage therefore increases by 69.5 bits as time drops by 68.7 bits,
a direct trade-off opposite to the record's claim. Second, an exact 121.21-bit
divisor `d_0 = 1283 * 1458105463 * 1647781915921980690468599` of `n - 1` was
already recorded in earlier merged factorizations.

### Why it matters

No defect in pinned P-521 Schnorr code is affected, because Schnorr signatures
never expose Cheon auxiliary powers. However, the record reverses the direction
of the requested storage comparison and misstates the known divisor structure
of `n - 1`.
