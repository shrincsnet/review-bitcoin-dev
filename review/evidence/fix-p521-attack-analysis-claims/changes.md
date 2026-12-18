# Changes and sources — Correct P-521 attack-analysis statements in the PQC design doc

Several claims in the analysis are off: the HNP crossover is m = 61, not 60. The Cheon costs are below 2^250. [n] of a lift lies in the reduction kernel. The CM core m is recoverable from C. Masking guarantees only c < p. P-521 twist security is about 230.1 bits, not about 259.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Document that [n] of a lift lies in the reduction kernel and [p] of a lift does not, and that the Smart attack fails because gcd(n, p) = 1. | [FND-089781](https://shrincs.review/findings/FND-089781/) · [FND-089806](https://shrincs.review/findings/FND-089806/) |