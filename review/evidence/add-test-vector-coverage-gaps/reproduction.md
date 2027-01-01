# Reproduction — Add missing test vectors for secp521r1 key G and leaf version 0xfe

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/p521.cpp`

## Cited source locations

- `bip-schnorr-secp521r1/test-vectors.csv:1-104` (`103 rows; none has secret key 1 or public key 0x08||int_to_bytes(x(G), 66)[1:66]`) — FND-373881
- `bip-schnorr-secp521r1/test-vectors.csv:6-50` (`rows 4, 26, 48 (file lines 6, 28, 50): the largest secret key n - 1; public key 0x0A||int_to_bytes(x`) — FND-373881
- `bip-schnorr-secp521r1/test-vectors.py:98-107` (`small secret keys: the search starts at d = 3`) — FND-373881
- `bip-schnorr-secp521r1/test-vectors.py:114-118` (`the largest secret key n - 1 is the only boundary key`) — FND-373881
- `bip-schnorr-secp521r1.md:278-293` (`Verify: fail if s*G != R + e*P; success promised for every valid secret key`) — FND-373881
- `bip-schnorr-secp521r1.md:318-332` (`Test Vectors and Reference Code: the CSV suites offered as the shared tests`) — FND-373881
- `bip-schnorr-secp521r1/reference.py:42-64` (`point_add (opposite points return None, equal points double, y = 0 guard) and point_mul`) — FND-373881
- `bip-schnorr-secp521r1/reference.py:287-302` (`schnorr_verify compares point_mul(G, s) with point_add(R, point_mul(P, e)); no joint table`) — FND-373881
- `bip-schnorr-secp521r1/spec/lean4/Secp521r1Schnorr.lean:285-297` (`point_add: total group law with explicit infinity, opposite and doubling branches`) — FND-373881
- `bip-schnorr-secp521r1/spec/lean4/Secp521r1Schnorr.lean:394-399` (`Verify: fail if s * G != R + e * P`) — FND-373881
- `bip-schnorr-secp521r1/spec/rocq/Secp521r1Schnorr.v:376-392` (`point_add: total group law with explicit infinity, opposite and doubling branches`) — FND-373881
- `bip-schnorr-secp521r1/spec/rocq/Secp521r1Schnorr.v:502-509` (`Verify: fail if (s * G <>? R + e * P)`) — FND-373881
- `bip-schnorr-secp521r1/spec/lean4/TestVectors.lean:31-61` (`The Lean harness replays test-vectors.csv only; no extra vectors`) — FND-373881
- `bip-schnorr-secp521r1/point-test-vectors.csv:1-14` (`13 point decoding rows; none decodes to G or -G`) — FND-373881
- `src/crypto/p521.cpp:459-494` (`VerifySchnorr: g_minus_p through AddAffine (lines 387-409) and ToAffine (411-417); the G - P additio`) — FND-373881
- `src/test/data/p521_schnorr_vectors.json:1-36` (`rows 0, 1, 2 (secret key 1) and row 4 (secret key n - 1): pubkey is the generator's X coordinate`) — FND-373881
- `bip-waystone.md:63-90` (`Specification, leaf version, TapLeaf, root check and dispatch`) — FND-373265
- `src/test/data/p2mr_script_vectors.json:1-1218` (`script_vectors, all 152 rows including row 142 at lines 1130-1137`) — FND-373265
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:1-269` (`vectors, all eight transactions and leaf_hash fields`) — FND-373265
- `src/script/interpreter.cpp:2108-2153` (`ComputeTapleafHash, ComputeTapbranchHash, ComputeMerkleRootFromPath, ComputeP2MRMerkleRoot`) — FND-373265
- `src/script/interpreter.cpp:2242-2296` (`VerifyWitnessProgram, active P2MR branch`) — FND-373265
- `src/script/interpreter.h:251-262` (`WITNESS_V2_P2MR_SIZE, TAPROOT_LEAF_MASK, path and control sizes`) — FND-373265
- `src/test/p2mr_tests.cpp:39-168` (`ScriptResult, CONSENSUS_FLAGS, script_vectors and hybrid_secp256k1_vectors`) — FND-373265
- `bip-waystone.md:105-119` (`tagged_hash and taproot_tree_helper`) — FND-373265
- `bip-waystone.md:152-178` (`p2mr_sign_script and Test Vectors and Reference Code`) — FND-373265
- `bip-waystone.md:255-264` (`leaf-version footnote`) — FND-373265
- `bip-0341.mediawiki:204-211` (`ser_script length and taproot_tree_helper`) — FND-373265
- `bip-0360.mediawiki:228-231` (`control bit and masked leaf version`) — FND-373265
- `src/script/interpreter.cpp:1582-1583` (`HASHER_TAPLEAF and HASHER_TAPBRANCH`) — FND-373265
- `src/script/interpreter.cpp:2340-2355` (`VerifyScript native witness call`) — FND-373265
- `doc/p2mr-pqc.md:41-68` (`Spending, version bits, root and leaf rules`) — FND-373265
- `test/functional/test_framework/p2mr.py:55-67` (`p2mr_construct and p2mr_control_block`) — FND-373265
- `test/functional/test_framework/script.py:863-883` (`taproot_tree_helper leaf case`) — FND-373265
- `test/functional/feature_p2mr.py:260-266` (`P2MRTest.make_tree undefined versions`) — FND-373265
- `test/functional/feature_p2mr.py:466-480` (`P2MRTest.make_cases undefined versions and control changes`) — FND-373265
- `src/policy/policy.h:118-131` (`STANDARD_SCRIPT_VERIFY_FLAGS`) — FND-373265
- `bip-0360/ref-impl/python/p2mr.py:59-88` (`get_compact_size, serialize_varbytes and tapleaf_hash`) — FND-373265
- `bip-wayscript.md:114-115` (`Wayscript applicability`) — FND-373265
- `bip-wayscript.md:357-361` (`leaf-version footnote`) — FND-373265
- `src/script/script_error.cpp:76-91` (`ScriptErrorString, version discouragement and witness mismatch`) — FND-373265
- `src/test/p2mr_tests.cpp:277-282` (`Tripwire ECC leaf hash and root check`) — FND-373265
- `contrib/p2mr/gen_hybrid_secp256k1_vectors.py:69-73` (`PQC and ECC tree construction`) — FND-373265
- `test/functional/feature_p2mr.py:500-520` (`P2MRTest.test_cases vector fields`) — FND-373265

## Suggested fix for FND-373881

Add a signed row for secret key 1 (header 0x10, then 64 zero bytes and 0x01) per cXOF, or one verification-only row, so that G is tested next to -G.

## Suggested fix for FND-373265

Add two cases with control byte `0xff`, the same script and the same Merkle path. Require the root computed with `fe` to pass the consensus check and the root computed with `fd fe 00` to fail it.
