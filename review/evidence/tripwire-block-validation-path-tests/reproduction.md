# Reproduction — Test Tripwire and ECC-disabled handling through ProcessNewBlock, assumevalid and multiple chainstates

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/p2mr_tests.cpp`

## Cited source locations

- `src/validation.cpp:2508-2518` (`ConnectBlock script flags and Tripwire marker read through the view`) — FND-175792
- `test/functional/feature_p2mr.py:188-199` (`mine and check_invalid helpers using generateblock`) — FND-175792
- `test/functional/feature_p2mr.py:579-638` (`Tripwire block rejection checks, restart and reorg paths`) — FND-175792
- `src/test/p2mr_tests.cpp:39-48` (`ScriptResult calls VerifyScript directly`) — FND-175792
- `src/test/p2mr_tests.cpp:61-105` (`script_vectors asserts SCRIPT_VERIFY_P2MR_ECC_DISABLED at script level`) — FND-175792
- `src/validation.cpp:2369-2407` (`script_check_reason and the assumed-valid selection that sets fScriptChecks`) — FND-207424
- `src/validation.cpp:2511-2527` (`Tripwire state before the transaction loop; fScriptChecks = !!script_check_reason`) — FND-207424
- `src/validation.cpp:2606-2635` (`input script checks guarded by fScriptChecks; the Tripwire scriptPubKey comparison outside it`) — FND-207424
- `src/validation.cpp:2643-2648` (`marker coin added to the view when trips_tripwire and state.IsValid()`) — FND-207424
- `test/functional/feature_p2mr.py:145-157` (`set_test_params: three nodes, test Tripwire key, no -assumevalid`) — FND-207424
- `test/functional/feature_p2mr.py:560-642` (`test_tripwire: the tripping block mined at the tip, restart, invalidate and reconsider`) — FND-207424
- `src/test/p2mr_tests.cpp:255-287` (`tripwire unit test: key derivation, chain-params script, leaf and marker outpoint only`) — FND-207424
- `notes/000011-bitcoin-upgrade/appendices/b-tripwire.md:58-62` (`Why an address: an address can be watched without running scripts, which nodes often skip for old bl`) — FND-207424
- `src/test/p2mr_tests.cpp:255-287` — FND-239085
- `test/functional/feature_p2mr.py:145-155` — FND-239085
- `test/functional/feature_p2mr.py:560-642` — FND-239085
- `src/validation.cpp:1140-1185` — FND-239085
- `src/validation.cpp:2253-2267` — FND-239085
- `src/validation.cpp:2628-2648` — FND-239085
- `src/validation.cpp:3061-3180` — FND-239085
- `src/kernel/chainparams.cpp:78-111` — FND-239085
- `src/chainparams.cpp:152-182` — FND-239085

## Suggested fix for FND-175792

Add a functional case that submits an ECC-leaf spend in a block through `submitblock` after the Tripwire has tripped, once with the marker in CoinsTip's cache and again after a restart with it only in the coins database, and asserts the block is rejected.

## Suggested fix for FND-207424

Add a functional test that sets the assumed-valid block below the Tripwire height and asserts that a tripping block connected with verification skipped reports the Tripwire tripped at that height.

## Suggested fix for FND-239085

Add a unit test with two coin views (or chainstates) that trips only one and checks the other stays untripped, plus an AssumeUTXO functional test with P2MR active where snapshot and background chainstates disagree on the marker.
