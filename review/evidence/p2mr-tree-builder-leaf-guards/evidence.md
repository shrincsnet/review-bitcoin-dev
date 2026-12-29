# Recorded evidence — Reject malformed leaf lists and tuples in the P2MR test tree builders

Question: Should p2mr_construct reject empty, single-leaf, and over-long leaf tuples instead of silently building them?

## FND-237629 — Shipped P2MR tree builders enforce neither the two-leaf nor the PQC-leaf guidance

- Severity: **informational** · Reviews: 3
- Full record: [FND-237629](https://shrincs.review/findings/FND-237629/)

p2mr_construct passes any leaf list to taproot_tree_helper, which accepts 0, 1 or N leaves of any even version. A single leaf yields an anyone-can-spend output valid in blocks; an ECC-only tree has no stateful path. Only a comment warns.

### What is happening

A user of the shipped helpers can silently build two foot-guns: a
one-leaf tree whose output is anyone-can-spend at consensus
(interpreter.cpp L2270-2276: `set_success` without executing the leaf;
only mempool policy objects), and an ECC-only tree with no stateful
path that freezes forever post-Tripwire. Both shapes are shipped
patterns, not edge cases — the functional test builds a single leaf
(L266) and the Tripwire helper builds an ECC-only tree (p2mr.py
L179-182).

### Why it matters

Single leaf: funds need no signature to move in a block. ECC-only:
the output dies with the Tripwire. The guidance exists only as prose
plus one comment in a contrib script — hence low, since the helpers
are tooling and the doc does warn.

## FND-270822 — p2mr_construct silently uses 0xc0 for leaf tuples longer than three elements

- Severity: **informational** · Reviews: 3
- Full record: [FND-270822](https://shrincs.review/findings/FND-270822/)

A leaf tuple of four or more elements passed to p2mr_construct is accepted: taproot_tree_helper ignores the third element, leaves version at 0xc0, and commits an undefined leaf version that P2MR consensus validates without running the script. All in-tree callers pass three-element tuples.

### What is happening

The helper accepts a leaf tuple longer than three elements. For a four-element tuple such as (name, script, 0xc2, extra), it ignores the third element, leaves version at 0xc0, and commits the leaf under 0xc0. A caller intending 0xc2 or 0xc4 silently gets an undefined version instead of an error, and consensus accepts a spend through that leaf without executing its script (src/script/interpreter.cpp, lines 2278-2296). Every caller in the source tree passes three-element tuples.

### Why it matters

Tests and tools using p2mr_construct can produce an output spendable without script execution while believing the requested leaf version applied. The defect is in the test framework helper, not consensus rules.
