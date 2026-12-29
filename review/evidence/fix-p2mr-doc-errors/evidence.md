# Recorded evidence — Correct numbers, examples and citations in doc/p2mr-pqc.md

Question: Should doc/p2mr-pqc.md fix its wrong decaf448 value, its signet address examples and its literature citation, and add a key-reuse warning?

## FND-128187 — Decaf448 record prints a d value that does not divide l - 1

- Severity: **informational** · Reviews: 3
- Full record: [FND-128187](https://shrincs.review/findings/FND-128187/)

A decaf448 cost record lists d = 2 * 3 * 19^2 * 97 * 3009341 but prints 632,268,562,674. The product is 632,268,562,782, which divides decaf448 l - 1; the printed number does not, leaving remainder 151,416,491,712 and gcd 6. Cheon cost from the true divisor stays 2^203.3991, that is 2^203.40.

### What is happening

This finding is not about SHRINCS itself; it concerns arithmetic in the decaf448 record. The listed factors multiply to 632,268,562,782, not 632,268,562,674. The product divides l - 1 exactly; the printed integer leaves remainder 151,416,491,712 and gcd 6, so it is not a divisor of l - 1 and cannot serve as the stated reusable smooth divisor. The factor list itself is correct.

### Why it matters

A reader testing the printed d against l - 1 sees a failed divisibility check and cannot tell whether the factor list or the decimal is intended. The factor product is verified as a divisor, so the decimal is a typographical slip. Recomputing the Cheon exponent from the true divisor gives 203.3991, still 2^203.40 to two decimal places, so no security margin changes; this is an informational documentation discrepancy.

## FND-135199 — The signet address examples include an extra digit in the network prefix

- Severity: **informational** · Reviews: 2
- Full record: [FND-135199](https://shrincs.review/findings/FND-135199/)

The report uses tb1 as the human-readable part where signet uses tb. That makes its P2MR example 63 characters long instead of 62. Both examples need new checksums to represent the same programs on signet.

### What is happening

The error is in the report’s examples. On signet the human-readable part is `tb`. The digit `1` separates it from the data. In both examples the last `1` is the separator, leaving an extra digit in the human-readable part.

### Why it matters

A reader trying to repeat the payment example on signet would start with a prefix that signet does not use. The examples still illustrate what happens when two strings differ in case.

## FND-153379 — Literature map [P-204] attributes unstated P-521 <1 min and ~75-CRQC claims to arXiv:2612.13694

- Severity: **informational** · Reviews: 3
- Full record: [FND-153379](https://shrincs.review/findings/FND-153379/)

CON-lit-d09 [P-204] (L225-226) attributes '521-bit P-521 in < 1 minute (~75 classically networked CRQCs)' to arXiv:2612.13694v1. The preprint never mentions P-521, quadratic scaling of its 1-WPA baseline exceeds 74.5 s, and it warns independent priming fails 1-WPA at arbitrarily large m.

### What is happening

The preprint reports no P-521 figures, and the stated numbers conflict with its model:

1. Full-text inspection of `arXiv:2612.13694v1` finds zero occurrences of `521`, `P-521`, `secp521`, or `minute`. Its tables evaluate only 256-bit `secp256k1` (`13` quantumly networked or `37` classically networked machines); none of its `75` substring matches refers to a machine count.
2. Under quadratic scaling of the paper's own 256-bit single windowed point addition baseline (`1.20e6` core Toffolis at 15 microseconds each), 521 bits takes `74.55` seconds before lookup gates and `77.50` to `87.06` seconds at window size 16 — above one minute.
3. The `~75` classically networked claim is unsubstantiated by the paper, which explicitly warns that joint lattice post-processing keeps classically networked independent priming from sustaining single-addition latency at arbitrarily large key sizes and never evaluates 521-bit feasibility.

### Why it matters

Yes. Because `< 1 minute` and `~75 classically networked` appear without an extrapolation label, later analyses already cite them as published results from the preprint.

## FND-149003 — doc/p2mr-pqc.md: BIP 340 carried over to P-521, but no warning against reusing its keys in another protocol

- Severity: **informational** · Reviews: 3
- Full record: [FND-149003](https://shrincs.review/findings/FND-149003/)

doc/p2mr-pqc.md defines the ECC leaf signing scheme as BIP 340 with changes and lists limits, but no line in it, in the node's other docs, or in the wallet's docs warns that a leaf's P-521 key must not be reused in another protocol, or notes that the twist is not of prime order.

### What is happening

This finding is not about SHRINCS itself. Nowhere does the document — in the scheme, the note on signers, or the limits — tell a reader that a leaf's P-521 secret key must not be used in another protocol, and nowhere does it note that the curve's twist is not of prime order. BIP 340, the scheme carried over, does warn readers against reusing a private key across signing schemes.

### Why it matters

A reader who also uses the key for key agreement with a peer that skips the on-curve check leaks part of it through the twist: the twist order is 5 × 7 × 69,697,531 × 635,884,237 times a 461-bit prime, and each small factor yields the key modulo that factor, about 60 of the 521 bits. The consensus rules are unaffected, and the node does no such multiplication; the loss falls on the user alone.
