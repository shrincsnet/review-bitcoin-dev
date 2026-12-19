# Changes and sources — State per-item preconditions for P-521 batch verification and fix LiftX cost

The batch soundness note claims a 2^-256 bound without requiring s < n. Consensus-invalid aliases (r, s + k*n) have residual O and pass with probability 1 unless rejected per item first. The in-circuit LiftX cost also omits the Sqr(root) validation, so it is 521S+1M, not 520S+1M. The PR corrects both statements.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Lists the per-item checks (lengths, r < p, s < n, LiftX success) required before batching, explains why the s + n alias evades batch weights, and gives the weight bound as 1/(2^w - 1). | [FND-104680](https://shrincs.review/findings/FND-104680/) |
| `src/crypto/p521.cpp` | Comments on Sqrt and LiftX now count the verification squaring, giving a full LiftX cost of 521 squarings and 1 multiplication. | [FND-105311](https://shrincs.review/findings/FND-105311/) |