# Recorded evidence — Validate hash type bytes in P2MR signing helpers and pin key-helper behaviour with regression checks

Question: Should the P2MR test signing helpers reject undefined hash type bytes before signing or consuming a stateful counter, and should key-helper changes be caught by a regeneration check?

## FND-276432 — P2MR signing helpers do not reject undefined hash type bytes

- Severity: **informational** · Reviews: 3
- Full record: [FND-276432](https://shrincs.review/findings/FND-276432/)

The five helpers at test/functional/test_framework/p2mr.py, lines 134-176, append the caller's hash type unchecked; 0x04 or 0x80 returns a signature the node rejects, and stateful SHRINCS signing consumes a leaf first. The PQC/ECC difference changes only hash type 0.

### What is happening

This concerns the node test framework's signing helpers, not SHRINCS itself. The five helpers in test/functional/test_framework/p2mr.py, lines 134-176, append the caller's hash type unchecked. Passing 0x04 or 0x80 returns a signature ending in that byte, which the node later rejects. The three PQC helpers always append; the two ECC helpers omit it only for zero. All five accept undefined values, and PQC helpers also accept zero, which the verifier refuses. A stateful SHRINCS helper consumes a leaf while signing before the invalid byte is attached.

### Why it matters

Test authors and vector generators can receive a normal-looking signature that cannot pass validation, and a stateful SHRINCS key can lose a one-time leaf to a call with an invalid hash type. Every supplied call site uses a defined value; consensus validation is unchanged.

## FND-318011 — Changes to the P2MR test key helpers, one dropping the guard on the derived key range, pass every pinned test

- Severity: **informational** · Reviews: 2
- Full record: [FND-318011](https://shrincs.review/findings/FND-318011/)

Seven of thirteen single-line changes to the P2MR test key helpers leave the pinned functional test's 152 cases passing and the committed vectors they were generated from untouched, among the seven the removal of the reduction that keeps the derived secp256k1 key in [1, n-1].

### What is happening

Nothing holds them to any of that. The unit test reads the committed vector file instead of
regenerating it; the functional test asserts what the node answers, not what the helpers
produced. Thirteen copies of the pinned tree, one changed helper line each, ran against a node
built from the pinned source: seven leave the functional test passing, among them the removal
of the reduction that keeps the derived secret key in [1, n-1], a signer with auxiliary
randomness of its own, and a tree one level shallower than asked for.

### Why it matters

It matters to whoever changes these helpers next. A reader who sees 152 cases pass will take
the suite to cover what they produce; it does not, and vectors written from changed behaviour
would stay in the tree, unreproducible. The pinned helpers are right, so no spend is affected
today.
