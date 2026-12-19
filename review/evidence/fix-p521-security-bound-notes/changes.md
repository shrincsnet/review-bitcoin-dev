# Changes and sources — Correct P-521 security-bound figures and estimator comment

Several numeric claims disagree with the pinned P-521 parameters or the cited proofs. These are the Forking Lemma bit-security, the Bellare-Neven error substitution, the same-nonce key-reuse and Decaf448 figures, the Hasse trace gap, the minimum endomorphism degree, and the BKZ success-test description. This PR fixes each figure and keeps the surrounding conclusions where they still hold.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | States the exact, negligible increase in the challenge-size error term (2^-512 - 1/n) and that nonce reuse reveals the private key at once. | [FND-105375](https://shrincs.review/findings/FND-105375/) · [FND-105110](https://shrincs.review/findings/FND-105110/) |