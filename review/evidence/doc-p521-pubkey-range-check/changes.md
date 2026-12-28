# Changes and sources — Document x(P) < p requirement for P-521 public keys

The spec lists r >= p and s >= n as failure conditions but omits x(P) >= p for the 66-byte public key. src/crypto/p521.cpp and the test framework's lift_x both enforce it. The doc should match the code.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | The verification rule now also fails on a public key x-coordinate at or above p, and defines that range check for 66-byte encodings, matching the code. | [FND-154138](https://shrincs.review/findings/FND-154138/) |