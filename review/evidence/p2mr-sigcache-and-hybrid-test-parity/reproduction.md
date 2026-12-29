# Reproduction — Tighten P2MR signature cache, hybrid vector and unknown-key signature tests

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/p2mr_tests.cpp`

## Cited source locations

- `src/script/sigcache.cpp:112-130` (`CachingTransactionSignatureChecker::VerifyShrincsSignature, CachingTransactionSignatureChecker::Veri`) — FND-163401
- `src/script/sigcache.h:71-84` (`CachingTransactionSignatureChecker`) — FND-163401
- `src/validation.cpp:2606-2625` (`Chainstate::ConnectBlock fCacheResults = fJustCheck`) — FND-163401
- `src/test/p2mr_tests.cpp:129-154` (`hybrid_secp256k1_vectors`) — FND-163401
- `test/functional/feature_p2mr.py:196-199` (`P2MRTest.check_invalid`) — FND-163401
- `src/script/interpreter.cpp:1962-1977` (`GenericTransactionSignatureChecker::CheckP2MRSignature`) — FND-163401
- `src/test/p2mr_tests.cpp:129-154` (`hybrid_secp256k1_vectors`) — FND-139163
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:238-267` (`row 7: invalid ECC 98-byte key signed with key_version 0`) — FND-139163
- `src/script/sigcache.cpp:52-130` (`ComputeEntrySchnorr and CachingTransactionSignatureChecker::Verify*`) — FND-139163
- `src/script/interpreter.cpp:1962-1976` (`CheckP2MRSignature`) — FND-139163
- `test/functional/feature_p2mr.py:235-239` (`unknown PQC key scripts: types 0x04, 0x05, 0x06, 0x02 and bare P-521`) — FND-091756
- `test/functional/feature_p2mr.py:387-402` (`unknown key cases use only one-byte 0x01 or empty signatures`) — FND-091756
- `src/test/data/p2mr_script_vectors.json:562-585` (`vector rows 70-72: unknown key types 0x04/0x05/0x06 with 1-byte 0x01 signatures`) — FND-091756
- `src/test/data/p2mr_script_vectors.json:626-641` (`vector rows 78-79: unknown key type 0x02 with 1-byte 0x01 and empty signatures`) — FND-091756
- `src/test/p2mr_tests.cpp:59-104` (`unit test reads p2mr_script_vectors.json and checks consensus and standard errors`) — FND-091756
- `src/script/interpreter.cpp:414-455` (`EvalChecksigP2MR: UNKNOWN arm returns true without reading the signature bytes`) — FND-091756
- `src/script/interpreter.cpp:1936-1950` (`CheckP2MRSignature hash-type parsing runs only for KNOWN keys`) — FND-091756
- `doc/p2mr-pqc.md:92-103` (`unknown PQC keys succeed with a non-empty signature; hash type is non-optional and non-zero`) — FND-091756

## Suggested fix for FND-163401

Add a three-state equivalence test (`uncached`, `store = true`, `store = false`) asserting `serror` in `p2mr_tests.cpp`, submit invalid P2MR blocks via `submitblock` in `feature_p2mr.py`, and add SHRINCS/P-521 calls to `script_sigcache.cpp`.

## Suggested fix for FND-139163

In `src/test/p2mr_tests.cpp` line 153, assert `ok == (serror == SCRIPT_ERR_OK)` and compare `(ok ? std::nullopt : std::optional<std::string>{ScriptErrorString(serror)}) == error`, matching `ScriptResult`, and add a failing hybrid row whose P-521 signature verifies over the consensus chained message while only secp256k1 fails.

## Suggested fix for FND-091756

Add vectors for an unknown PQC key with one-byte signatures `0x00` and `0x99`, both consensus-valid and policy-refused; cover `OP_CHECKSIGVERIFY` and `OP_CHECKSIGADD` as well as `OP_CHECKSIG`. Retain the empty-signature false case.
