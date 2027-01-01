# Recorded evidence — Add missing negative-context and empty-witness cases to Wayscript test vector requirements

Question: Should the Wayscript Test Vectors list require a negative SHRINCS context case and an empty-witness P2MR annex-hash case?

## FND-359323 — Wayscript Test Vectors list omits negative SHRINCS ctx != bitcoin0 checks

- Severity: **informational** · Reviews: 3
- Full record: [FND-359323](https://shrincs.review/findings/FND-359323/)

bip-wayscript.md (L301-313) lists 8 required test vector categories without a negative ctx != 'bitcoin0' SHRINCS vector, and p2mr_script_vectors.json contains 0 ctx fields (shrincs_vectors.json uses '', 'bitcoin-tx', 'x', and 255B, never 'bitcoin0').

### What is happening

Neither that required checklist nor the pinned JSON vector suites include negative cases testing SHRINCS signatures generated under a wrong context string such as empty bytes, bitcoin1, or uppercase BITCOIN0.

### Why it matters

A verifier that accidentally passes an empty context string or forgets case-sensitive context binding can pass all eight listed checklist categories while silently violating the specification and breaking interoperability.

## FND-374625 — Wayscript test vectors omit an empty-witness P2MR input contributing 0x00 to sha_annexes

- Severity: **informational** · Reviews: 3
- Full record: [FND-374625](https://shrincs.review/findings/FND-374625/)

bip-wayscript.md lines 253-256 require an input with no annex, including an empty witness stack, to contribute 0x00 to sha_annexes, but the required cases at lines 304-313 include no such P2MR input, so an unguarded stack.back() can pass every listed case.

### What is happening

This concerns the test vectors required by bip-wayscript.md, not the signature-message rule. An empty witness stack has no annex under lines 239-241, so lines 253-256 require it to contribute 0x00 to sha_annexes, as when signing a transaction whose other input is not yet populated. None of the required cases at lines 304-313 includes a P2MR input with an empty witness stack; the P2MR spends there have at least two witness elements. An implementation that reads the last witness element before checking for emptiness passes every listed case while crashing or rejecting an empty witness.

### Why it matters

Test vectors built from lines 304-313 leave the element-count check untested. Wallets that sign before all input witnesses are populated depend on an empty P2MR witness contributing 0x00; a missing check in sha_annexes would fail or produce the wrong message there.
