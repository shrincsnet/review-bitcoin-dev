# Changes and sources — Restrict the P-521 batch soundness claim to strictly parsed inputs and add s >= n alias vectors

A 66-byte s field can hold values well above n, so s+k*n aliases have a zero batch residual. The soundness argument holds only if each item is first checked for strict s < n. This PR narrows the documented claim and adds vectors showing that such aliases are rejected in both single and batch verification.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Documents that the soundness of any batched P-521 verification depends on strict length, lifting and s < n checks, and why s + k*n aliases must be rejected first. | [FND-090021](https://shrincs.review/findings/FND-090021/) |