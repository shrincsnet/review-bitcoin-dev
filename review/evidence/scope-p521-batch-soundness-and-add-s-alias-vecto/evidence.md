# Recorded evidence — Restrict the P-521 batch soundness claim to strictly parsed inputs and add s >= n alias vectors

Question: Should the batch-verification soundness claim for P-521 Schnorr be limited to items that already pass length, lifting and strict s < n checks, and be backed by a rejection test for (r, s+k*n) aliases?

## FND-090021 — P-521 batch soundness claim omits s < n: 127+ consensus-invalid s+kn aliases give zero batch residual

- Severity: **informational** · Reviews: 3
- Full record: [FND-090021](https://shrincs.review/findings/FND-090021/)

A null-result record claims any invalid P-521 Schnorr signature has nonzero batch residual D_j != O with LiftX(r_i), bounding error by 1/(2^l-1). Because 66 bytes hold 528 bits (> 128*n), every valid (r, s) has 127+ consensus-invalid (r, s+k*n) aliases with D = O and acceptance probability 1.

### What is happening

This finding is about a false unconditional soundness claim in that batch-verification record, not about SHRINCS or the deployed single-signature verifier. The P-521 Schnorr specification and verifier encode s in 66 big-endian bytes (528 bits) and reject s >= n, while the challenge hash excludes s. Because 2^528 exceeds 128 times the 521-bit curve order n, every valid signature (r, s) has at least 127 consensus-invalid 66-byte aliases (r, s + k*n) for k from 1 to 127. Each alias passes nonce lifting, yields the same challenge, and cancels identically because n*G is the point at infinity, giving zero residual and acceptance probability 1 for any randomizer width.

### Why it matters

A future batch verifier following the record without checking s < n first would accept consensus-invalid malleated signatures with probability 1, causing a consensus split. The deployed single-signature verifier already enforces s < n.
