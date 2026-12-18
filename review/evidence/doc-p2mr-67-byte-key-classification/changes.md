# Changes and sources — Document how 67-byte SEC1 keys are classified in P2MR CHECKSIG

A 67-byte even-y key (0x02||x) is treated as an unknown public key type on both leaves, so a nonempty signature succeeds at consensus. An odd-y key (0x03||x) is the wrong size on the PQC leaf. The docs currently suggest these keys fail closed at the p521.cpp size check, which is misleading.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Explain that 67-byte SEC1 keys are classified as unknown or wrong-size by the script layer on each leaf version, before any P-521 verification. | [FND-089048](https://shrincs.review/findings/FND-089048/) |
| `src/crypto/p521.cpp` | Clarify in comments that the 66-byte size checks are the verifier's entry point, not a consensus rule for 67-byte keys. | [FND-089048](https://shrincs.review/findings/FND-089048/) |