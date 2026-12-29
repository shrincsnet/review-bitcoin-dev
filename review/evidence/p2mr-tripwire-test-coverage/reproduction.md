# Reproduction — Cover hash type and annex tripwire spends and add missing mempool checks in test_tripwire

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/feature_p2mr.py`

## Cited source locations

- `test/functional/feature_p2mr.py:560-613` (`P2MRTest.test_tripwire`) — FND-294302
- `test/functional/feature_p2mr.py:313-417` (`make_cases: the annex case L313 and the P-521 hash type cases L415-417`) — FND-294302
- `test/functional/test_framework/p2mr.py:162-183` (`sign_ecc, p2mr_tripwire_script`) — FND-294302
- `src/test/data/p2mr_script_vectors.json` (`all 152 rows`) — FND-294302
- `src/validation.cpp:2628-2648` (`Chainstate::ConnectBlock: Tripwire detection and marker`) — FND-294302
- `src/script/interpreter.cpp:1900-1913` (`CheckP2MRSignature: optional hash type byte in the ECC leaf version`) — FND-294302
- `src/script/interpreter.cpp:2242-2292` (`VerifyWitnessProgram: P2MR annex and leaf version branches`) — FND-294302
- `doc/p2mr-pqc.md:194-217` (`The Tripwire; Standardness`) — FND-294302
- `src/policy/policy.cpp:321-331` (`IsWitnessStandard: P2MR annex refusal`) — FND-294302
- `src/test/p2mr_tests.cpp:289-309` (`may_spend_ecc_leaf`) — FND-294302
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json` (`all 8 rows`) — FND-294302
- `src/test/data/p521_schnorr_vectors.json` (`all 64 rows`) — FND-294302
- `test/functional/feature_p2mr.py:5-14` — FND-299299
- `test/functional/feature_p2mr.py:168-199` — FND-299299
- `test/functional/feature_p2mr.py:500-531` — FND-299299
- `test/functional/feature_p2mr.py:560-642` — FND-299299

## Suggested fix for FND-294302

Add a P-521 case with an annex beside line 417. In the reorganization part of test_tripwire, after line 634, trip the Tripwire again with a SIGHASH_ALL signature and an annex, and check that it is tripped.

## Suggested fix for FND-299299

Call testmempoolaccept on each of the three serialized transactions before mining and assert the expected result. Save the fresh SHRINCS transaction once so both calls use the same bytes. If only test_cases promises both checks, say so at the top.
