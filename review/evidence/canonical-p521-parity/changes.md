# Changes and sources — Read P-521 point parity from canonical SEC1 bytes at every site

Small-y P-521 keys currently get different parity in the wallet crate and the node, so the wallet's verify rejects signatures the node accepts. Reading parity from canonical bytes at all four sites, including negating the lifted point in lift_x when its canonical y is odd, restores agreement. Upgrading p521 to 0.14.1 does not fix this.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | Documented that y-parity is read from the normalized value, which is the convention the Rust p521 crate must match, without changing behavior. | [FND-140873](https://shrincs.review/findings/FND-140873/) |