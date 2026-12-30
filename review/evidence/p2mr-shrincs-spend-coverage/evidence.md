# Recorded evidence — Add SHRINCS tests for signature form, high leaf index, and keygen bounds

Question: Should the P2MR test suite assert stateful signature form, spend a SHRINCS key at leaf_index >= 256, and test shrincs_keygen structure and depth boundaries?

## FND-333380 — feature_p2mr.py never checks the signature form of its stateful cases

- Severity: **informational** · Reviews: 2
- Full record: [FND-333380](https://shrincs.review/findings/FND-333380/)

The four stateful-named cases never check indicator byte or size; mempool/block acceptance holds for both forms. Earlier work counted 19 of 32 stateful leaves but not whether any case asserts the form.

### What is happening

This concerns the node's test code, not the signing scheme. None of the stateful-named cases inspects the indicator byte or length of the signature its stack function produces. For valid cases the test only checks that the mempool accepts the spend and that a block includes it (lines 527-533), and the node's verifier accepts both the stateful and the 5,777-byte stateless forms under the same key and message.

### Why it matters

A signature silently moving from the stateful to the stateless path passes every such case. An off-by-one balanced leaf count, halving the 32 leaves of depth 5, makes the last three intended-stateful signatures in the test stateless and still passes all cases; reordering or adding cases can likewise reduce stateful coverage without a failure naming the change.

## FND-333550 — No P2MR spend tests a SHRINCS leaf index with a nonzero high byte

- Severity: **informational** · Reviews: 3
- Full record: [FND-333550](https://shrincs.review/findings/FND-333550/)

make_keys keys always have leaf_index 0-31, so every multi-byte leaf-index field has zero high bytes. A verifier reading only the lowest byte passes all existing tests but rejects a valid balanced depth-9-or-deeper spend at leaf_index >= 256.

### What is happening

This concerns the node functional test, not SHRINCS itself. Counters below 60 on the unbalanced keys select leaf_index 1, and the balanced depth-5 key selects 0-31 (test_framework/crypto/shrincs.py, lines 1712-1723). Every index is below 256, so bytes above the lowest are 0x00 even at widths 2-5 (lines 1812-1816). A verifier that reads only the lowest byte while using the correct width for the length check passes every existing spend but rejects a valid balanced depth-9-or-deeper signature with leaf_index >= 256.

### Why it matters

Informational. The node verifier reads every byte (src/crypto/shrincs.cpp, lines 356-364), so this is a coverage gap. A low-byte-only verifier changes an accept decision for valid balanced depth-9-or-deeper spends; no existing functional or vector test has a nonzero high index byte.

## FND-334185 — No node test exercises shrincs_keygen structure rejection or depth boundary

- Severity: **informational** · Reviews: 3
- Full record: [FND-334185](https://shrincs.review/findings/FND-334185/)

At the pinned node commit, every SHRINCS test key has shape 0 or 1 and depth 5, 8, 16 or 60; no test calls shrincs_keygen with an unknown shape, a balanced depth above 64, or balanced depth 64. Wrong bounds pass every test. Informational test-coverage gap.

### What is happening

This finding is about the node's Python test helper and its tests, not the C++ verifier. Every test key uses shape byte 0 or 1 and depth 5, 8, 16 or 60 (feature_p2mr.py lines 201-209; contrib/p2mr/demo.py lines 88-90; contrib/p2mr/gen_hybrid_secp256k1_vectors.py line 63). No test calls shrincs_keygen with shape 2 to 255, balanced depth 65 to 255, or balanced depth 64, and no test names InvalidFxmssStructure. A bound that accepts shape 2 or balanced depths 66 to 255, or refuses 64, passes every test.

### Why it matters

A structure check wrong in any of these three ways passes the node test suite, so the documented rejection and the inclusive depth-64 limit are left untested. Only the test helper is affected: the node's C++ code verifies signatures and has no key generation, so consensus verification does not change.
