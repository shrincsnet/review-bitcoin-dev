# Reproduction — Add P-521 s>=n script vectors and make p2mr_tests fail cleanly on malformed rows

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/p2mr_tests.cpp`

## Cited source locations

- `src/test/data/p2mr_script_vectors.json:1-1217` (`152 serialized P2MR script vectors`) — FND-097534
- `test/functional/feature_p2mr.py:300-455` (`Generator cases for PQC and ECC leaves`) — FND-097534
- `src/test/p2mr_tests.cpp:63-95` (`Script vector replay and expected errors`) — FND-097534
- `src/script/interpreter.cpp:1892-1972` (`CheckP2MRSignature component slicing and verification order`) — FND-097534
- `src/crypto/p521.cpp:459-469` (`VerifySchnorr rejects r >= p then s >= n`) — FND-097534
- `src/test/data/p521_schnorr_vectors.json:322-449` (`Standalone odd-Y, s=n, r=p and related boundary rows`) — FND-097534
- `src/test/p2mr_tests.cpp:39-215` (`ScriptResult, script_vectors, hybrid_secp256k1_vectors`) — FND-082505
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:1-269` (`Committed hybrid secp256k1 P2MR vectors (8 clean rows)`) — FND-082505
- `src/test/data/p2mr_script_vectors.json:1-1218` (`Committed P2MR script vectors (152 clean 1-input rows; 1217 LF, no trailing LF)`) — FND-082505
- `src/script/interpreter.cpp:2146-2153` (`ComputeP2MRMerkleRoot (also PrecomputedTransactionData::Init L1523, SignatureHashSchnorr L1624)`) — FND-082505

## Suggested fix for FND-097534

Add script vectors derived from otherwise valid 0xc4 and 0xc2 spends,
changing only the 66-byte `r` or `s` field to `p` or `n`. Keep each
signature's total length and the other scheme's signature valid, and
assert `SCRIPT_ERR_P521_SIG` after P2MR dispatch. Include a check that
these named rows stay in the generated fixture. More elaborate odd-Y
and infinity cases can be evaluated separately; this finding does not
claim they never occur incidentally in mutated-signature rows.

## Suggested fix for FND-082505

Decode every hex field with `TryParseHex` and replace the non-fatal size, key-version, control-block, and input-count checks before lines 42, 167, 184, and 201 with `BOOST_REQUIRE`.
