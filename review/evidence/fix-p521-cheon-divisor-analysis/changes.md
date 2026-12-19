# Changes and sources — Correct divisor and factorization claims in the P-521 Cheon and twist analysis

Several notes claim there are no useful divisors for Cheon-style speedups, or that a composite quotient is prime. Exact factorizations show 72 divisors of n+1 in [2^121, 2^260], a 25-bit factor of C_513, a 31-bit factor of C_502, and common divisors {2,3,4,6,12} of C_516-1 and n_twist+1. The twist multi-target rho cost should use the 461-bit prime factor. The no-trapdoor conclusion still holds, because Schnorr gives no power oracle.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Records the complete factorizations of n+1, its 513-bit cofactor, the 502-bit cofactor of n-1 and the twist order, with the corrected cost figures, and ties the no-trapdoor claim to the lack of a power oracle in Schnorr signatures. | [FND-096146](https://shrincs.review/findings/FND-096146/) · [FND-105350](https://shrincs.review/findings/FND-105350/) · [FND-105362](https://shrincs.review/findings/FND-105362/) · [FND-105417](https://shrincs.review/findings/FND-105417/) · [FND-105424](https://shrincs.review/findings/FND-105424/) |