# Recorded evidence — Correct leaf-count and counter descriptions in the SHRINCS test helpers

Question: Should the HashCover test and ShrincsKey comments accurately describe 25 stateful leaves at depth 24 and when the signing counter advances?

## FND-074057 — The HashCover test helper describes a tree with 25 stateful leaves as having 24

- Severity: **informational** · Reviews: 2
- Full record: [FND-074057](https://shrincs.review/findings/FND-074057/)

The HashCover test passes depth 24 to an unbalanced tree but describes it as having 24 leaves. Counter 24 still selects a distinct final leaf. Counter 25 is the first with no position.

### What is happening

This concerns the bitcoin-dev HashCover functional test. A depth of 24 gives 25 leaves. Counters 0 through 23 select index 1 at descending heights. Counter 24 selects index 0 at the same height as counter 23. Counter 25 is the first one with no leaf.

### Why it matters

A test author following the description could expect the stateless path one call early. A check of signature size alone would miss the distinction between the two final leaves. Both have height 231 and the same length. The test description is wrong. The selection rule gives the expected positions.

## FND-169195 — ShrincsKey counts calls that fall back to stateless signing

- Severity: **informational** · Reviews: 3
- Full record: [FND-169195](https://shrincs.review/findings/FND-169195/)

The Python test helper describes its counter as a count of stateful signatures. A default call advances it before the helper selects a path. At depth zero the first call advances it to one with zero stateful signatures.

### What is happening

This concerns the Python test helper only. By default, it advances the counter before choosing how to sign. A key with no usable leaves can therefore reach a count of one on its first call, even though it has made no stateful signatures.

### Why it matters

A test author could read a counter of ten as evidence that ten stateful signatures were tested. With the default key, only the first nine ordinary calls use leaves. The tenth signs statelessly.
