# Reproduction — Test signet seed/blocktime storage and document -signetchallenge requirement

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`
- `src/chainparamsbase.cpp`
- `src/test/validation_tests.cpp`

## Cited source locations

- `src/chainparams.cpp:107-135` — FND-360981
- `src/kernel/chainparams.cpp:477-522` — FND-360981
- `src/kernel/chainparams.h:149-155` — FND-360981
- `src/test/p2mr_tests.cpp:271-276` — FND-360981
- `doc/p2mr-pqc.md:227-233` — FND-360981
- `src/chainparams.cpp:107-135` (`ReadSigNetArgs -signetchallenge then -signetblocktime guard`) — FND-361110
- `doc/p2mr-pqc.md:222-238` (`custom signet guide with signetchallenge and optional signetblocktime=150`) — FND-361110

## Suggested fix for FND-360981

Extend the existing custom-signet unit test (src/test/validation_tests.cpp lines 69-75): set a challenge, several `-signetseednode` values and an accepted `-signetblocktime`, construct the signet parameters, and assert the seed list and spacing match what was passed.

## Suggested fix for FND-361110

State in the option description and beside the guide example that `-signetblocktime` requires an explicitly supplied `-signetchallenge` and fails at startup without one.
