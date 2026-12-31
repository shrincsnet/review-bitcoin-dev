# Reproduction — Clear gArgs at the start of BasicTestingSetup so a constructor throw cannot poison later tests

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/test/p2mr_tests.cpp`
- `src/test/util/setup_common.cpp`

## Cited source locations

- `src/chainparams.cpp:26-95` (`HandleDeploymentArgs: the reader every chain shares, which throws on the three options that start th`) — FND-345201
- `src/test/p2mr_tests.cpp:255-276` (`tripwire: a case of a fixture suite (L35) that hands the fixture's own manager to CreateChainParams `) — FND-345201

## Suggested fix for FND-345201

Clear the manager at the start of the constructor, or in a guard whose destructor runs on the throw. The first
was built and run here: the deadlock goes and every case fails on the option.
