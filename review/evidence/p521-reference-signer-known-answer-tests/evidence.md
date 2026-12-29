# Recorded evidence — Add known-answer, invalid-vector and decoder tests for the Python P-521 Schnorr reference

Question: Should the P-521 Python reference be tested against stored signatures, the invalid vectors, and its key and nonce widths so weakened variants fail?

## FND-183910 — P-521 tests accept a reference signer with a 512-bit nonce

- Severity: **informational** · Reviews: 3
- Full record: [FND-183910](https://shrincs.review/findings/FND-183910/)

At the pinned node, no test compares sign_schnorr output with a fixed signature. Reducing the reference signer from two tagged hashes (1024 bits) to one (512 bits) yields different valid signatures while every stored and generated verification test still passes.

### What is happening

This finding is not about SHRINCS itself: it is a test-coverage gap. No check compares sign_schnorr's output with a fixed signature or inspects the nonce width. Replacing the two 512-bit tagged hashes with one would produce different but valid signatures; all pinned tests would still pass. The 1024-bit width is asserted only by a comment and by the generator that produced the stored vectors.

### Why it matters

The signer is the reference other implementations read, and its nonce width is a bias boundary. A refactor reducing it to 512 bits would halve the entropy margin and introduce a measurable modular bias without a failing test. The current vectors would not catch it because verification cannot see how the nonce was chosen.

## FND-186637 — Python reference verifier never sees the invalid P-521 test vectors

- Severity: **informational** · Reviews: 3
- Full record: [FND-186637](https://shrincs.review/findings/FND-186637/)

No test calls the Python verify_schnorr with any of the 30 invalid rows of p521_schnorr_vectors.json. Its length, lift_x, r<p, s<n and infinity guards are never taken, so deleting them passes every test; only the C++ verifier consumes the vectors.

### What is happening

This finding is about the node's P-521 tests, not SHRINCS. No test passes any of the 30 invalid vector rows to the Python verifier. The only calls pass well-formed keys and signatures; the four one-bit flips keep r below p, s below the order and the key on the curve. Thus the length, lift_x, range and infinity rejection branches are never taken, and deleting them leaves every test unchanged.

### Why it matters

Informational test coverage only. The Python verifier implements each guard correctly. As an independent reference it should agree with the C++ verifier, and an untested rejection path can drift without any test reporting it.

## FND-186974 — No pinned test signs two messages under one key, leaving nonce binding untested

- Severity: **informational** · Reviews: 3
- Full record: [FND-186974](https://shrincs.review/findings/FND-186974/)

p521.py test_sign_verify signs one message per key and feature_p2mr only checks spend results, so no pinned test compares two signatures of one key on different messages. A signer that omits msg from the nonce hash passes every test; an r-difference assertion or stored answer would catch it.

### What is happening

This finding is about the node's P-521 tests, not SHRINCS. No test signs two different messages with one key and compares the results, and no stored signature pins the signer's output. A reference signer that left the message out of its nonce hash would still pass every test: each signature remains valid and the tamper and flag checks still fail.

### Why it matters

Informational test coverage only. The pinned code includes the message correctly. The signer is test-only, but its nonce derivation is part of the reference behaviour others may copy, and an accidental change to it would not be reported by any test.

## FND-266006 — No pinned test holds lift_x's two rejection branches in the P-521 Schnorr reference

- Severity: **informational** · Reviews: 3
- Full record: [FND-266006](https://shrincs.review/findings/FND-266006/)

Deleting lift_x's square-root re-check, its range check, or both leaves both unit cases passing and all 64 vector rows agreeing, although five rows are named for those very keys: they pass either way, because a point the weakened decoder returns still fails the later comparison.

### What is happening

Neither refusal is held by a test. Deleting the re-check, the range check, or both leaves
both unit cases passing and all sixty-four rows agreeing. The five rows named for these
keys pass either way: a point the weakened decoder returns still fails the later comparison
against the first half of the signature, so the rejection arrives for a different reason.
The unit cases never reach the branches; one checks only the generator and the group order,
the other flips bits inside signatures, never inside a public key.

### Why it matters

Not to the pinned tree, where both checks are present and refuse every probe, and not to
consensus: the file says of itself that it is for tests only. It matters as coverage.

## FND-266066 — No committed test checks the reference P-521 signer's exact outputs, so halving its nonce derivation passes

- Severity: **informational** · Reviews: 3
- Full record: [FND-266066](https://shrincs.review/findings/FND-266066/)

doc/p2mr-pqc.md lines 180-182 state that the reference P-521 signer derives the nonce from 1024 bits of hash output, but no committed test compares the stored exact outputs with that signer: dropping the second hash output changes all 34 valid rows and all 8 hybrid fields, and every test passes.

### What is happening

This is not about SHRINCS itself. Nothing in the tree compares either file with the signer. Dropping the second hash output, so the nonce comes from 512 bits instead of 1024, changes every exact signature in both files, and every committed test still passes: the framework unit tests of the signer, the P2MR functional test against a built node, and both C++ suites, which only verify the stored signatures and accept any valid nonce.

### Why it matters

Yes, for a reader who relies on the stated property. A nonce narrowed to 512 bits still gives valid, self-consistent signatures, so it reaches no test; only the stored bytes record the width.

## FND-287698 — No pinned test fixes the width of the secret generate_key derives; 8 bits passes them all

- Severity: **informational** · Reviews: 3
- Full record: [FND-287698](https://shrincs.review/findings/FND-287698/)

p521.py L88 derives the secret as 1024 hash bits reduced mod ORDER-1, plus one. Narrowing that modulus to 2^512, 2^256, 2^64 or 2^8 leaves both TestFrameworkP521 cases passing and all 64 pinned vectors agreeing while the secret falls to as few as six bits.

### What is happening

Nothing pins that width. Replacing the modulus with 2^512, 2^256, 2^64 or 2^8
leaves both of the module's cases passing, two run and none failed, and all 64
pinned vectors agreeing, while the derived secret falls from 520 bits to as few
as six. The vector file holds only public keys, messages, signatures and
verdicts, so no row calls the generator. Both oracles do work: a
self-consistent narrowing of the challenge is caught by the vectors, and a
change to the scalar ladder by the cases.

### Why it matters

The generator feeds the functional test for the new output type and a script
that generates committed vectors. The node's own verifier accepts a signature
made with a seven-bit secret just as one at full width, so a narrowing would be
invisible end to end. Nothing is exposed today: these are test keys from fixed
seeds.
