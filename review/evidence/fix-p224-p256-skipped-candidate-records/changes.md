# Changes and sources — Correct skipped P-224 and P-256 candidate records

The notes claim the skipped P-256 candidate (876) has an ambiguous field and no order, and that the skipped P-224 candidates have unknown traces. Earlier records already give these values, and the CM discriminant factorizations miss primes 5881, 1039 and 17183. The fix updates the claims to the verified data.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Adds the known P-256 candidate 876 twist factorization, M_crt and leakage, replacing the claim that its order was missing. | [FND-090269](https://shrincs.review/findings/FND-090269/) |
| `doc/p2mr-pqc.md` | Records the positive traces of the skipped P-224 candidates next to P-521 instead of unknown or negative traces. | [FND-101210](https://shrincs.review/findings/FND-101210/) |
| `doc/p2mr-pqc.md` | Adds the missed primes 5881, 1039 and 17183 and corrects the cofactor sizes for k = 777, 1485 and 5736. | [FND-101369](https://shrincs.review/findings/FND-101369/) |