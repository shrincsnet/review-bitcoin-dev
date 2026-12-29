# Recorded evidence — Tighten P2MR signature cache, hybrid vector and unknown-key signature tests

Question: Do the P2MR tests detect a cache or store=false shortcut, a hybrid verifier that wrongly accepts, and 1-byte signatures on unknown PQC keys?

## FND-163401 — No node test checks SHRINCS or P-521 signature rejection on the store=false block-connection path

- Severity: **informational** · Reviews: 3
- Full record: [FND-163401](https://shrincs.review/findings/FND-163401/)

At shrincsnet/bitcoin-dev d8b78453, no unit, fuzz, or functional test runs an invalid P2MR spend with store=false or checks empty, store=true, and store=false outcome/error parity. Returning true whenever !store in VerifyShrincsSignature and VerifyP521SchnorrSignature passes every test.

### What is happening

This is about the node's test suite, not the SHRINCS specification. No unit, fuzz, or functional test validates the same P2MR spend across an empty cache, a cache filled by `store = true`, and a `store = false` check while comparing both results and `ScriptError` codes. More concretely, no test runs an invalid SHRINCS or P-521 signature with `store = false`: unit tests (`src/test/p2mr_tests.cpp`) hardcode `storeIn = true` and ignore `serror`; fuzzers never call either P2MR wrapper; and `test/functional/feature_p2mr.py` checks invalid spends only via `sendrawtransaction` and `generateblock` (`TestBlockValidity`, `fJustCheck = true`), which abort before `ConnectBlock` runs with `fJustCheck = false`. Returning `true` whenever `!store` in both wrappers passes every test in the repository.

### Why it matters

Yes, at informational severity. Production code is correct today, but `store = false` is the path validating blocks from peers and `submitblock`. Without a negative `store = false` test, a regression bypassing verification on that branch goes undetected.

## FND-139163 — Cached hybrid vector loop passes even if VerifySchnorrSignature always returns true

- Severity: **informational** · Reviews: 3
- Full record: [FND-139163](https://shrincs.review/findings/FND-139163/)

In bitcoin-dev src/test/p2mr_tests.cpp (L147-154), hybrid_secp256k1_vectors checks only ok == !error and ignores serror. On row 7 (the sole invalid secp256k1 row), P-521 also fails under key_version 6, so false secp256k1 cache hits still yield ok == false and pass all of p2mr_tests.

### What is happening

This concerns the SHRINCSNET node's unit test and portable hybrid vectors, not the SHRINCS scheme. Rows 0 through 6 all have valid secp256k1 signatures over their consensus `sighash`. Row 7 (lines 238 to 267) is signed with `key_version` 0 instead of 6, so both its secp256k1 signature and its chained P-521 signature fail under the consensus `sighash`. If `CachingTransactionSignatureChecker::VerifySchnorrSignature` (`src/script/sigcache.cpp`, lines 102 to 110) returns a false cache hit or always returns `true`, `CheckP2MRSignature` (`src/script/interpreter.cpp`, lines 1962 to 1971) still fails at `VerifyP521SchnorrSignature` with `SCRIPT_ERR_P521_SIG` instead of `SCRIPT_ERR_P2MR_SECP256K1_SIG`. Because `ok` remains `false`, all 16 cached checks and all of `p2mr_tests` still pass.

### Why it matters

Yes, as a test-coverage gap. Production `SignatureCache` is correct today, and Taproot tests plus `test/functional/feature_p2mr.py` catch broken `VerifySchnorrSignature` separately. However, `p2mr_tests` misses a complete cached secp256k1 bypass, and any external verifier checking boolean accept/reject against `p2mr_hybrid_secp256k1_vectors.json` passes all eight rows even without verifying secp256k1 at all.

## FND-091756 — P2MR tests never exercise a 1-byte 0x00 or 0x99 signature on an unknown PQC key

- Severity: **informational** · Reviews: 3
- Full record: [FND-091756](https://shrincs.review/findings/FND-091756/)

Pinned vectors use only 1-byte 0x01 or empty signatures on unknown 0xc2 keys; 0x00 and invalid hash-type cases target known keys. No functional, unit or vector case pairs an unknown 0xc2 key with a 1-byte 0x00 or 0x99 signature, leaving that hash-type bypass unpinned.

### What is happening

For an unknown PQC key, the interpreter returns true before it parses any signature byte. The mandatory non-zero hash-type check lives only in the known-key checker. Thus a one-byte zero or `0x99` signature is consensus-valid on an unknown key, and tests are supposed to pin this BIP 342 upgrade behavior. No pinned functional, unit or vector case does so; existing negative cases cover only known keys.

### Why it matters

Only as regression coverage. The node behaves correctly and policy refuses unknown keys, so nothing unsafe is accepted through relay today. A refactor that moved hash-type parsing before key classification would change consensus behavior for unknown keys and still pass every pinned test, so other implementations could diverge unnoticed.
