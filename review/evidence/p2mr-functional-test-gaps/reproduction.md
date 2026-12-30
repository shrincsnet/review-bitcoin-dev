# Reproduction — Extend P2MR functional tests: leaf-length boundary, post-Tripwire funding, malformed key, ephemeral anchors

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/feature_p2mr.py`

## Cited source locations

- `test/functional/feature_p2mr.py:211-266` — FND-336485
- `test/functional/feature_p2mr.py:223-264` — FND-336485
- `src/script/interpreter.cpp:2108-2111` — FND-336485
- `doc/p2mr-pqc.md:41-42` — FND-336485
- `test/functional/test_framework/script.py:853-880` — FND-336485
- `src/test/script_tests.cpp:1722-1730` — FND-336485
- `src/test/p2mr_tests.cpp:59-104` — FND-336485
- `src/test/data/p2mr_script_vectors.json:1-1218` — FND-336485
- `test/functional/feature_p2mr.py:159-186` — FND-336700
- `test/functional/feature_p2mr.py:484-511` — FND-336700
- `test/functional/feature_p2mr.py:540-575` — FND-336700
- `test/functional/feature_p2mr.py:584-620` — FND-336700
- `test/functional/feature_p2mr.py:644-649` — FND-336700
- `test/functional/feature_p2mr.py:657-680` — FND-336700
- `doc/p2mr-pqc.md:212-220` — FND-336700
- `src/policy/policy.cpp:80-98` — FND-336700
- `src/script/solver.cpp:168-184` — FND-336700
- `test/functional/feature_p2mr.py:146-155` — FND-338111
- `src/chainparams.cpp:48-54` — FND-338111
- `doc/p2mr-pqc.md:244-249` — FND-338111
- `test/functional/feature_p2mr.py:84-85` (`AMOUNT, FEE`) — FND-332110
- `test/functional/feature_p2mr.py:159-186` (`P2MRTest.fund, P2MRTest.spend`) — FND-332110
- `test/functional/test_framework/p2mr.py:55-63` (`p2mr_construct`) — FND-332110
- `src/policy/policy.cpp:158-162` (`IsStandardTx (MAX_DUST_OUTPUTS_PER_TX)`) — FND-332110
- `src/policy/policy.cpp:282-341` (`IsWitnessStandard (Pay-to-Anchor and P2MR witness checks)`) — FND-332110
- `src/policy/policy.cpp:376-410` (`SpendsNonAnchorWitnessProg`) — FND-332110
- `src/validation.cpp:932-947` (`MemPoolAccept::PreChecks (PreCheckEphemeralTx, CheckFeeRate)`) — FND-332110
- `src/validation.cpp:1137-1156` (`MemPoolAccept::PolicyScriptChecks (SpendsNonAnchorWitnessProg)`) — FND-332110
- `src/test/transaction_tests.cpp:1375-1394` (`spends_witness_prog (witness v2 P2MR assertions)`) — FND-332110
- `src/test/p2mr_tests.cpp:61-100` (`script_vectors`) — FND-332110

## Suggested fix for FND-336485

Add passing spends, and matching script vectors, for leaf scripts of 252 and 253 bytes, and optionally 254 to 256 bytes, in test/functional/feature_p2mr.py make_tree, so both prefix widths are checked against fixed commitments.

## Suggested fix for FND-336700

Add a post-trip case that sends a transaction paying to a P2MR script, such as the mixed tree's output script, and asserts mempool acceptance and inclusion in a block.

## Suggested fix for FND-338111

Add start-up cases passing a non-hexadecimal value and 65-byte and 67-byte values, asserting that the node exits with the error that the value must be 66 bytes of hexadecimal.

## Suggested fix for FND-332110

Add a scenario to `test/functional/feature_p2mr.py` that constructs a zero-fee P2MR spend carrying a Pay-to-Anchor or dust output, checks rejection when it pays a non-zero fee, checks acceptance via `submitpackage` with a fee-paying child spending that output, and checks rejection when the child omits the dust spend or attaches a witness to Pay-to-Anchor.
