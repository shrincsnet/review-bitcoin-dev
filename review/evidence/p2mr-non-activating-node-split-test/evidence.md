# Recorded evidence — Test that a non-activating node mines a garbage witness-v2 spend that activated nodes reject

Question: Should feature_p2mr.py exercise the post-activation chain split where the non-activating node 2 mines a garbage-witness witness-v2 spend?

## FND-335810 — Non-activating node 2 never mines a garbage witness-v2 spend in feature_p2mr.py

- Severity: **informational** · Reviews: 3
- Full record: [FND-335810](https://shrincs.review/findings/FND-335810/)

Node 2 never activates P2MR, so a witness-v2 output is anyone-can-spend for it, yet every block in feature_p2mr.py is created on node 0; the post-activation split where node 2 mines a garbage-witness spend and nodes 0 and 1 refuse the block is never exercised.

### What is happening

Every block in the test is created on node 0. The non-activating node
never builds a block containing a garbage-witness spend of a witness-v2
output after activation, so the split where it keeps such a block and the
activated nodes refuse it is never exercised.

### Why it matters

It is a coverage gap in the soft-fork test, not a consensus defect: the
divergence between upgraded and non-upgraded nodes is the behaviour a
soft fork must demonstrate, and this scenario is missing.
