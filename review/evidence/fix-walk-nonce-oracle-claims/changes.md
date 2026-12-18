# Changes and sources — Fix incorrect random-walk, zero-nonce and x-only oracle claims in the P-521 notes

Repeated-block 2m-cycles occur at rate 2^-(2m-1) r^-m, so k=23 at r=2^10 fails. One-step lookahead leaves same-index 2-cycles at rate 1/(2r^2)+1/(8r^3), and the zero-count claim is wrong. A uniform 512-bit nonce is zero with probability 2^-512, about 512 times the 1/n figure. An x-only twist query gives 12 sign classes (3.47 bits), not an exact value mod 35.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | States the zero-nonce probability for a 512-bit draw (2^-512, about 512 times 1/n) and that verification uses the point equation R = s*G - e*P. | [FND-096552](https://shrincs.review/findings/FND-096552/) |