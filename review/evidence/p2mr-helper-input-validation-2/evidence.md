# Recorded evidence — Replace assert-based length checks in P2MR test helpers with explicit errors

Question: Should pqc_hybrid_secp256k1_pubkey and sign_secp256k1 validate input lengths with explicit exceptions rather than assert or no check?

## FND-333719 — pqc_hybrid_secp256k1_pubkey length check is an assert removed by python -O

- Severity: **low** · Reviews: 2
- Full record: [FND-333719](https://shrincs.review/findings/FND-333719/)

At the pinned commit, pqc_hybrid_secp256k1_pubkey checks its 66-byte P-521 and 32-byte secp256k1 inputs only with an assert. Under python -O, -OO or PYTHONOPTIMIZE it silently returns 146- or 148-byte malformed keys for wrong-length inputs; ordinary Python raises AssertionError.

### What is happening

This concerns the node's P2MR test helper, not SHRINCS. The length check is a Python assert, which the interpreter removes under -O, -OO or PYTHONOPTIMIZE. On a 65- or 67-byte P-521 key, or a 31- or 33-byte secp256k1 key, the helper then returns a 146- or 148-byte key without error instead of rejecting it.

### Why it matters

Anyone running the functional test framework with optimisation enabled loses the component size guard. A caller supplying a wrong-length component receives a wrong-length script key silently, which the node classifies as malformed and rejects with the public-key size error (src/script/interpreter.cpp, lines 395-412 and 441-442). No current caller passes a wrong length, and no node or consensus path imports this helper, so the effect is confined to test tooling.

## FND-332358 — sign_secp256k1 accepts non-32-byte msg and signs wrong bytes without error

- Severity: **informational** · Reviews: 2
- Full record: [FND-332358](https://shrincs.review/findings/FND-332358/)

At p2mr.py L105-107, sign_secp256k1 checks nothing; delegated key.py sign_schnorr asserts 32-byte seckey and aux but signs any msg bytes. A 31- or 33-byte sighash returns a 64-byte BIP 340 signature that cannot verify a P2MR spend, contrary to doc/p2mr-pqc.md L118-122 and L284.

### What is happening

This is about the node's P2MR test helper, not SHRINCS itself. In test/functional/test_framework/p2mr.py, lines 105-107, sign_secp256k1 forwards msg with no length check. The called signer asserts 32-byte secret keys and aux values but accepts any msg length: a 31- or 33-byte msg returns a normal 64-byte signature over those bytes instead of raising. Only calls passing a sighash from p2mr_sighash (lines 70-74) supply 32 bytes.

### Why it matters

A caller using a wrong-length sighash gets a well-formed signature over the wrong bytes, not an error. The node always verifies the secp256k1 part over a 32-byte sighash, so the signature cannot verify a P2MR spend and the fault appears only later as a rejected spend or an unverifiable vector. All tree callers supply 32 bytes, and no consensus or key-secrecy property is affected.
