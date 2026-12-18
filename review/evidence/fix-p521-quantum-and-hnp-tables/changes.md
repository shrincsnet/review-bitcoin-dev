# Changes and sources — Fix P-521 qubit-count and lattice (HNP) tables in the PQC doc

The HNP table uses an unscaled d = m + 1 formula, so it wrongly claims LLL succeeds at m = 62..65. On the d = m + 2 lattice LLL fails across that range and beta crosses 45 at m = 63. The qubit tables also leave a one-qubit gap (1894 vs 1895) that needs to be explained or corrected.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Document why the 1024-bit nonce derivation leaves no usable bias, and record that any lattice estimate must use the d = m + 2 Kannan embedding rather than d = m + 1; the file itself holds no beta tables or qubit totals to correct. | [FND-087563](https://shrincs.review/findings/FND-087563/) · [FND-092859](https://shrincs.review/findings/FND-092859/) |