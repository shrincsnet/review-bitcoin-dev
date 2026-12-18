# Recorded evidence — Document how 67-byte SEC1 keys are classified in P2MR CHECKSIG

Question: Should the docs and comments state that the 66-byte size check is only the P-521 verifier entry point, and that a 67-byte compressed key is classified earlier by the P2MR script layer?

## FND-089048 — 67-byte SEC1 keys classify as unknown P2MR types

- Severity: **informational** · Reviews: 3
- Full record: [FND-089048](https://shrincs.review/findings/FND-089048/)

A null result says 67-byte SEC1 keys fail closed at p521.cpp size==66. Independent P2MR CHECKSIG classifies that length first: even-y 0x02||x is unknown on both leaves, so a nonempty signature succeeds at consensus. Odd-y 0x03||x is the wrong size on the PQC leaf.

### What is happening

This finding is not about consensus verification. Independent reading of the script opcode classifies a sixty-seven-byte key before that length check runs. On the elliptic-curve leaf the length is unknown. On the post-quantum leaf a leading even-parity prefix is unknown. With a nonempty signature and without the policy discouragement flag, the opcode returns success and never calls the sixty-six-byte verifier.

### Why it matters

A later reader who takes the record as the node's script rule treats those compressed keys as immediately invalid. At the script layer they are upgradeable keys: any nonempty signature passes. The node's own leaf document already states that this prefix is unknown and succeeds.
