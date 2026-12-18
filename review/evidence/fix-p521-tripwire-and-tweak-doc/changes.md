# Changes and sources — Correct P-521 fixed-point and MuSig2 tweak statements in the P2MR PQC doc

The doc currently implies G is the only fixed P-521 constant, but the P2MR Tripwire hard-codes a second on-curve x-only key K derived from SHA512 with no known secret scalar. The MuSig2 tweak text also answers the is_xonly question with Decaf448 facts and mentions a P2MR key-path tweak that does not exist. Both statements should be corrected.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Say that the Tripwire fixes a second hash-derived P-521 key K besides the base point G used by Schnorr, with no known secret scalar. | [FND-096431](https://shrincs.review/findings/FND-096431/) |
| `doc/p2mr-pqc.md` | State that P2MR has no tweak and describe the P-521 is_xonly behaviour (negate an odd-Y aggregate key and update the accumulator sign only when true) instead of Decaf448 reasoning. | [FND-096629](https://shrincs.review/findings/FND-096629/) |