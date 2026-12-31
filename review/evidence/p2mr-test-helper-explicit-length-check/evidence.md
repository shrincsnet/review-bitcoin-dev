# Recorded evidence — Raise explicit errors for wrong component lengths in ecc_hybrid_secp256k1_pubkey

Question: Should ecc_hybrid_secp256k1_pubkey validate component lengths with an explicit exception instead of assert so it survives python -O?

## FND-369383 — ecc_hybrid_secp256k1_pubkey assert removal under python -O yields a 32-byte unknown ECC key

- Severity: **low** · Reviews: 2
- Full record: [FND-369383](https://shrincs.review/findings/FND-369383/)

At the pinned commit, ecc_hybrid_secp256k1_pubkey checks its 66-byte P-521 and 32-byte secp256k1 inputs only with an assert. Under python -O an empty P-521 part returns the 32-byte secp256k1 key, an UNKNOWN ECC-leaf key accepted with any nonempty signature at consensus but non-standard.

### What is happening

This concerns the node's P2MR test helper, not SHRINCS. Python removes assert statements under -O, -OO or PYTHONOPTIMIZE. Calling the helper with an empty P-521 part and a valid 32-byte x-only secp256k1 key returns the 32-byte key unchanged instead of raising AssertionError. src/script/interpreter.cpp, lines 395-412, classifies a 32-byte ECC key as UNKNOWN.

### Why it matters

In lines 414-452, an UNKNOWN key succeeds for any nonempty signature at consensus and is rejected only by the standardness flag. The ecc_unknown_key case (test/functional/feature_p2mr.py, lines 257 and 454-460) tests a directly built 32-byte key, but no test calls this helper with an empty P-521 part or runs under optimization. No caller passes a wrong length, so the effect is confined to test tooling.
