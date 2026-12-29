# Recorded evidence — Add vectors for unknown, wrong-length and dropped keys in P2MR leaves

Question: Should the P2MR tests pin how unknown or malformed keys behave under OP_NOT, OP_CHECKSIGADD thresholds and OP_DROP?

## FND-273153 — No unknown key type in either P2MR leaf is spent through OP_NOT

- Severity: **informational** · Reviews: 3
- Full record: [FND-273153](https://shrincs.review/findings/FND-273153/)

Neither P2MR leaf has an unknown key type under OP_NOT in feature_p2mr.py or p2mr_script_vectors.json; ECC unknown-size cases always use a non-empty signature, so the empty-signature false result and its OP_NOT inversion are unpinned.

### What is happening

These are node P2MR tests, not SHRINCS. The unknown PQC key leaves and unknown ECC size leaves all end in OP_CHECKSIG (test/functional/feature_p2mr.py, lines 235-238, 387-389, 397-398 and 454-460); the OP_NOT leaves use only known keys, wrong-size known keys or an empty key (lines 228-242 and 250-259). No pinned test spends an unknown key type through OP_NOT. All four ECC unknown-size cases use a one-byte signature; the script vectors repeat this (src/test/data/p2mr_script_vectors.json, lines 626-641 and 1018-1073).

### Why it matters

Informational coverage gap; the code matches the document. An implementation that treats an unknown ECC key as always true, or aborts an empty unknown-key signature with the expected false-result error instead of continuing, passes every existing row. An OP_NOT spend catches it: an empty signature must become true and a non-empty one false. For PQC, line 398 already catches always-true.

## FND-275581 — No threshold leaf in feature_p2mr.py tests an unknown or wrong-length key

- Severity: **informational** · Reviews: 2
- Full record: [FND-275581](https://shrincs.review/findings/FND-275581/)

All four multi-key leaves in feature_p2mr.py hold only well-formed keys. No case puts an unknown or wrong-length key in a 2-of-3 or 2-of-2 slot, so OP_CHECKSIGADD handling of such keys (count one, count zero, or fail the whole script) is untested.

### What is happening

This is a functional-test coverage issue, not a scheme defect. All four multi-key leaves hold well-formed keys. Every unknown-type, wrong-length and empty key is in a single-key leaf, and all 13 multi-key rows of the 152 vectors use well-formed keys. No case reaches OP_CHECKSIGADD with such a key; a verifier mishandling that opcode passes every pinned case.

### Why it matters

Shipped code is correct: the interpreter classifies keys before updating the counter, so unknown types preserve the success bit and malformed keys fail the script. Yet the rule is unpinned for threshold leaves: a verifier mishandling these keys there would pass feature_p2mr.py and its vectors, letting a key count differently or an unspendable leaf appear spendable.

## FND-275644 — P2MR functional tests omit a dropped malformed key, leaving parse-time key validation untested

- Severity: **informational** · Reviews: 2
- Full record: [FND-275644](https://shrincs.review/findings/FND-275644/)

feature_p2mr.py never pushes a key and then drops it without a check: its drop leaves carry no key and its malformed keys all feed a signature opcode. A node validating pushed keys during parsing would reject a dropped malformed key that the node accepts; no test catches this.

### What is happening

This concerns test coverage in one implementation, not SHRINCS itself. No leaf pushes a malformed public key and then discards it without a signature check, and no conditional opcode places a key in an unexecuted branch. No test therefore distinguishes lazy classification at the check from eager validation while parsing: a parser validating pushed keys would reject a malformed key followed by OP_DROP and OP_TRUE, while the node accepts it.

### Why it matters

The missing case leaves a consensus-relevant ordering untested. Scripts with branches or dropped data may contain byte strings whose first byte matches a key type; whether such a value invalidates a spend depends on validation occurring only at the check. A refactor moving classification into parsing would change acceptance undetected.
