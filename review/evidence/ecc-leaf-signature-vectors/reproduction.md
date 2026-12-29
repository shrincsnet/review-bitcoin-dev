# Reproduction — Extend 0xc4 ECC-leaf vectors for opcodes, hash types, off-curve keys and multisig

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/feature_p2mr.py`

## Cited source locations

- `test/functional/feature_p2mr.py:255-259` (`0xc4 unknown-key leaves, ecc_unknown_key at line 257`) — FND-090590
- `test/functional/feature_p2mr.py:397-398` (`PQC unknown-key cases, with and without an empty signature`) — FND-090590
- `test/functional/feature_p2mr.py:454-465` (`0xc4 unknown-key cases and 520/521-byte stack element cases`) — FND-090590
- `src/test/data/p2mr_script_vectors.json:1059-1065` (`row 132, unknown key size in the ECC leaf version`) — FND-090590
- `src/test/data/p2mr_script_vectors.json:1099-1113` (`rows 137-138, 520- and 521-byte stack elements in OP_DROP OP_1`) — FND-090590
- `src/test/p2mr_tests.cpp:56-93` (`script_vectors: consensus, standard and ECC-disabled checks per row`) — FND-090590
- `src/script/interpreter.cpp:414-455` (`EvalChecksigP2MR`) — FND-090590
- `src/script/interpreter.cpp:1173-1217` (`OP_CHECKSIG, OP_CHECKSIGVERIFY, OP_CHECKSIGADD`) — FND-090590
- `src/script/interpreter.cpp:383-386` (`MaxScriptElementSize`) — FND-090590
- `src/test/fuzz/script_interpreter.cpp:19-48` (`script_interpreter fuzz target, BASE and WITNESS_V0 only`) — FND-090590
- `test/functional/feature_p2mr.py:211-266` (`P2MRTest.make_tree: 40 leaves and the malformed ECC keys`) — FND-176254
- `test/functional/feature_p2mr.py:450-456` (`make_cases: invalid secp256k1 key, 97-byte and 99-byte ECC keys`) — FND-176254
- `test/functional/test_framework/p2mr.py:108-131` (`pqc_shrincs_pubkey, pqc_hybrid_pubkey, pqc_hybrid_secp256k1_pubkey, ecc_hybrid_secp256k1_pubkey`) — FND-176254
- `src/script/interpreter.h:298-320` (`ECC leaf version: key size is its type; 66 and 98-byte keys; other sizes unknown`) — FND-176254
- `src/script/interpreter.cpp:1878-1882` (`VerifyP521SchnorrSignature delegates to p521::VerifySchnorr`) — FND-176254
- `src/script/interpreter.cpp:1900-1908` (`CheckP2MRSignature: ECC leaf version key slicing and signature size`) — FND-176254
- `src/script/interpreter.cpp:1968-1971` (`CheckP2MRSignature: P-521 verification and SCRIPT_ERR_P521_SIG`) — FND-176254
- `src/crypto/p521.cpp:454-465` (`IsValidPubKey; VerifySchnorr LiftX rejection`) — FND-176254
- `src/test/p521_tests.cpp:21-45` (`p521_tests reference_vectors: direct p521::VerifySchnorr over p521_schnorr_vectors.json`) — FND-176254
- `src/test/p521_tests.cpp:47-70` (`pubkey_validity: IsValidPubKey on x=0, p and 200 sampled X values`) — FND-176254
- `src/test/data/p521_schnorr_vectors.json:422-442` (`vectors 60-62: public key 3, 5 and 7 are not on the curve`) — FND-176254
- `src/test/p2mr_tests.cpp:61-104` (`script_vectors: replays p2mr_script_vectors.json error strings`) — FND-176254
- `src/test/data/p2mr_script_vectors.json:986-993` (`P-521+secp256k1, invalid secp256k1 key row`) — FND-176254
- `src/test/fuzz/script_interpreter.cpp:28-42` (`fuzz target signature-hash loop: SigVersion BASE and WITNESS_V0 only`) — FND-176254
- `test/functional/feature_p2mr.py:414-466` (`make_cases, ECC leaf cases; hash type 0 at L423 and L445`) — FND-277708
- `test/functional/feature_p2mr.py:344-345` (`0x03 hybrid cases: no hash type (last byte 0xff) and hash type 0`) — FND-277708
- `test/functional/feature_p2mr.py:376-377` (`0x07 hybrid cases: no hash type (last byte 0xff) and hash type 0`) — FND-277708
- `test/functional/feature_p2mr.py:320-324` (`0x01 cases: 0xff, 0x00 and 0x04 as the last byte`) — FND-277708
- `src/script/interpreter.cpp:1900-1950` (`CheckP2MRSignature: zero checks at L1912 and L1939, shared range check call at L1948`) — FND-277708
- `src/script/interpreter.cpp:1641-1644` (`SignatureHashSchnorr hash type range check`) — FND-277708
- `src/test/data/p2mr_script_vectors.json:1-1217` (`152 spends exported from make_cases`) — FND-277708
- `doc/p2mr-pqc.md:101-103` (`PQC leaf: hash type is mandatory; list of allowed values`) — FND-277708
- `doc/p2mr-pqc.md:144-154` (`ECC leaf: BIP 342 over P-521; optional hash type, not 0x00`) — FND-277708
- `src/test/p2mr_tests.cpp:59-105` (`script_vectors runs the exported spends`) — FND-277708
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:28-254` (`hash_type of the eight secp256k1 hybrid vectors: 0, 1 and 131 only`) — FND-277708
- `test/functional/feature_p2mr.py:246-261` (`make_tree: pqc_checkmultisig and pqc_op_success with leaf version 0xc2, then the 14 ECC leaves`) — FND-278263
- `test/functional/feature_p2mr.py:412-413` (`make_cases: the OP_CHECKMULTISIG and OP_SUCCESS cases, both on PQC leaves`) — FND-278263
- `src/script/interpreter.cpp:377-380` (`IsTapscriptLike lists TAPSCRIPT, P2MR_PQC and P2MR_ECC`) — FND-278263
- `src/script/interpreter.cpp:1219-1222` (`OP_CHECKMULTISIG(VERIFY) rejected when IsTapscriptLike`) — FND-278263
- `src/script/interpreter.cpp:2071-2087` (`ExecuteWitnessScript: OP_SUCCESSx pre-scan when IsTapscriptLike`) — FND-278263
- `src/script/interpreter.cpp:2285-2291` (`VerifyWitnessProgram: 0xc4 dispatch, ECC-disabled check before ExecuteWitnessScript`) — FND-278263

## Suggested fix for FND-090590

Add cases beside line 459: the 32-byte key with an empty signature, under `OP_CHECKSIG OP_NOT`, `OP_CHECKSIGVERIFY OP_1` and `OP_0 OP_SWAP OP_CHECKSIGADD`, plus 520-byte and 521-byte signatures. Regenerate the script vectors so the unit test checks them under consensus and standard flags.

## Suggested fix for FND-176254

Add a script vector and a functional case that replace a valid ECC-leaf key's 66-byte X with 3, spend it in both the 66-byte and 98-byte forms, and assert the P-521 error.

## Suggested fix for FND-277708

For each of the two ECC keys, add one case with hash type 0x04 and one with 0x80, signed for that same value, that expect "Invalid Schnorr signature hash type". Add a 0x80 case, signed the same way, for a PQC key. Then export src/test/data/p2mr_script_vectors.json again.

## Suggested fix for FND-278263

Add two 0xc4 leaves to make_tree, `OP_0 OP_0 OP_0 OP_CHECKMULTISIG OP_DROP OP_TRUE` and the single byte `0x50`.
Add cases that expect the multisig error and the non-standard OP_SUCCESS result, and regenerate the vectors.
The Tripwire test should also retry the OP_SUCCESS leaf after the trip and expect the ECC-disabled error.
