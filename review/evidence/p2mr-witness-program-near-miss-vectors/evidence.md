# Recorded evidence — Add near-miss witness-program vectors for P2MR root check

Question: Should the P2MR test vectors include cases where a single bit of the witness program is flipped, so that a truncated root comparison is caught?

## FND-362809 — P2MR vectors never change one witness-program bit; a 31-byte root check fits them all

- Severity: **informational** · Reviews: 3
- Full record: [FND-362809](https://shrincs.review/findings/FND-362809/)

At d8b78453, every P2MR vector outcome is unchanged when the root check compares only the first 31 bytes: all 148 rows reaching it make the same decision and 4 stop earlier. An OP_TRUE spend with its last program byte flipped distinguishes full equality, but no test includes it.

### What is happening

This finding concerns the SHRINCSNET node tests, not SHRINCS. No checked-in P2MR case changes just one witness-program bit while retaining an otherwise valid spend; mismatch cases change the control block, Merkle branch or script. Comparing only the first 31 bytes gives the same accept/reject result on all 148 vector rows reaching the root check; four others stop earlier. All eight hybrid vectors use matching roots.

### Why it matters

The current comparison is correct; this is missing regression coverage. An otherwise valid OP_TRUE spend with its last program byte flipped fails full equality but passes a first-31-byte comparison, and nothing later rejects OP_TRUE. A shortened comparison could therefore fit all 152 script-vector and eight hybrid-vector expectations without enforcing every bit.
