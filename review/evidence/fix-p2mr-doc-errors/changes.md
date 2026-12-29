# Changes and sources — Correct numbers, examples and citations in doc/p2mr-pqc.md

The doc prints a decaf448 divisor that does not divide l - 1, and uses a tb1 prefix instead of tb in its signet address examples. It also attributes P-521 timing claims to a preprint that only covers secp256k1, and lacks a warning against reusing a leaf's P-521 key in another protocol. These are plain documentation corrections.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Adds a warning to the limits list not to reuse a leaf's P-521 key outside leaf signatures, and explains why (the twist is not of prime order and key agreement that skips the on-curve check leaks key bits). | [FND-149003](https://shrincs.review/findings/FND-149003/) |